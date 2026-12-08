"""Emit the captured linear's pre-bound call list as one compiled C function per segment.

`exec_kernel` costs 121.70 ms per prefill re-resolving 1,006 already-captured calls. A Python
rebind (`replay_bind.py`) removed the resolution but paid 5,818 ms of dispatch, because it still
ran 15,405 Python-level calls. This emits the calls as C instead:

    int seg0(void **in, U64 *vals) { f0(a,b,c); f1(...); ... return 0; }

Buffers arrive as parameters (`in[i]`) and symbolic values as `vals[k]`, so the source does not
depend on addresses and is valid for every trial. Calls that cannot be expressed (PYTHON device,
custom functions, anything unsupported) split the linear into segments; those run through the
ordinary executor between segments, so correctness never depends on full coverage.

The reference does exactly this in `NativeReplay`; it cannot be reused here because it imports
five plan classes (`RockchipBatchedMatmul`, `GroupedMatmul`, `RoutedMatmul`, `BucketedMatmul`,
`AttentionProgram`) that do not exist in this tree's `ops_rockchip.py`.
"""
from __future__ import annotations

import ctypes
import pathlib
import time
from collections.abc import Callable
from dataclasses import dataclass

from tinygrad.dtype import AddrSpace
from tinygrad.device import Buffer
from tinygrad.engine import realize as _R
from tinygrad.runtime.autogen import libc
from tinygrad.runtime.support.c import DLL
from tinygrad.runtime.support.elf import elf_loader
from tinygrad.runtime.support.jit_program import JITProgram
from tinygrad.uop.ops import Ops, UOp

# Validate descriptors against exec_kernel's own resolution, without executing anything.
# A wrong address in the emitted C is a segfault; a mismatch here names it instead.
VALIDATE_ONLY = False
MEMSET_FILLS = False   # ABBA-only; see ab_fills.py
# Profiling counters are OPT-IN. `run()` used to update them on every emitted call even with
# TRACE/CALL_TRACE off: two `perf_counter()` reads, a `Device["ROCKCHIP:0"]` lookup with a
# `fused_stats[0]` read inside a try/except, and three dict updates. Gemma4 emits 297 calls per
# decode token, so that bookkeeping sat in the shipped hot path. A tool that reads `stats`
# (attr_by_name, attr_replay, probe_step_overhead, ...) sets this True; benchmarks leave it False.
COLLECT_STATS = False
mismatch: list[str] = []
# One dossier per runtime type that has no usable code address, so the correct attribute
# can be found without guessing (rt.addr covered only a minority of calls).
addr_probe: dict[str, dict] = {}

def _probe_rt(rt) -> None:
  name = type(rt).__name__
  if name in addr_probe:
    return
  attrs = {}
  for a in dir(rt):
    if any(k in a.lower() for k in ("addr", "fxn", "buf", "mem", "code", "lib")):
      try:
        v = getattr(rt, a)
        attrs[a] = f"{type(v).__name__}:{v if isinstance(v, (int, str)) else '...'}"
      except Exception as exc:
        attrs[a] = f"<{type(exc).__name__}>"
  addr_probe[name] = attrs

TRACE = None   # set to a list to record (segment, ms, submit_ms) per call

@dataclass(frozen=True)
class CallTiming:
  name: str
  program: UOp|None
  ms: float
  submit_ms: float
  submits: int
  tasks: int

CALL_TRACE: tuple[list[CallTiming], Callable[[], tuple[float, int, int]]]|None = None
FALLBACK_SAMPLES: list[str] = []
REPLAY_SOURCE_OUT: pathlib.Path|None = pathlib.Path("docs/rknpu/results/replay-c/last_source.c")

stats = {"linear": 0, "c_ms": 0.0, "py_ms": 0.0, "arr_ms": 0.0, "segs": 0, "by_seg": {}, "built": 0, "fell_back": 0, "segments": 0, "calls_c": 0,
         "calls_py": 0, "compile_ms": 0.0, "exec_ms": 0.0, "probe_ms": 0.0, "reasons": {},
         "borrowed": 0, "borrow_bytes": 0, "borrow_init": 0}


class Unsupported(Exception):
  pass


def _reason(tag: str) -> None:
  stats["reasons"][tag] = stats["reasons"].get(tag, 0) + 1


def _desc_key(node, inputs):
  """('b', i, off) = in[i] + off;  ('c', None, value) = constant. Also returns the copy key."""
  if any(u.is_variable for u in node.toposort()):
    raise Unsupported("symbolic view")
  r = _R._resolve(node, inputs)
  if r.op is Ops.PARAM:
    try: buf = inputs[int(r.arg)].buffer
    except Exception: buf = None
    return ("b", int(r.arg), 0), ((id(buf.base), buf.offset, buf.nbytes) if isinstance(buf, Buffer) else None)
  buf = r.buffer
  if not isinstance(buf, Buffer):
    raise Unsupported(f"non-buffer {r.op}")
  if buf.device.split(":")[0] != "CPU":
    raise Unsupported(f"device {buf.device}")
  raw = buf.get_buf(buf.device)
  if not isinstance(raw, int):
    raise Unsupported("no address")
  # exec_kernel passes `resolved_buffer.get_buf(device)` verbatim -- get_buf() already
  # includes the buffer's offset. So an argument that IS one of the inputs contributes
  # `in[i] + 0`, and anything else is baked as the exact address exec_kernel would use.
  # Matching by `base` and adding `buf.offset` on top of get_buf() is what put every
  # buffer pointer 2,097,152 bytes out in the audit.
  key = (id(buf.base), buf.offset, buf.nbytes)
  for i, u in enumerate(inputs):
    if u.buffer is buf:
      return ("b", i, 0), key
  return ("c", None, raw), key


def _desc(node, inputs):
  return _desc_key(node, inputs)[0]


