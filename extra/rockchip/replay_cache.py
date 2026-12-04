#!/usr/bin/env python3
"""Position-indexed replay of JIT-captured CPU kernel launches.

`call.without_after` builds a fresh uop on every dispatch, so uop identity is not
a usable key.  The stable identity is (captured LINEAR, call index, var_vals,
input buffer identities).  On a hit the binding is re-resolved and its buffers
are compared by identity before the cached launch is reused, so a new tensor or
a new JIT capture cannot silently reuse stale pointers.

COPY/STORE and HCQ calls are never replayed: the former have no ProgramInfo and
the latter carry queue/profiling semantics that a bare runtime call would skip.

Measured in-model (results/threadsplit/attrib34): bare 2040.4 ms vs replay-only
1895.9 ms, 1006 hits, 355 NPU submits in both -- -144.5 ms (-7.1%).
"""
from __future__ import annotations

import time

from tinygrad.dtype import AddrSpace
from tinygrad.device import Device as _Device
from tinygrad.engine import realize as _R
from tinygrad.helpers import DEBUG as _DEBUG
from tinygrad.uop.ops import Ops as _Ops

stats = {"hit": 0, "miss": 0, "skip": 0, "rejected": 0, "ns": 0}
# Value keeps the linear, input uops and ast alive so the id()s in the key cannot
# be recycled.  The cache is intentionally process-local and unbounded: a
# benchmark process captures one prefill and one decode LINEAR.
_cache: dict[tuple, tuple] = {}


def _binding(ctx, call, ast):
  resolved = [_R._resolve(call.src[1 + i], ctx.input_uops) for i in ast.arg.globals]
  bufs = [b.buffer for b in resolved]
  outs = []
  for device, (lane, device_vars) in zip(_R.to_tuple(_R.get_call_arg_uops(call)[0].device),
                                         _R.unwrap_multi(call, resolved)):
    if device.split(":")[0] in _R.HOST_DEVS: _Device[device].synchronize(ctx.timeout)
    vv = {**ctx.var_vals, **device_vars, **{x.expr: x.arg.val for x in call.src[1:] if x.is_bound_var}}
    pb = {i: b.ensure_allocated() for i, b in zip(ast.arg.globals, lane)}
    rt = _R.get_runtime(device, ast, cache=ctx.cache)
    gsz, lsz = ast.arg.launch_dims(vv)
    args = [(vv[p.expr] if p.is_variable else _R._resolve(call.src[1 + p.arg.slot], ctx.input_uops).val)
            if p.addrspace is AddrSpace.ALU else pb[p.arg.slot].get_buf(device) for p in ast.kernel_params]
    outs.append((rt, args, gsz, lsz))
  return outs, tuple(id(b) for b in bufs)


def install() -> None:
  _orig = _R.run_linear

  def patched(linear, var_vals=None, input_uops=(), update_stats=True, jit=False, wait=False):
    # Only a captured LINEAR has a stable index -> call mapping.  The capture
    # dispatch and any eager runs keep the original path.
    if not jit:
      return _orig(linear, var_vals, input_uops, update_stats, jit, wait)
    assert linear.op is _Ops.LINEAR
    if len(linear.src) == 0: return
    inputs = tuple(input_uops)
    ctx = _R.ExecContext(var_vals or {}, inputs, update_stats, jit, wait or _DEBUG >= 2)
    for i, call in enumerate(linear.src):
      c = call.without_after
      ast = c.src[0]
      if ast.op is not _Ops.PROGRAM or ast.arg is None or getattr(c.arg, "hcq", None) is not None:
        stats["skip"] += 1
        _R.pm_exec.rewrite(c, ctx)
        continue
      key = (id(linear), i, tuple(sorted(ctx.var_vals.items())), tuple(id(u.buffer) for u in inputs))
      hit = _cache.get(key)
      if hit is not None:
        saved_linear, saved_inputs, saved_ast, saved_ids, binding = hit
        # Re-resolve and compare buffer identities before trusting the binding.
        resolved = [_R._resolve(c.src[1 + j], ctx.input_uops) for j in ast.arg.globals]
        if (saved_linear is linear and saved_ast is ast and saved_inputs == inputs and
            tuple(id(b.buffer) for b in resolved) == saved_ids):
          t0 = time.perf_counter_ns()
          for rt, args, gsz, lsz in binding:
            rt(*args, global_size=gsz, local_size=lsz, wait=ctx.wait, timeout=ctx.timeout)
          stats["hit"] += 1; stats["ns"] += time.perf_counter_ns() - t0
          continue
        stats["rejected"] += 1
      # miss / rejected: normal dispatch, then record the binding it used.
      _R.pm_exec.rewrite(c, ctx)
      binding, buf_ids = _binding(ctx, c, ast)
      _cache[key] = (linear, inputs, ast, buf_ids, binding)
      stats["miss"] += 1

  _R.run_linear = patched
  import tinygrad.engine.jit as _J  # from-import trap: jit.py holds its own reference
  _J.run_linear = patched
