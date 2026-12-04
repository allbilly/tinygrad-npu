"""Parameterised native replay for this device layer: one C call per captured linear.

Why: `prof_prefill.py` measured 150.45 ms per prefill spent outside every kernel, of which
121.70 ms is `exec_kernel` re-resolving an already-captured linear -- per program, every
prefill. The reference avoids it by compiling each captured linear into one C `replay()`
function whose arguments are `input_base[i] + constant_offset`, so nothing is re-resolved
and the whole linear is one call.

Why parameterised, not baked: baking addresses was tried (`replay_cache.py`) and measured
371,626 misses against 318 hits, because input buffers are re-allocated per trial. A baked
replay would rebuild and recompile inside every measured prefill.

Scope, deliberately narrow -- this tree's device layer has only three call kinds:

    STORE                      -> memcpy
    PROGRAM / CPUProgram       -> indirect call of fxn with its packed uint64 args
    the fused INT8 Linear      -> also a CPUProgram, so the same indirect call

Anything else raises `UnsupportedReplay`, and the caller falls back to the ordinary
executor for that whole linear. There is no dependency on the reference's
RockchipBatchedMatmul / GroupedMatmul / RoutedMatmul / BucketedMatmul / AttentionProgram,
none of which exist in `tinygrad/runtime/ops_rockchip.py`.
"""
from __future__ import annotations

from dataclasses import dataclass, field

from tinygrad.device import Buffer, Device
from tinygrad.dtype import AddrSpace
from tinygrad.engine.realize import ExecContext, HOST_DEVS, _resolve, get_runtime, to_tuple
from tinygrad.uop.ops import Ops, UOp

# Off until a 3+3 shows it is faster; build_only mode lets coverage be measured safely first.
NATIVE_REPLAY = False
BUILD_ONLY = True

stats = {"linear": 0, "built": 0, "rejected": 0, "calls": 0, "param_args": 0,
         "const_args": 0, "stores": 0, "compile_ms": 0.0, "reasons": {}, "devices": {}}


class UnsupportedReplay(Exception):
  pass


def _reason(tag: str) -> None:
  stats["reasons"][tag] = stats["reasons"].get(tag, 0) + 1


_DUMPED: set[str] = set()


def _dump(tag: str, call: UOp, ast) -> None:
  """Print one dossier per rejection kind so the indexing model can be checked, not guessed."""
  if tag in _DUMPED:
    return
  _DUMPED.add(tag)
  try:
    print(f"[replay-min][dump] {tag}: src_len={len(call.src)} "
          f"body_is_src0={call.body is call.src[0]} op={ast.op} globals={getattr(ast.arg, 'globals', None)}",
          flush=True)
    for i, p in enumerate(getattr(ast, "kernel_params", ())):
      print(f"[replay-min][dump]   param{i} addrspace={p.addrspace} slot={p.arg.slot} "
            f"is_var={p.is_variable}", flush=True)
    for i, s in enumerate(call.src[:8]):
      print(f"[replay-min][dump]   src[{i}] op={s.op} is_var={s.is_variable} "
            f"dtype={s.dtype}", flush=True)
  except Exception as exc:
    print(f"[replay-min][dump] failed: {type(exc).__name__}: {exc}", flush=True)


@dataclass
class ReplayPlan:
  """One compiled `replay(U64 *in)` for one captured linear, plus its input count."""
  source: str
  n_inputs: int
  var_order: tuple = ()
  program: object = None
  ids: tuple = field(default=())


def _addr(node: UOp, inputs: tuple[UOp, ...]) -> tuple[str, int, int]:
  """Resolve one kernel argument to ('base', input_index, offset) or ('const', 0, value).

  The parameterisation only works when the resolved buffer is *the same allocation* as one
  of the inputs; then the C side can compute `in[i] + offset`. A buffer that belongs to the
  linear (a scratch/plan buffer) is stable for the life of the captured linear, so its
  address can be baked. Anything symbolic is rejected.
  """
  if any(u.is_variable for u in node.toposort()):
    raise UnsupportedReplay("symbolic view")
  resolved = _resolve(node, inputs)
  if resolved.op is Ops.PARAM:
    return ("base", int(resolved.arg), 0)
  buf = resolved.buffer
  if not isinstance(buf, Buffer):
    raise UnsupportedReplay(f"non-buffer arg {resolved.op}")
  if buf.device.split(":")[0] != "CPU":
    raise UnsupportedReplay(f"non-CPU buffer {buf.device}")
  raw = buf.get_buf(buf.device)
  if not isinstance(raw, int):
    raise UnsupportedReplay("non-address CPU handle")
  for i, u in enumerate(inputs):
    ib = u.buffer
    if isinstance(ib, Buffer) and ib.base is buf.base:
      return ("base", i, buf.offset)
  return ("const", 0, raw + buf.offset)