class Compiled:
  """Compiled segments for one captured linear, plus its input count and var order."""

  def __init__(self, lib, seg_names, plan, n_inputs, var_order, ids, per_call=(), bound=None, names=(), call_sites=None):
    self.lib, self.seg_names, self.plan = lib, seg_names, plan
    self.n_inputs, self.var_order, self.ids = n_inputs, var_order, ids
    self.per_call = per_call          # (call, ast, descs) for descriptor validation
    self.bound = dict(bound or {})    # capture-time bound variables
    self.names = tuple(names)         # kernel name per emitted call index
    self.call_sites = {} if call_sites is None else call_sites
    # Resolved (function, payload) list in plan order, built once on the first fast run so the
    # shipped loop does no dict lookups per emitted call.
    self._fast: tuple | None = None
    # Resolve each segment's C entry point once. The 2B decode calls this 131 times per step; the
    # `getattr(self.lib, ...)` + `restype` assignment per call is pure overhead in the shipped path.
    # Measured 69.53 -> 69.42 ms/token, and the 70.37 outlier disappeared.
    self._fns: dict = {}
    # `get_buf` resolves through the device's storage layer and is not free (measured 0.28 ms per
    # call for 167 inputs after the storage refactor). JIT steps pass the same input UOps every
    # time, so keep the packed address array until the tuple changes.
    self._in_key: tuple | None = None
    self._in_arr = None

  def run(self, ctx, opaque_runner):
    import time as _t
    _t0 = _t.perf_counter()
    in_key = ctx.input_uops
    if in_key != self._in_key:
      in_arr = (ctypes.c_void_p * max(1, self.n_inputs))()
      for i, u in enumerate(ctx.input_uops[:self.n_inputs]):
        b = u.buffer
        in_arr[i] = b.get_buf(b.device) + b.offset
      self._in_key, self._in_arr = in_key, in_arr
    else:
      in_arr = self._in_arr
    seg2name = None
    if TRACE is not None and len(self.names) == sum(1 for k, _ in self.plan if k == "c"):
      seg2name, _i = {}, 0
      for _k, _p in self.plan:
        if _k == "c":
          seg2name[_p] = self.names[_i]
          _i += 1
    vals = [int(ctx.var_vals[k]) for k in self.var_order] if self.var_order else [0]
    v_arr = (ctypes.c_uint64 * len(vals))(*vals)
    call_trace = CALL_TRACE
    if call_trace is not None and len(self.call_sites) != len(self.seg_names):
      raise RuntimeError("CALL_TRACE requires one operation per compiled segment")
    stats["arr_ms"] += (_t.perf_counter() - _t0) * 1e3
    # Shipped path: one ctypes call per segment and nothing else (see COLLECT_STATS). The plan and
    # its argument arrays are identical for every segment in a token, so the only per-segment work
    # left is the call itself.
    if not COLLECT_STATS and call_trace is None and TRACE is None:
      fast = self._fast
      if fast is None:
        resolved = []
        for kind, payload in self.plan:
          if kind != "c":
            resolved.append((None, payload))
            continue
          fn = self._fns.get(payload)
          if fn is None:
            fn = self._fns[payload] = getattr(self.lib, payload)
            fn.restype = ctypes.c_int
          resolved.append((fn, payload))
        fast = self._fast = tuple(resolved)
      for fn, payload in fast:
        if fn is None:
          opaque_runner(payload)
        elif fn(in_arr, v_arr) != 0:
          return False
      return True
    for kind, payload in self.plan:
      if kind == "c":
        _c0 = _t.perf_counter()
        _s0 = 0
        if call_trace is None:
          try:
            from tinygrad import Device as _D
            _s0 = _D["ROCKCHIP:0"].hw.fused_stats[0]
          except Exception:
            pass
        fn = self._fns.get(payload)
        if fn is None:
          fn = self._fns[payload] = getattr(self.lib, payload)
          fn.restype = ctypes.c_int
        if call_trace is None:
          rc = fn(in_arr, v_arr)
        else:
          events, counters = call_trace
          name, program = self.call_sites[payload]
          _p0 = _t.perf_counter()
          submit0, count0, tasks0 = counters()
          stats["probe_ms"] += (_t.perf_counter() - _p0) * 1e3   # instrument cost, not workload
          begin = _t.perf_counter()
          rc = fn(in_arr, v_arr)
          elapsed = (_t.perf_counter() - begin) * 1e3
          _p0 = _t.perf_counter()
          submit1, count1, tasks1 = counters()
          stats["probe_ms"] += (_t.perf_counter() - _p0) * 1e3
          events.append(CallTiming(name, program, elapsed, submit1-submit0, count1-count0, tasks1-tasks0))
        if TRACE is not None:
          _s1 = 0
          try:
            from tinygrad import Device as _D2
            _s1 = _D2["ROCKCHIP:0"].hw.fused_stats[0]
          except Exception:
            pass
          TRACE.append(((seg2name or {}).get(payload, payload), (_t.perf_counter()-_c0)*1e3, (_s1-_s0)/1e6))
        _dt = (_t.perf_counter() - _c0) * 1e3
        stats["c_ms"] += _dt
        # keyed by object: segment names repeat across JITs, so a bare name collides
        k = (id(self), payload)
        stats["by_seg"][k] = stats["by_seg"].get(k, 0.0) + _dt
        stats["segs"] += 1
        if rc != 0:
          if call_trace is not None: raise RuntimeError(f"traced segment {payload} returned {rc}")
          return False
      else:
        if call_trace is not None:
          # Diagnostics: attribute the opaque fallback and keep the first three payloads.
          events, counters = call_trace
          if len(FALLBACK_SAMPLES) < 3: FALLBACK_SAMPLES.append(str(payload)[:4000])
          submit0, count0, tasks0 = counters()
          begin = _t.perf_counter()
          opaque_runner(payload)
          elapsed = (_t.perf_counter() - begin) * 1e3
          submit1, count1, tasks1 = counters()
          events.append(CallTiming("fb:" + str(payload)[:80], None, elapsed, submit1-submit0, count1-count0, tasks1-tasks0))
        else:
          _p0 = _t.perf_counter()
          opaque_runner(payload)
          stats["py_ms"] += (_t.perf_counter() - _p0) * 1e3
    return True


class _JITLib:
  """A `ctypes.CDLL` face over `JITProgram`: `getattr(lib, "seg0")` -> a ctypes callable.

  `Compiled` only ever does `getattr(self.lib, payload)`, assigns `.restype` and calls it with
  `(void **in, U64 *vals)`, so this is the whole surface. The program is held here, and `Compiled`
  holds this, so the R-X image outlives every segment call.
  """

  def __init__(self, prog: JITProgram):
    self.prog, self._cache = prog, {}

  def __getattr__(self, name: str):
    fn = self._cache.get(name)
    if fn is None:
      fn = self._cache[name] = self.prog.fn(name, ctypes.c_int, ctypes.POINTER(ctypes.c_void_p),
                                            ctypes.POINTER(ctypes.c_uint64))
    return fn


def _preflight(prog: JITProgram, seg_names: list[str]) -> None:
  """JITProgram maps the image R-X, so a writable section makes every store fault. Fail here, named.

  The emitted source has file-scope state only in the SITE_* modes; builds with those on must not
  reach this loader. The section walk is the same static layout `symbol_offsets` already computes.
  """
  _, sections, _ = elf_loader(prog.obj, link_libs=list(DLL._loaded_.values()), link_syms={})
  writable = [s.name for s in sections if s.header.sh_flags & libc.SHF_WRITE]
  if writable:
    raise Unsupported(f"jit image has writable sections {writable}; JITProgram maps R-X only")
  missing = [n for n in seg_names if n not in prog.syms]
  if missing:
    raise Unsupported(f"jit image missing segments {missing}")


def _expected_args(call, ast, ctx):
  """What exec_kernel would pass: ALU scalars, or the buffer handle for each global."""
  resolved = [_R._resolve(call.src[1 + i], ctx.input_uops) for i in ast.arg.globals]
  prg = {i: b.ensure_allocated() for i, b in zip(ast.arg.globals, [b.buffer for b in resolved])}
  vv = {**ctx.var_vals, **{x.expr: x.arg.val for x in call.src[1:] if x.is_bound_var}}
  out = []
  for p in ast.kernel_params:
    if p.addrspace is AddrSpace.ALU:
      out.append(vv[p.expr] if p.is_variable else _R._resolve(call.src[1 + p.arg.slot], ctx.input_uops).val)
    else:
      out.append(prg[p.arg.slot].get_buf(_R.to_tuple(call.device)[0]))
  return out


# Calls emitted per replay segment. 64 is the shipped value (the minimum of the measured curve);
# 1 makes every call its own segment, which is the mode `docs/rknpu/results/decode-kernels/MANIFEST.md`
# was generated in -- per-kernel rows instead of 16 `seg*` rows. Tools that need per-kernel
# resolution set this before the replay is compiled; it was a local inside `build()` until then,
# which is why re-running the dump silently overwrote the per-kernel table with segments.
MAX_CALLS_PER_SEG = 64

