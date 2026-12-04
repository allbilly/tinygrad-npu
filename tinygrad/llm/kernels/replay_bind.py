"""Pre-bound call replay: remove the per-program re-resolution, not the calls.

`prof_prefill.py` measured 121.70 ms per prefill in `exec_kernel` that is *not* the kernel:
`_resolve` walking the UOp graph, transient `Buffer` views, `BufferStorage` records, two
`MMIOInterface` maps, six dict merges — per program, every prefill, 1,006 times.

This does the obvious thing the reference does, without its codegen: resolve every call once
into a flat plan of `(fxn, [arg descriptors])`, where a descriptor is either a constant or
`(input_index, byte_offset)`. Rebinding a new input set is then `in[i] + off` per argument —
a few microseconds per call instead of ~120.

Why Python rather than emitted C: the builder already established that our captured linear
mixes 429 CPU calls with 16 `PYTHON`-device calls, so a single C function cannot cover it.
A Python plan sidesteps that entirely — opaque calls simply go through `pm_exec` as before —
and it needs no compiler, so there is nothing to mis-compile.

Safety: any call the builder cannot express becomes an opaque entry that uses the ordinary
executor, and the whole path falls back to `run_linear` if the plan does not validate.
"""
from __future__ import annotations

import time

from tinygrad.dtype import AddrSpace
from tinygrad.device import Buffer
from tinygrad.engine import realize as _R
from tinygrad.uop.ops import Ops

stats = {"plans": 0, "rejected": 0, "replayed": 0, "calls_replayed": 0,
         "opaque": 0, "rebind_ms": 0.0, "dispatch_ms": 0.0, "reasons": {}}


class Unsupported(Exception):
  pass


def _reason(tag: str) -> None:
  stats["reasons"][tag] = stats["reasons"].get(tag, 0) + 1


def _desc(node, inputs):
  """Describe one argument: ('c', None, value) or ('b', input_index, byte_offset)."""
  if any(u.is_variable for u in node.toposort()):
    raise Unsupported("symbolic view")
  resolved = _R._resolve(node, inputs)
  if resolved.op is Ops.PARAM:
    return ("b", int(resolved.arg), 0)
  buf = resolved.buffer
  if not isinstance(buf, Buffer):
    raise Unsupported(f"non-buffer {resolved.op}")
  if buf.device.split(":")[0] != "CPU":
    raise Unsupported(f"device {buf.device}")
  raw = buf.get_buf(buf.device)
  if not isinstance(raw, int):
    raise Unsupported("non-address handle")
  for i, u in enumerate(inputs):
    ib = u.buffer
    if isinstance(ib, Buffer) and ib.base is buf.base:
      return ("b", i, buf.offset)
  return ("c", None, raw + buf.offset)


class Plan:
  """Flattened call list: ('call', fxn, descs) | ('store', dst, src, nbytes) | ('opaque', call)."""

  def __init__(self, entries, var_order):
    self.entries = entries
    self.var_order = var_order

  def bind(self, inputs, var_vals):
    out = []
    # An input that is not a concrete allocated CPU Buffer has no usable address, and reading
    # one of those is what segfaulted the first execution attempt. Refuse instead of guessing:
    # the caller falls back to run_linear when this raises.
    addrs = []
    for u in inputs:
      b = u.buffer
      if not isinstance(b, Buffer):
        raise Unsupported(f"input not a Buffer: {getattr(u, 'op', '?')}")
      if b.device.split(":")[0] != "CPU":
        raise Unsupported(f"input device {b.device}")
      b.ensure_allocated()
      raw = b.get_buf(b.device)
      if not isinstance(raw, int):
        raise Unsupported("input has no address")
      addrs.append(raw + b.offset)
    vals = [var_vals[self.var_order[i]] for i in range(len(self.var_order))]
    for kind, *rest in self.entries:
      if kind == "opaque":
        out.append(("opaque", rest[0]))
      elif kind == "store":
        dst, src, nbytes = rest
        out.append(("store", self._val(dst, addrs), self._val(src, addrs), nbytes))
      else:
        fxn, descs, _orig = rest
        args = []
        for d in descs:
          if d[0] == "b":
            args.append(self._val(d, addrs))
          elif d[0] == "v":
            if d[2] not in var_vals:
              raise Unsupported(f"unbound var {d[2]}")
            args.append(int(var_vals[d[2]]))
          else:
            args.append(d[2])
        out.append(("call", fxn, args, _orig))
    return out

  @staticmethod
  def _val(desc, addrs) -> int:
    return addrs[desc[1]] + desc[2] if desc[0] == "b" else desc[2]