def build(linear: UOp, inputs: tuple[UOp, ...]) -> ReplayPlan:
  """Emit `int replay(U64 *in)` for one captured linear, or raise UnsupportedReplay."""
  stats["linear"] += 1
  calls = [c.without_after for c in linear.src]
  if not calls:
    raise UnsupportedReplay("empty linear")
  body: list[str] = []
  n_inputs = len(inputs)
  var_order: list = []

  def var_index(expr) -> int:
    key = str(expr)
    if key not in var_order:
      var_order.append(key)
    return var_order.index(key)

  def expr(tag: str, idx: int, off: int) -> str:
    if tag == "const":
      stats["const_args"] += 1
      return f"{off}ULL"                       # const carries its value in `off`
    stats["param_args"] += 1
    return f"(U64)(in[{idx}]) + {off}ULL" if off else f"(U64)(in[{idx}])"

  for call in calls:
    stats["calls"] += 1
    ast = call.body
    device = to_tuple(call.device)[0]
    kind = device.split(":")[0]
    stats["devices"][kind] = stats["devices"].get(kind, 0) + 1
    if kind in HOST_DEVS and kind != "CPU":
      raise UnsupportedReplay(f"host device {device}")

    if ast.op is Ops.STORE:
      # copy: dst <- src, `prod(shape) * itemsize` bytes
      dst_tag, dst_i, dst_off = _addr(call.src[1], inputs)
      src_tag, src_i, src_off = _addr(call.src[2], inputs)
      nbytes = call.src[1].max_numel() * call.src[1].dtype.itemsize
      body.append(f'  memcpy((void*)({expr(dst_tag, dst_i, dst_off)}),'
                  f' (const void*)({expr(src_tag, src_i, src_off)}), {nbytes}ULL);')
      stats["stores"] += 1
      continue

    if ast.op is not Ops.PROGRAM or ast.arg is None:
      raise UnsupportedReplay(f"call kind {ast.op}")
    if getattr(call.arg, "hcq", None) is not None:
      raise UnsupportedReplay("hcq")
    rt = get_runtime(device, ast)
    if not callable(rt) or not hasattr(rt, "fxn"):
      raise UnsupportedReplay(f"runtime {type(rt).__name__}")
    if getattr(rt, "lvp", False) or getattr(rt.dev, "remote", None) is not None:
      raise UnsupportedReplay("cpu execution mode")
    import ctypes
    fnaddr = ctypes.cast(rt.fxn, ctypes.c_void_p).value
    args: list[str] = []
    for p in ast.kernel_params:
      if p.addrspace is AddrSpace.ALU:
        if p.is_variable:
          # A symbolic value (sequence position, length) changes every call, so it cannot be
          # baked. exec_kernel reads it from `var_vals[p.expr]`; the replay takes it as a
          # parameter, which is why its signature carries `U64 *vals`.
          stats["const_args"] += 1
          args.append(f"(U64)(vals[{var_index(p.expr)}])")
          continue
        if 1 + p.arg.slot >= len(call.src):
          _dump("alu slot out of range", call, ast)
          raise UnsupportedReplay("alu slot out of range")
        val = _resolve(call.src[1 + p.arg.slot], inputs).val
        stats["const_args"] += 1
        args.append(f"{val}ULL")
      else:
        # Buffer params index `ast.arg.globals`, not call.src: exec_kernel builds
        # `prg_bufs = {i: b for i, b in zip(ast.arg.globals, bufs)}` and then uses
        # `prg_bufs[p.arg.slot]`, so the uop is at call.src[1 + globals[slot]].
        if p.arg.slot >= len(ast.arg.globals):
          raise UnsupportedReplay("global slot out of range")
        g = ast.arg.globals[p.arg.slot]
        if 1 + g >= len(call.src):
          raise UnsupportedReplay("global src out of range")
        args.append(expr(*_addr(call.src[1 + g], inputs)))
    if not args:
      raise UnsupportedReplay("no args")
    proto = ",".join("U64" for _ in args)
    body.append(f"  ((void(*)({proto})){fnaddr}ULL)({','.join(args)});")

  source = (
    "typedef unsigned long long U64;\n"
    "extern void *memcpy(void *, const void *, unsigned long);\n"
    f"int replay(U64 *in, U64 *vals) {{\n" + "\n".join(body) + "\n  return 0;\n}\n"
  )
  plan = ReplayPlan(source=source, n_inputs=n_inputs, var_order=tuple(var_order),
                    ids=tuple(id(u.buffer) for u in inputs))
  stats["built"] += 1
  return plan


def install() -> None:
  """Wrap run_linear: build (and optionally execute) a replay for captured linears."""
  import time
  import tinygrad.engine.realize as R

  orig = R.run_linear

  def patched(linear, var_vals=None, input_uops=(), update_stats=True, jit=False, wait=False):
    if not (NATIVE_REPLAY or BUILD_ONLY) or not jit or linear.op is not Ops.LINEAR or len(linear.src) == 0:
      return orig(linear, var_vals, input_uops, update_stats, jit, wait)
    inputs = tuple(input_uops)
    try:
      t0 = time.perf_counter()
      plan = build(linear, inputs)
      stats["compile_ms"] += (time.perf_counter() - t0) * 1e3
    except UnsupportedReplay as exc:
      _reason(str(exc))
      stats["rejected"] += 1
      return orig(linear, var_vals, input_uops, update_stats, jit, wait)
    except Exception as exc:            # a builder bug must not break the run we are measuring
      _reason(f"{type(exc).__name__}: {exc}")
      stats["rejected"] += 1
      return orig(linear, var_vals, input_uops, update_stats, jit, wait)
    if BUILD_ONLY:
      return orig(linear, var_vals, input_uops, update_stats, jit, wait)
    raise UnsupportedReplay("execution not enabled until the builder is validated")

  R.run_linear = patched
  import tinygrad.engine.jit as J
  J.run_linear = patched