# --- word-load rewrite at replay build -----------------------------------------------------------
# Measured lever: the current decode kernels carry no `rk_pack_load4` rewrite (0 sites against 17 in
# the fast3 capture; 423 instructions against 285; 74.13 us against 41.33 us for the same source with
# the rewrite). Neither the compile hook nor `ClangRenderer.render` fires for these programs, but
# `build` holds the program UOp and its source is in `src[2]`, so the rewrite is applied here.
# SHIPPED: bitwise parity proven with `decode_gate --route logits --bitwise` (GATE OK) against a
# frozen off-arm reference, and greedy ids identical across all four ABBA arms (2/2 rounds).
# ABBA: off 167.84/167.59, on 161.26/160.94 -- median 1.0421, 4/4 pairs.
WORD_LOAD_IN_REPLAY = True
# Empty = every CPU program whose source actually carries the byte-assembly pattern. Matching by name
# was the defect: the arm reached `build` (849 calls, flag=True) but the name test never fired. The
# rewrite itself is the filter -- `word_loads` returns the source unchanged when there is nothing to
# rewrite.
# The reference splits three kernels; THREAD_SPLIT carries measured 1.62-1.83x for eight, and the
# post-split census shows the unsplit ones as the largest elementwise rows (E_8_32_4_4 1.47 ms,
# E_3072_3 1.07, E_8192_4/E_16_64_4/E_8192_3 1.15). Enable every kernel the table proves.
WL_ONLY: tuple[str, ...] = ("r_16_32_4", "E_2_16_32_4", "E_1024_4", "E_8_32_4_4", "E_3072_3",
                            "E_8192_4", "E_16_64_4", "E_8192_3")
_wl_cache: dict[tuple[str, str], object] = {}   # (name, source digest): prefill and decode share names but not sources
# Probe-only per-kernel attribution for the replay path. The census cannot do this: with one call
# per segment it puts the executor inside the timer, which inflated the 2B scan by 8x (107.9 vs the
# 13.0 us rkpool measures). Here every emitted call site is wrapped in `clock_gettime` and charged
# to its kernel name, inside the shipped C program, so the number is the replay path's own wall.
# Costs ~2 clock_gettime per call (746 per 2B step, ~20 us), so it is off unless a probe sets it.
SITE_TIMING = False
#: Also record every call's duration in execution order (`replay_sequence`). Off by default: the
#: per-slot sums are all the aggregate tables need, and this adds one store per call plus a 4096-slot
#: array to the emitted source. The per-layer table is the only consumer.
#:
#: `SITE_SEQUENCE` needs `SITE_TIMING`, and `SITE_TIMING` is not free in an A/B: it perturbs the
#: arms differently (measured: the pack's -5.40 ms host win became +26.7 ms with per-call timing on).
#: So the per-layer *A/B* uses `SITE_STAMPS` below, which reads the clock once per marker call.
SITE_SEQUENCE = False
#: One clock read per call whose name contains one of `SITE_STAMP_MATCH`, recording the call's
#: START time in execution order (`replay_stamps`). A layer boundary is a marker, so the wall time
#: between consecutive markers is that layer's time, measured with ~35 clock reads per prefill
#: instead of 1063 pairs. This is what makes a per-layer delta a valid A/B: the instrumentation
#: cost is the same two clock reads per marker in both arms and cannot favour an arm that removes
#: intra-layer calls.
SITE_STAMPS = False
SITE_STAMP_MATCH: tuple[str, ...] = ("rockchip_attn",)
SITE_SLOTS: dict[str, int] = {}
#: Authoritative slot -> name table. The emitted arrays are fixed at `SITE_MAX` slots because a
#: segment is emitted before every later call site is known; sizing them by `len(SITE_SLOTS)` at
#: emission let an early segment write past its own array.
SITE_NAMES: list[str] = []
SITE_MAX = 4096
# Emission order of the replay calls, so a kernel name that appears several times per layer can be
# attributed to the site that emitted it (the table aggregates by name, which cannot tell three
# E_256_4 adds apart).
CALL_ORDER: list[str] = []
COMPILED: list = []


def site_slot(name: str) -> int:
  if name not in SITE_SLOTS:
    if len(SITE_NAMES) >= SITE_MAX:
      raise RuntimeError(f"more than {SITE_MAX} replay call sites")
    SITE_SLOTS[name] = len(SITE_NAMES)
    SITE_NAMES.append(name)
  return SITE_SLOTS[name]
def _wl_program(ast, dev: str):
  """Compile a word-load-rewritten copy of `ast`'s source and return its loaded program, or None."""
  from tinygrad.device import Device
  from tinygrad.renderer import TinyELF
  import thread_split as TS
  src = ast.src[2].arg
  out = TS.transform(src)    # word loads -> four-way split (reference shape)
  if out == src: return None
  d = Device[dev]
  obj = d.compiler.compile(out)
  sig = tuple((p.arg.name, p.arg.addrspace, p.dtype, p._shape) for p in ast.kernel_params)
  target = getattr(ast.arg, "target", None) or getattr(d, "target", None)
  # The rewrite introduced the pool dispatch, so this ELF needs the link. The registry keyed on the
  # input text only covers sources the normal compile path saw; the replay compiles this text itself,
  # so the symbol's presence in the result is the reliable condition.
  links = TS.DATA_LINKS if "rk_ent" in out else getattr(d.compiler, "source_links", {}).get(src, ())
  elf = TinyELF(obj, ast.src[0].arg.function_name, target, sig, ast.key, links)
  prg = d.runtime(elf)
  return prg

# The four-way CPU kernels (`THREAD_SPLIT`) are applied inside `ClangCompiler.compile_cached`, but a
# kernel that the replay inlines into its own C never goes through that function -- it is copied out of
# the capture with the binary from `ast.src[3]`. So their split, which the table says they are supposed
# to have, never ran in this path: on TinyLlama's 128-token prefill `E_32_512_4_4` (12.37 ms),
# `r_128_512_4` (10.33) and `E_65536_4` (6.20) ran serially, 28.9 ms of a 262 ms prefill. This rewrites
# the source with the split only (the word-load pass stays off), compiles it, and hands the call site
# the new address. Splits partition disjoint output ranges, so the result is bitwise; the model-level
# gate is `docs/rknpu/results/attn-port/check_logits.py`.
SPLIT_IN_REPLAY = True
split_stats: dict[str, object] = {"seen": 0, "rewritten": 0, "by_name": {}}
_split_cache: dict[tuple, object] = {}


def _split_program(ast, dev: str):
  """Split-rewritten program for `ast`, or None when the split table does not cover it."""
  from tinygrad.device import Device
  from tinygrad.renderer import TinyELF
  import thread_split as TS
  src = ast.src[2].arg
  out = TS.transform(src, split_only=True)
  if out == src: return None
  d = Device[dev]
  obj = d.compiler.compile(out)
  sig = tuple((p.arg.name, p.arg.addrspace, p.dtype, p._shape) for p in ast.kernel_params)
  target = getattr(ast.arg, "target", None) or getattr(d, "target", None)
  links = TS.DATA_LINKS if "rk_ent" in out else getattr(d.compiler, "source_links", {}).get(src, ())
  elf = TinyELF(obj, ast.src[0].arg.function_name, target, sig, ast.key, links)
  return d.runtime(elf)


