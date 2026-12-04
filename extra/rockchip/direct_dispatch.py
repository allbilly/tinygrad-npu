#!/usr/bin/env python3
"""Replace the generic PatternMatcher dispatch with the three handlers it selects.

pm_exec has exactly four rules: STORE -> exec_copy, PROGRAM -> exec_kernel (or
exec_hcq), custom_function("validate") -> exec_validate.  Running the matcher on
every one of ~1,006 captured calls costs ~0.33 ms/call in-model (attrib33/34:
exec_rewrite 2,254 ms over 1,008 calls against 1,922 ms of kernel work).

This patch keeps the full per-call resolution -- buffers, var_vals, launch dims
are all recomputed by the same exec_kernel/exec_copy functions -- so a new
tensor or a different linear cannot reuse a stale binding.  It only removes the
pattern-match traversal, which is pure overhead once the call shape is known.
"""
from __future__ import annotations

from tinygrad.engine import realize as _R
from tinygrad.helpers import DEBUG as _DEBUG
from tinygrad.uop.ops import Ops as _Ops

stats = {"kernel": 0, "copy": 0, "hcq": 0, "other": 0}


def install() -> None:
  _orig = _R.run_linear

  def patched(linear, var_vals=None, input_uops=(), update_stats=True, jit=False, wait=False):
    assert linear.op is _Ops.LINEAR, f"run_linear calls on {linear.op}"
    if len(linear.src) == 0: return
    inputs = list(input_uops)
    if not jit:
      linear = _R.link_linear(_R.compile_linear(linear, validate=_R.VALIDATE_WITH_CPU, input_uops=inputs, cache=True), input_uops=inputs)
    ctx = _R.ExecContext(var_vals or {}, tuple(inputs), update_stats, jit, wait or _DEBUG >= 2)
    for call in linear.src:
      c = call.without_after
      st = _R.perf_counter_us()
      ast = c.src[0]
      if ast.op is _Ops.STORE:
        ets = _R.exec_copy(ctx, c, ast); stats["copy"] += 1
      elif ast.op is _Ops.PROGRAM and getattr(c.arg, "hcq", None) is not None:
        ets = _R.exec_hcq(ctx, c, ast); stats["hcq"] += 1
      elif ast.op is _Ops.PROGRAM and ast.arg is not None:
        ets = _R.exec_kernel(ctx, c, ast); stats["kernel"] += 1
      else:
        ets = _R.pm_exec.rewrite(c, ctx); stats["other"] += 1
      _R.track_stats(ctx, c, st, ets)

  _R.run_linear = patched
  import tinygrad.engine.jit as _J  # from-import trap: jit.py holds its own reference
  _J.run_linear = patched