def build(linear, inputs):
  entries = []
  var_order: list[str] = []

  def vindex(expr) -> int:
    k = str(expr)
    if k not in var_order:
      var_order.append(k)
    return var_order.index(k)

  for call in linear.src:
    c = call.without_after
    ast = c.body
    device = _R.to_tuple(c.device)[0]
    if device.split(":")[0] != "CPU":
      entries.append(("opaque", c))
      continue
    if ast.op is Ops.STORE:
      try:
        entries.append(("store", _desc(c.src[1], inputs), _desc(c.src[2], inputs),
                        c.src[1].max_numel() * c.src[1].dtype.itemsize))
      except Unsupported as exc:
        _reason(str(exc)); entries.append(("opaque", c))
      continue
    if ast.op is not Ops.PROGRAM or ast.arg is None or getattr(c.arg, "hcq", None) is not None:
      entries.append(("opaque", c))
      continue
    try:
      rt = _R.get_runtime(device, ast)
      if not hasattr(rt, "fxn"):
        raise Unsupported("no fxn")
      descs = []
      for p in ast.kernel_params:
        if p.addrspace is AddrSpace.ALU:
          if p.is_variable:
            # Sequence position / length: changes per call, so it is a runtime value, not a
            # constant. exec_kernel looks it up as var_vals[p.expr]; bind() does the same.
            descs.append(("v", None, str(p.expr)))
          else:
            descs.append(("c", None, _R._resolve(c.src[1 + p.arg.slot], inputs).val))
        else:
          g = ast.arg.globals[p.arg.slot]
          descs.append(_desc(c.src[1 + g], inputs))
      entries.append(("call", rt.fxn, descs, c))
    except (Unsupported, IndexError, AttributeError) as exc:
      _reason(f"{type(exc).__name__}: {exc}"); entries.append(("opaque", c))
  return Plan(entries, tuple(var_order))


def install() -> None:
  orig = _R.run_linear
  cache: dict[tuple, Plan] = {}

  def patched(linear, var_vals=None, input_uops=(), update_stats=True, jit=False, wait=False):
    if not jit or linear.op is not Ops.LINEAR or len(linear.src) == 0:
      return orig(linear, var_vals, input_uops, update_stats, jit, wait)
    inputs = tuple(input_uops)
    key = (id(linear), tuple(id(u.buffer) for u in inputs))
    plan = cache.get(key)
    if plan is None:
      try:
        plan = build(linear, inputs)
      except Exception as exc:
        _reason(f"build {type(exc).__name__}: {exc}"); stats["rejected"] += 1
        return orig(linear, var_vals, input_uops, update_stats, jit, wait)
      cache[key] = plan
      stats["plans"] += 1
    t0 = time.perf_counter()
    try:
      bound = plan.bind(inputs, var_vals or {})
    except Unsupported as exc:
      _reason(f"bind {exc}"); stats["rejected"] += 1
      return orig(linear, var_vals, input_uops, update_stats, jit, wait)
    stats["rebind_ms"] += (time.perf_counter() - t0) * 1e3
    ctx = _R.ExecContext(var_vals or {}, inputs, False, True, wait)
    t1 = time.perf_counter()
    import ctypes
    for ent in bound:
      if ent[0] == "call":
        # CPUProgram.__call__ marshals every argument as c_uint64. If a given program's
        # signature rejects that, fall back to the ordinary executor for THIS call rather
        # than aborting the run -- correctness first, speed second.
        try:
          ent[1](*[ctypes.c_uint64(int(a) & 0xffffffffffffffff) for a in ent[2]])
        except Exception:
          stats["fell_back"] = stats.get("fell_back", 0) + 1
          _R.pm_exec.rewrite(ent[3], ctx)
      elif ent[0] == "store":
        ctypes.memmove(ent[1], ent[2], ent[3])
      else:
        _R.pm_exec.rewrite(ent[1], ctx)
        stats["opaque"] += 1
    stats["dispatch_ms"] += (time.perf_counter() - t1) * 1e3
    stats["replayed"] += 1
    stats["calls_replayed"] += len(bound)

  _R.run_linear = patched
  import tinygrad.engine.jit as J
  J.run_linear = patched