# --- borrow: read a copy's producer in place instead of copying it every replay -------------------
# MiniCPM3's decode graph carries the lazy `mla_kb_q8`/`mla_vb_q8` realization (`Tensor(kb8,
# dtype=uint8, device="CPU")` in `tinygrad/llm/model.py`) because the first decode token realized it
# inside the JIT capture. That replays three small copies per layer, every token: kb and vb are
# `mla_native.sizes(40, 64, 256, 32, 64)` = 680 KiB each, plus `mla_native.decode`'s 4-byte Python
# `scale`, all 62 layers under 186 opaque CALL dispatches. Measured 21.5 ms of the 45.8 ms host
# budget (`docs/rknpu/results/m3-sites.json`). The reference replay avoids the equivalent copies with
# `borrow_outputs`/`borrow_batch`/`native_from` (`rockchip_replay.NativeReplay.copy_aliases`): a copy
# whose destination is read by exactly one CPU program is not emitted, and that consumer reads the
# producer's buffer instead. Same rules here, plus a one-time initialization of the destination so a
# graph captured later still finds the bytes.
BORROW_OUTPUTS = True
# How far the reader search may step (the reference's borrow_batch): on, any call that does not
# touch the destination; off, only the call immediately after the copy, the reference's strict
# behavior. MiniCPM3's weight copies sit 10-11 calls before `rockchip_mla_decode`, so the strict
# step declines every borrow. The same rule covers kb and vb as two adjacent copies.
BORROW_BATCH = True
# A borrowed NPU mapping is invalidated with the probed EL0 helper (the reference's native_from),
# which costs far less than the memcpy it replaces. LARGE raises the reference's cap 4 -> 16 MiB.
NATIVE_FROM = True
NATIVE_FROM_LARGE = True


@dataclass(frozen=True)
class _Acc:
  """One buffer argument of one call: view identity, address, and whether that call writes/reads it."""
  key: tuple[int, int, int]           # (id(base), offset, nbytes): the reference's copy key
  addr: int
  nbytes: int
  npu: tuple[int, int, int] | None    # (id(meta), addr, size) when the buffer is an NPU mapping
  write: bool
  read: bool
  slot: int | None                    # input slot when the argument is that input buffer, else None
  npu_ok: bool                        # NPU mapping is cacheable, clean, and aligned for clean_from
  full: bool                          # a copy writes its whole view; a kernel may write part of it


def _acc_of(node, inputs, write: bool, read: bool, full: bool = False) -> _Acc | None:
  """Resolve one call argument to its buffer view, or None when it is not a plain buffer."""
  if any(u.is_variable for u in node.toposort()): return None
  try:
    r = _R._resolve(node, inputs)
    if r.op is Ops.PARAM:
      buf, slot = inputs[int(r.arg)].buffer, int(r.arg)
    else:
      buf = r.buffer
      slot = next((i for i, u in enumerate(inputs) if getattr(u, "buffer", None) is buf), None)
    if not isinstance(buf, Buffer): return None
    buf.ensure_allocated()
    raw = buf.get_buf(buf.device)
  except Exception:
    return None
  if isinstance(raw, int):
    addr, npu, npu_ok = raw, None, True
  else:
    meta, addr = getattr(raw, "meta", None), int(getattr(raw, "addr", 0))
    if meta is None: return None
    size = int(getattr(raw, "size", buf.nbytes))
    npu = (id(meta), addr, size)
    try:
      # The reference's native_from preconditions: a clean, exactly-owned cacheable view whose
      # start is page-aligned inside the mapping, so `clean_from` accepts the range.
      from tinygrad.runtime.autogen import rockchip as rk
      flags = rk.RKNPU_MEM_CACHEABLE | rk.RKNPU_MEM_NON_CONTIGUOUS | rk.RKNPU_MEM_IOMMU_LIMIT_IOVA_ALIGNMENT
      off = raw.dma - int(meta.dma_addr)
      npu_ok = (meta.flags == flags and meta.cpu_clean_version == meta.version
                and 0 <= off <= meta.size - size and not (off & 4095))
    except Exception:
      npu_ok = False
  return _Acc((id(buf.base), buf.offset, buf.nbytes), addr, buf.nbytes, npu, write, read, slot, npu_ok, full) if addr else None


def _overlaps(a: _Acc, b: _Acc) -> bool:
  return a.key[0] == b.key[0] and a.key[1] < b.key[1] + b.key[2] and b.key[1] < a.key[1] + a.key[2]


def _accs_of(c, inputs) -> list[_Acc]:
  """Every buffer argument of one call, with its write/read role."""
  ast = c.body
  if ast.op is Ops.STORE:
    return [a for a in (_acc_of(c.src[1], inputs, True, False, full=True), _acc_of(c.src[2], inputs, False, True)) if a is not None]
  if ast.op is not Ops.PROGRAM or ast.arg is None: return []
  out = []
  for p in ast.kernel_params:
    if p.addrspace is AddrSpace.ALU: continue
    slot = p.arg.slot
    a = _acc_of(c.src[1 + ast.arg.globals[slot]], inputs, slot in ast.arg.outs, slot not in ast.arg.outs or slot in ast.arg.ins)
    if a is not None: out.append(a)
  return out


def _writes_of(c, inputs) -> list[_Acc]:
  """Only the write arguments of one call; the global "is this buffer rewritten" scan needs no reads."""
  ast = c.body
  if ast.op is Ops.STORE:
    a = _acc_of(c.src[1], inputs, True, False, full=True)
    return [a] if a is not None else []
  if ast.op is not Ops.PROGRAM or ast.arg is None: return []
  out = []
  for p in ast.kernel_params:
    if p.addrspace is AddrSpace.ALU or p.arg.slot not in ast.arg.outs: continue
    a = _acc_of(c.src[1 + ast.arg.globals[p.arg.slot]], inputs, True, p.arg.slot in ast.arg.ins)
    if a is not None: out.append(a)
  return out


_CLEAN_FROM: int | None = None


def _clean_from_addr() -> int | None:
  """Address of the probed EL0 invalidate, or None when the probe refuses (non-aarch64, no EL0)."""
  global _CLEAN_FROM
  if _CLEAN_FROM is None:
    try:
      from tinygrad.llm.kernels.rockchip_cache import cache_invalidator
      _CLEAN_FROM = int(ctypes.cast(cache_invalidator(), ctypes.c_void_p).value or -1)
    except Exception:
      _CLEAN_FROM = -1
  return None if _CLEAN_FROM == -1 else _CLEAN_FROM


def _dead_after(j, dst, accs, n) -> bool:
  """No read of `dst`'s old bytes after call j before a proven full write (the reference's dead_after).

  The destination is per-token scratch, so a later writer may reuse its arena range. Stale ranges
  shrink as full writes land, which is what lets a block's copy live inside a range a later block
  partially overwrote: only bytes that no write replaced still matter.
  """
  stale = [(dst.key[0], dst.key[1], dst.key[1] + dst.key[2])]
  for k in range(j + 1, n):
    acc = accs(k)
    touch = [a for a in acc if any(a.key[0] == base and a.key[1] < end and start < a.key[1] + a.key[2]
                                   for base, start, end in stale)]
    if any(a.read for a in touch): return False
    for a in touch:
      if not (a.write and a.full): continue
      first, last = a.key[1], a.key[1] + a.key[2]
      shrunk = []
      for base, start, end in stale:
        if a.key[0] != base:
          shrunk.append((base, start, end))
          continue
        if first > start: shrunk.append((base, start, min(end, first)))
        if last < end: shrunk.append((base, max(start, last), end))
      stale = shrunk
    if not stale: return True
  return True


BORROW_DEBUG = 4   # declined large copies whose keys and failing rule are kept in stats["borrow_debug"]


def _borrow_candidate(i, calls, inputs, accs, writes, clean_from):
  """(consumer, dst, src) for copy i, or a one-line reason the borrow rules decline it."""
  c = calls[i].without_after
  dst = _acc_of(c.src[1], inputs, True, False)
  # The destination must be internal storage, not an input the caller owns (the reference excludes
  # roots). A written JIT input is staged into an extern before the linear runs, so only per-plan
  # buffers qualify here.
  if dst is None: return "no destination view"
  if dst.npu is not None: return "destination is an NPU mapping"
  if dst.slot is not None: return "destination is an input"
  src = _acc_of(c.src[2], inputs, False, True)
  if src is None: return "no source view"
  if src.npu is not None:
    # `native_from`: the producer must be a pending NPU output (the reference tracks
    # (id(meta), addr, size)) and the range must fit the probed invalidate.
    limit = 16 << 20 if NATIVE_FROM_LARGE else 4 << 20
    if not (clean_from is not None and src.npu_ok and 0 < src.nbytes <= limit and (src.addr | src.nbytes) & 63 == 0):
      return "NPU source fails the native_from bounds"
    produced = [k for k, row in enumerate(writes[:i]) if any(a.npu == src.npu for a in row)]
    # Without borrow_batch the producer must be the call immediately before the copy, as in the
    # reference's `npu_outputs.get(index-1) == key`.
    if not produced or (not BORROW_BATCH and i - 1 not in produced): return "NPU producer is not pending"
  # The consumer is the first call that touches the destination. The reference finds it by stepping
  # over STOREs only (`while body.op is Ops.STORE`), which assumes the copy sits next to its reader.
  # MiniCPM3's lazy weight copy sits 10-11 calls (9 PROGRAMs) before `rockchip_mla_decode`, so that
  # shortcut declines a borrow the rest of the rules accept. The safety condition is the one the
  # reference checks after the search: nothing touches the destination before the reader. Reads of
  # the source are harmless (it is never written, checked above); with BORROW_BATCH off this keeps
  # the reference's strict copy-only step.
  j = i + 1
  between: list[_Acc] = []
  acc = accs(j) if j < len(calls) else []
  while BORROW_BATCH and j < len(calls) and not any(_overlaps(a, dst) for a in acc):
    between.extend(acc)
    j += 1
    acc = accs(j) if j < len(calls) else []
  if j >= len(calls): return "destination never read"
  readers = [a for a in acc if a.key == dst.key]
  if len(readers) != 1 or not readers[0].read or readers[0].write:
    return f"first touch is not the exact reader: {[(a.key, a.write) for a in acc if _overlaps(a, dst)]}"
  if [a for a in acc if _overlaps(a, dst)] != readers: return "reader touches the destination more than once"
  dev = _R.to_tuple(calls[j].device)[0]
  if calls[j].without_after.body.op is not Ops.PROGRAM or dev.split(":")[0] != "CPU": return "reader is not a CPU program"
  # The copy captured the source bytes at i and the consumer now reads the source at j, so no call
  # between them may change it. Writes before the copy or after the reader do not affect that read.
  if any(a.write and _overlaps(a, src) for a in between): return "source written before the reader"
  # The destination is per-token scratch: later calls reuse the arena. That is safe once every
  # later read of this range comes after a full overwrite (the reference's dead_after). A stale
  # build-time initialization is never read, because any later reader either follows a covering
  # write or runs in a graph that re-plans its own copy.
  if not _dead_after(j, dst, accs, len(calls)): return "destination read after the reader before a full overwrite"
  return (j, dst, src)


def _borrow_dossier(i, calls, inputs, accs, why):
  """Keys and first touching call for a declined copy, so a bench log names the rule that fired."""
  c = calls[i].without_after
  dst = _acc_of(c.src[1], inputs, True, False)
  src = _acc_of(c.src[2], inputs, False, True)
  first = None
  if dst is not None:
    for j in range(i + 1, len(calls)):
      hit = [a for a in accs(j) if _overlaps(a, dst)]
      if hit:
        first = {"call": j, "body": str(calls[j].without_after.body.op), "device": str(calls[j].device),
                 "keys": [a.key for a in hit], "writes": [a.write for a in hit]}
        break
  return {"copy": i, "nbytes": c.src[1].max_numel() * c.src[1].dtype.itemsize, "why": why,
          "dst": None if dst is None else {"key": dst.key, "addr": dst.addr, "slot": dst.slot},
          "src": None if src is None else {"key": src.key, "addr": src.addr, "slot": src.slot}, "first": first}


def _borrow_plan(calls, inputs):
  """({(consumer, key): address}, {copy: nbytes}, {consumer: [(addr, nbytes)]}) from the borrow rules.

  A copy is dropped only when its destination is internal CPU storage written by this copy alone,
  its source a captured buffer (or an extern input, which the JIT hands over at a fixed address)
  that no call writes, and its first reader a CPU program reading exactly the copied view. The
  consumer reads the source instead. The destination is also initialized once here, so a graph
  captured later still finds the bytes (`dead_after` guards the same lifetime inside the
  reference's single linear; a captured graph outlives the build here). `borrow_batch` controls how
  far the reader search may step: any call that does not touch the destination, or copies only.
  """
  aliases, skip, invalidate = {}, {}, {}
  if not BORROW_OUTPUTS or VALIDATE_ONLY: return aliases, skip, invalidate
  writes = [_writes_of(c.without_after, inputs) for c in calls]
  cache: dict[int, list[_Acc]] = {}
  def accs(j: int) -> list[_Acc]:
    """One resolve per call, shared by every candidate window and dead_after scan."""
    if j not in cache: cache[j] = _accs_of(calls[j].without_after, inputs)
    return cache[j]
  clean_from = _clean_from_addr() if NATIVE_FROM else None
  debug = stats.get("borrow_debug")
  if not isinstance(debug, list): debug = stats["borrow_debug"] = []
  for i, call in enumerate(calls):
    if call.without_after.body.op is not Ops.STORE: continue
    result = _borrow_candidate(i, calls, inputs, accs, writes, clean_from)
    if not isinstance(result, tuple):
      # Keep a dossier for the large copies so a bench log names the rule that declined them.
      nbytes = call.without_after.src[1].max_numel() * call.without_after.src[1].dtype.itemsize
      if BORROW_DEBUG and nbytes >= 65536 and len(debug) < BORROW_DEBUG:
        debug.append(_borrow_dossier(i, calls, inputs, accs, result))
      continue
    j, dst, src = result
    # An input is addressed through `in[]` (the caller may hand a different buffer to a later
    # replay); a captured buffer is baked, exactly as `_desc` would emit it.
    src_expr = f"((U64)in[{src.slot}] + 0)" if src.slot is not None else f"{src.addr}ULL"
    if src.npu is not None:
      invalidate.setdefault(j, []).append((src.addr, src.nbytes))
    else:
      ctypes.memmove(dst.addr, src.addr, dst.nbytes)   # initialize once; a later graph reads this
      stats["borrow_init"] += dst.nbytes
    aliases[(j, dst.key)] = src_expr
    skip[i] = dst.nbytes
    stats["borrowed"] += 1
    stats["borrow_bytes"] += dst.nbytes
  return aliases, skip, invalidate


def build(linear, inputs):
  """Return a Compiled for this (linear, input set) or raise Unsupported."""
  stats["linear"] += 1
  n_inputs = len(inputs)
  var_order: list[str] = []
  per_call: list[tuple] = []
  bound: dict[str, int] = {}
  call_names: list[str] = []
  call_sites: dict[str, tuple[str, UOp|None]] = {}
  calls_in_body = 0
  plan: list[tuple[str, object]] = []       # ('c', seg_name) | ('py', call)
  body: list[str] = []
  seg_idx = 0

  def flush():
    nonlocal body, seg_idx, calls_in_body
    if not body:
      return
    calls_in_body = 0
    name = f"seg{seg_idx}"
    idx = seg_idx
    seg_idx += 1
    plan.append(("c", name))
    if SITE_TIMING:
      # Segment envelope: everything the segment function itself spends, which is the argument
      # packing (`a[i]=...`) plus the indirect calls. The per-call-site counters sit inside this, so
      # envelope - sum(call sites) isolates the packing loop -- the one region no counter has covered.
      inner = ("  long _e0[2],_e1[2];\n  clock_gettime(1,_e0);\n" + "\n".join(body) +
               f"\n  clock_gettime(1,_e1);\n  rt_env[{idx}] += (U64)(_e1[0]-_e0[0])*1000000000ULL"
               " + (U64)(_e1[1]-_e0[1]);\n  return 0;\n")
    else:
      inner = "\n".join(body) + "\n  return 0;\n"
    src.append(f"int {name}(void **in, U64 *vals) {{\n  U64 a[64];\n" + inner + "}")
    body = []
    stats["segments"] += 1
    return name

  src: list[str] = []
  # Borrowing is a build-time rewrite: the plan names the copies to drop and the argument each
  # consumer reads instead. Only graphs that carry a non-CPU-source copy (a lazy host tensor, or an
  # NPU output) can borrow, so linears without one pay nothing.
  borrow_aliases, borrow_skip, borrow_invalidate = ({}, {}, {})
  if any(c.body.op is Ops.STORE and _R.to_tuple(c.device)[0].split(":")[0] != "CPU" for c in linear.src):
    try:
      borrow_aliases, borrow_skip, borrow_invalidate = _borrow_plan(linear.src, inputs)
    except Exception as exc:
      # A plan that cannot be proven keeps the ordinary copies; it must never break the replay.
      _reason(f"borrow {type(exc).__name__}: {exc}")

  # Replace a generated zero-fill kernel with memset of the identical bytes. Measured 25x faster
  # per call in isolation (19.33 -> 4.21 ms of fill time), but only the in-process ABBA can tell
  # whether that reaches the wall -- so this ships off and is toggled by ab_fills.py.
  _ANSI = __import__("re").compile(r"\x1b\[[0-9;]*m")
  _KNOWN_FILL_BYTES = (("E_131072", 131072*16), ("E_81920", 81920*8))
  _FILL_NBYTES: dict[str, int] = {}
  def _fill_nbytes(name: str, ast) -> int:
    if name in _FILL_NBYTES: return _FILL_NBYTES[name]
    nb = 0
    try:
      nodes = list(ast.toposort())
      bufs = [n for n in nodes if n.op is Ops.BUFFER]
      st = [n for n in nodes if n.op is Ops.STORE]
      if len(bufs) == 1 and st:
        v = st[0].src[1]
        if v.op is Ops.CONST and float(v.arg) == 0.0:
          nb = st[0].src[0].max_numel() * bufs[0].dtype.itemsize
    except Exception:
      nb = 0
    # The AST walk above does not recognise these in this tree (measured: memset_fills stayed 0),
    # so fall back to the two known state fills by name. Sizes are the emitted stores' widths:
    # 131072 float4 of f32 and 81920 float4 of f16.
    if nb == 0:
      for _pre, _sz in _KNOWN_FILL_BYTES:
        if name.startswith(_pre):
          nb = _sz
          break
    _FILL_NBYTES[name] = nb
    return nb
  for ci, call in enumerate(linear.src):
    c = call.without_after
    ast = c.body
    # A borrowed copy never runs: its consumer reads the producer's buffer instead (see _borrow_plan).
    if ci in borrow_skip:
      continue
    if MEMSET_FILLS:
      try:
        _nm = _ANSI.sub("", getattr(ast.src[0].arg, "name", "") or "")
      except Exception:
        _nm = ""
      _nb = _fill_nbytes(_nm, ast) if _nm else 0
      if _nb:
        try:
          _d = _desc(c.src[1 + ast.arg.globals[0]], inputs)
          _p = ("(void*)((U64)in[%d] + %d)" % (_d[1], _d[2])) if _d[0] == "b" else "(void*)(%dULL)" % _d[2]
          body.append(f"  memset({_p}, 0, {_nb}UL);")
          call_names.append("memset_" + _nm)
          stats["memset_fills"] = stats.get("memset_fills", 0) + 1
          calls_in_body += 1
          if calls_in_body >= MAX_CALLS_PER_SEG:
            seg = flush()
            if MAX_CALLS_PER_SEG == 1 and seg is not None: call_sites[seg] = ("memset", None)
          continue
        except Exception:
          pass
    dev = _R.to_tuple(c.device)[0]
    kind = dev.split(":")[0]
    if kind != "CPU":
      _reason(f"device {kind}")
      flush()
      plan.append(("py", c))
      stats["calls_py"] += 1
      continue
    try:
      if ast.op is Ops.STORE:
        d, s = _desc(c.src[1], inputs), _desc(c.src[2], inputs)
        nbytes = c.src[1].max_numel() * c.src[1].dtype.itemsize
        per_call.append(("store", c, d, s, nbytes))
        def ex(x):
          if x[0] == "b":
            return "(void*)((U64)in[" + str(x[1]) + "] + " + str(x[2]) + ")"
          return "(void*)(%dULL)" % x[2]
        body.append(f"  memcpy({ex(d)}, {ex(s)}, {nbytes}UL);")
        if MAX_CALLS_PER_SEG == 1 and (seg := flush()) is not None: call_sites[seg] = ("memcpy", None)
      else:
        if ast.op is not Ops.PROGRAM or ast.arg is None or getattr(c.arg, "hcq", None) is not None:
          raise Unsupported(f"call kind {ast.op}")
        rt = _R.get_runtime(dev, ast)
        if not hasattr(rt, "fxn"):
          raise Unsupported("no fxn")
        # LVP marshals a packed struct and a remote device goes through RPC; calling either
        # as `void(*)(U64,...)` is undefined and would fault.
        if "fxn_sig" not in addr_probe.setdefault("_", {}) and len(addr_probe) < 3:
          addr_probe["_"]["fxn_sig"] = f"{getattr(rt.fxn,'argtypes',None)}/{getattr(rt.fxn,'restype',None)} nparams={len(ast.kernel_params)}"
        if getattr(rt, "lvp", False) or getattr(rt.dev, "remote", None) is not None:
          raise Unsupported("cpu execution mode")
        # `rt.fxn` is a ctypes CFUNCTYPE object; casting it yields a thunk, not the code
        # address, and calling that from C faults on the first call. `rt.addr` is the mmap
        # address the program was loaded at.
        # This tree's CPUProgram builds `fxn = CFUNCTYPE(None, c_void_p)(self.buf.buf)`, so the
        # code lives at `rt.buf.buf` and the entry takes ONE argument: the packed args pointer.
        # `rt.addr` does not exist here, and casting `rt.fxn` yields a thunk, not code.
        addr = None
        stor = getattr(rt, "buf", None)
        if stor is not None and isinstance(getattr(stor, "buf", None), int):
          addr = stor.buf
        if addr is None and isinstance(getattr(rt, "addr", None), int):
          addr = rt.addr
        if addr is None:
          _probe_rt(rt)
          raise Unsupported("no code address")
        if SPLIT_IN_REPLAY:
          _nm = getattr(getattr(ast.src[0], "arg", None), "function_name", "<none>")
          _key = (_nm, __import__("hashlib").sha256(ast.src[2].arg.encode()).hexdigest()[:16])
          if _key not in _split_cache:
            _split_cache[_key] = _split_program(ast, c.device if isinstance(c.device, str) else c.device[0])
            split_stats["seen"] = int(split_stats["seen"]) + 1
            if _split_cache[_key] is not None:
              split_stats["rewritten"] = int(split_stats["rewritten"]) + 1
              split_stats["by_name"][_nm] = split_stats["by_name"].get(_nm, 0) + 1
          _sp = _split_cache[_key]
          if _sp is not None: addr = _sp.buf.buf
        if WORD_LOAD_IN_REPLAY and (not WL_ONLY or ast.src[0].arg.function_name in WL_ONLY):
          _nm = ast.src[0].arg.function_name
          try:
            # prefill and decode emit the same kernel name with different sources; a name-only key
            # served the prefill-compiled variant to the decode step (found by a failing bitwise gate)
            _src = ast.src[2].arg
            _key = (_nm, __import__("hashlib").sha256(_src.encode()).hexdigest()[:16])
            if _key not in _wl_cache: _wl_cache[_key] = _wl_program(ast, dev)
            _prg = _wl_cache[_key]
            if _prg is not None: addr = _prg.buf.buf
          except Exception:
            pass   # a rewrite that cannot compile keeps the captured address
        args = []
        descs_raw: list[tuple] = []
        for p in ast.kernel_params:
          if p.addrspace is AddrSpace.ALU:
            if p.is_variable:
              # `KernelInfo.scalar_arg` is what exec_kernel uses: a bound Variable or a const
              # argument is a literal for this call; only an unbound graph Variable goes through
              # `vals[]`. Custom-kernel placeholders are Variables even when the call passes a
              # const, so `p.expr` alone is not a `ctx.var_vals` key.
              a = c.scalar_arg(p)
              if a.op is Ops.PARAM and a.is_bound_var:
                val = int(a.arg.val)
                args.append(f"{val}ULL")
                descs_raw.append(("c", None, val))
              elif a.op is Ops.PARAM and a.is_variable:
                key = str(a.expr)
                if key not in var_order:
                  var_order.append(key)
                args.append(f"vals[{var_order.index(key)}]")
                descs_raw.append(("v", None, key))
              else:
                val = int(_R._resolve(a, inputs).val)
                args.append(f"{val}ULL")
                descs_raw.append(("c", None, val))
            else:
              val = _R._resolve(c.src[1 + p.arg.slot], inputs).val
              args.append(f"{val}ULL")
              descs_raw.append(("c", None, val))
          else:
            g = ast.arg.globals[p.arg.slot]
            node = c.src[1 + g]
            d, key = _desc_key(node, inputs)
            alias = borrow_aliases.get((ci, key))
            args.append(alias or (f"((U64)in[{d[1]}] + {d[2]})" if d[0] == "b" else f"{d[2]}ULL"))
            descs_raw.append(d)
        _call_name = ast.src[0].arg.name if hasattr(ast.src[0].arg, "name") else str(addr)
        call_names.append(_call_name)
        # `rt.fxn` is CFUNCTYPE(None, c_void_p): ONE argument, a pointer to the packed args
        # buffer. Pass them unpacked and the callee dereferences an address as if it were the
        # buffer, which is the CALL 0 segfault. Pack on the stack, exactly like Program.__call__.
        stores = " ".join(f"a[{i}]={a};" for i, a in enumerate(args))
        # `native_from`: the borrowed NPU mappings were written by their producers, so invalidate
        # each range before the CPU reads it (the reference's clean_from arm).
        for inv in borrow_invalidate.get(ci, ()):
          body.append(f"  if (((int(*)(void*,unsigned long)){_clean_from_addr()}ULL)((void*){inv[0]}ULL,{inv[1]}UL))"
                      f" return {3000000+ci};")
        if SITE_STAMPS and any(_m in _call_name for _m in SITE_STAMP_MATCH):
          slot = site_slot(_call_name)
          body.append(f"  {{long _s0[2];clock_gettime(1,_s0);{stores} "
                      f"((void(*)(void *)){addr}ULL)(a);"
                      f"rt_stamp_site[rt_stampn]={slot};"
                      f"rt_stamp_ns[rt_stampn++]=(U64)_s0[0]*1000000000ULL+(U64)_s0[1];}}")
          calls_in_body += 1
          if calls_in_body >= MAX_CALLS_PER_SEG:
            seg = flush()
            if MAX_CALLS_PER_SEG == 1 and seg is not None: call_sites[seg] = (call_names[-1], ast)
          per_call.append((c, ast, list(descs_raw)))
          continue
        if SITE_TIMING:
          CALL_ORDER.append(_call_name)
          slot = site_slot(_call_name)
          seq_store = (f" rt_seq_site[rt_seqn]={slot};"
                       f" rt_seq[rt_seqn++]=(U64)(_u1[0]-_u0[0])*1000000000ULL+(U64)(_u1[1]-_u0[1]);"
                       if SITE_SEQUENCE else "")
          body.append(f"  {{long _u0[2],_u1[2];clock_gettime(1,_u0);{stores} "
                      f"((void(*)(void *)){addr}ULL)(a);clock_gettime(1,_u1);"
                      f"rt_ns[{slot}]+=(U64)(_u1[0]-_u0[0])*1000000000ULL+(U64)(_u1[1]-_u0[1]);"
                      f"rt_n[{slot}]++;{seq_store}}}")
        else:
          body.append(f"  {stores} ((void(*)(void *)){addr}ULL)(a);")
        calls_in_body += 1
        if calls_in_body >= MAX_CALLS_PER_SEG:
          seg = flush()
          if MAX_CALLS_PER_SEG == 1 and seg is not None: call_sites[seg] = (call_names[-1], ast)
        per_call.append((c, ast, list(descs_raw)))
      stats["calls_c"] += 1
    except (Unsupported, IndexError, AttributeError) as exc:
      _reason(f"{type(exc).__name__}: {exc}")
      flush()
      plan.append(("py", c))
      stats["calls_py"] += 1
  flush()

  if not any(k == "c" for k, _ in plan):
    raise Unsupported("no compilable segment")

  timing_decl = ""
  if SITE_STAMPS:
    timing_decl = (f"extern int clock_gettime(int,void*);\n"
                   f"static unsigned long long rt_stamp_ns[{SITE_MAX}]; static int rt_stamp_site[{SITE_MAX}];"
                   f" static int rt_stampn;\n"
                   "void replay_stamps(unsigned long long *ns, int *sites, int *n) { *n = rt_stampn;\n"
                   "  for (int i = 0; i < rt_stampn; i++) { ns[i] = rt_stamp_ns[i]; sites[i] = rt_stamp_site[i]; }\n"
                   "  rt_stampn = 0; }\n")
  if SITE_TIMING:
    timing_decl = (f"extern int clock_gettime(int,void*);\n"
                   f"static unsigned long long rt_ns[{SITE_MAX}], rt_n[{SITE_MAX}];\n"
                   f"void replay_times(unsigned long long *ns, unsigned long long *n, int maxn) {{\n"
                   + "  for (int i = 0; i < maxn; i++) { ns[i]=rt_ns[i]; n[i]=rt_n[i]; }\n"
                   + "  for (int i = 0; i < 1; i++) rt_ns[i] = rt_ns[i];\n}\n"
                   "static unsigned long long rt_env[64];\n"
                   + ("static unsigned long long rt_seq[4096]; static int rt_seq_site[4096]; static int rt_seqn;\n"
                      "void replay_sequence(unsigned long long *ns, int *sites, int *n) { *n = rt_seqn;\n"
                      "  for (int i = 0; i < rt_seqn; i++) { ns[i] = rt_seq[i]; sites[i] = rt_seq_site[i]; }\n"
                      "  rt_seqn = 0; }\n"
                      if SITE_SEQUENCE else "")
                   + "void replay_env(unsigned long long *out) { for (int i = 0; i < 64; i++) out[i] = rt_env[i]; }\n")
  # The tinygrad ClangCompiler targets a bare ELF (`-ffreestanding -nostdlib`), where the host
  # `string.h` cannot be included; declare the two libc calls the segments make and let
  # `jit_loader` resolve them, as every other generated kernel does.
  source = ("extern void *memcpy(void *, const void *, unsigned long);\n"
            "extern void *memset(void *, int, unsigned long);\n"
            "typedef unsigned long long U64;\n"
            "typedef unsigned long UL;\n" + timing_decl + "\n".join(src))
  t0 = time.perf_counter()
  if SITE_TIMING or SITE_SEQUENCE or SITE_STAMPS:
    raise Unsupported("timing modes emit .bss; JITProgram maps R-X only")
  try:   # keep the emitted source for inspection unless this is a self-contained capture
    if REPLAY_SOURCE_OUT is not None: REPLAY_SOURCE_OUT.write_text(source)
  except OSError:
    pass
  prog = JITProgram(source)   # compile_cached -> symbol_offsets -> jit_loader -> mprotect(R-X)
  stats["compile_ms"] += (time.perf_counter() - t0) * 1e3
  seg_names = [p for k, p in plan if k == "c"]
  _preflight(prog, seg_names)
  comp = Compiled(_JITLib(prog), seg_names, plan,
                  n_inputs, tuple(var_order), tuple(id(u.buffer) for u in inputs),
                  tuple(per_call), bound, tuple(call_names), call_sites)
  COMPILED.append(comp)
  stats["built"] += 1
  return comp


def install() -> None:
  orig = _R.run_linear
  cache: dict[tuple, Compiled] = {}

  def patched(linear, var_vals=None, input_uops=(), update_stats=True, jit=False, wait=False):
    if not jit or linear.op is not Ops.LINEAR or len(linear.src) == 0:
      return orig(linear, var_vals, input_uops, update_stats, jit, wait)
    inputs = tuple(input_uops)
    key = (id(linear),)
    comp = cache.get(key)
    ctx = _R.ExecContext(var_vals or {}, inputs, False, True, wait)
    if comp is None:
      try:
        comp = build(linear, inputs)
      except Exception as exc:
        _reason(f"build {type(exc).__name__}: {exc}")
        stats["fell_back"] += 1
        return orig(linear, var_vals, input_uops, update_stats, jit, wait)
      cache[key] = comp
    if VALIDATE_ONLY:
      # Compare every emitted descriptor with what exec_kernel would pass, then run the
      # ordinary executor. No pointer is dereferenced, so a wrong descriptor names itself
      # instead of segfaulting.
      in_addrs = [u.buffer.get_buf(u.buffer.device) for u in ctx.input_uops]
      bad = 0
      for entry in comp.per_call:
        if entry[0] == "store":
          _, c, d, s, nbytes = entry
          try:
            bufs, _ = next(iter(_R.unwrap_multi(c, _R.resolve_params(c, ctx.input_uops))))
            dest, src = bufs[0].ensure_allocated(), bufs[1].ensure_allocated()
            want_n = src.as_memoryview(allow_zero_copy=True).nbytes
            got_d = in_addrs[d[1]] + d[2] if d[0] == "b" else d[2]
            got_s = in_addrs[s[1]] + s[2] if s[0] == "b" else s[2]
            if got_d != dest.get_buf(dest.device): mismatch.append("store dst %s vs %s" % (got_d, dest.get_buf(dest.device)))
            if got_s != src.get_buf(src.device): mismatch.append("store src %s vs %s" % (got_s, src.get_buf(src.device)))
            if nbytes != want_n: mismatch.append("store nbytes %d vs %d" % (nbytes, want_n))
          except Exception as exc:
            mismatch.append("store audit %s: %s" % (type(exc).__name__, exc))
          continue
        call, ast, descs = entry
        resolved = [_R._resolve(call.src[1 + i], ctx.input_uops) for i in ast.arg.globals]
        prg = {i: b.ensure_allocated() for i, b in zip(ast.arg.globals, [x.buffer for x in resolved])}
        vv = {**ctx.var_vals, **{x.expr: x.arg.val for x in call.src[1:] if x.is_bound_var}}
        want = []
        for pp in ast.kernel_params:
          if pp.addrspace is AddrSpace.ALU:
            want.append(vv[pp.expr] if pp.is_variable else _R._resolve(call.src[1 + pp.arg.slot], ctx.input_uops).val)
          else:
            want.append(prg[pp.arg.slot].get_buf(_R.to_tuple(call.device)[0]))
        got = [(in_addrs[d[1]] + d[2]) if d[0] == "b" else (vv[d[2]] if d[0] == "v" else d[2])
               for d in descs]
        if len(want) != len(got):
          mismatch.append("arity %d vs %d" % (len(want), len(got)))
        else:
          for k, (a, b2) in enumerate(zip(want, got)):
            if a != b2:
              mismatch.append("arg%d exec=%s replay=%s" % (k, a, b2))
              break
        bad += 1
        if len(mismatch) >= 6: break
      stats["exec_ms"] += 0.0
      return orig(linear, var_vals, input_uops, update_stats, jit, wait)
    t0 = time.perf_counter()
    ok = comp.run(ctx, lambda c: _R.pm_exec.rewrite(c, ctx))
    stats["exec_ms"] += (time.perf_counter() - t0) * 1e3
    if not ok:
      stats["fell_back"] += 1
      return orig(linear, var_vals, input_uops, update_stats, jit, wait)

  _R.run_linear = patched
  import tinygrad.engine.jit as J
  J.run_linear = patched
