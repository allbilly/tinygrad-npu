#!/usr/bin/env python3
"""Hide the blocking NPU ioctl behind the CPU programs that do not read its output.

The fused INT8 Linear (`npu_linear._fused_source`) calls a blocking
`DRM_IOCTL_RKNPU_SUBMIT` from inside one C function. Moving that ioctl to a worker
is NOT safe: `_PAYLOAD_POOL` and `_PLANE_POOL` are shared per geometry on the
assumption that "calls are serial and blocking, so no two plans are ever in
flight together". Two concurrent submits would overwrite each other's payload
and int32 planes.

This patch takes the opposite route. It keeps every NPU call serial, on the
calling thread, and moves the *following independent CPU programs* onto one
worker thread:

    main:  NPU submit i (blocking ioctl)
    worker: the k programs after it that do not read any buffer it writes
    join, then continue with the first program that does read it

Nothing changes inside the fused kernel, the ioctl envelope, the buffers, or
the arithmetic. Ordering is preserved by the join: the reader always sees the
worker's writes and the NPU's writes. `get_call_outs_ins` gives the buffer
indices, so the independence test is on actual resolved buffer identities, not
on names or positions.

Measured headroom (`docs/rknpu/results/compare-ours-vs-ref.md`): 409.5 ms of
blocking ioctl per prefill against 1,839.2 ms of trace work in those windows
(~1,080 ms after the 4-way split). Hiding half of the ioctl is ~-205 ms.
"""
from __future__ import annotations

import threading
import time

from tinygrad.engine import realize as _R
from tinygrad.helpers import DEBUG as _DEBUG
from tinygrad.uop.ops import Ops as _Ops

ENABLE = True  # module constant, not a flag: an A/B imports this module or does not

stats = {"npu_calls": 0, "batches": 0, "moved_calls": 0, "worker_ms": 0.0,
         "blocked_ms": 0.0, "max_batch": 0}


def _is_npu(call) -> bool:
  ast = call.body
  return (ast.op is _Ops.PROGRAM and ast.arg is not None and
          ast.src[0].arg.name.startswith("rockchip_linear_"))


def _buf_ids(call, ctx) -> tuple[set[int], set[int]]:
  ast = call.body
  if ast.op not in (_Ops.PROGRAM, _Ops.STORE) or ast.arg is None: return set(), set()
  resolved = [_R._resolve(call.src[1 + i], ctx.input_uops) for i in ast.arg.globals]
  outs = {id(resolved[i].buffer) for i in ast.arg.outs}
  ins = {id(resolved[i].buffer) for i in ast.arg.ins}
  return outs, ins


class _Worker:
  """One persistent thread, one batch at a time; join before the reader runs."""
  def __init__(self):
    self.cv = threading.Condition()
    self.jobs = None
    self.done = threading.Event()
    self.done.set()  # nothing enqueued yet: the first enqueue is legal
    self.t = threading.Thread(target=self._loop, daemon=True, name="npu-overlap")
    self.t.start()

  def _loop(self):
    while True:
      with self.cv:
        while self.jobs is None: self.cv.wait()
        jobs, wctx = self.jobs
        self.jobs = None
      t0 = time.perf_counter()
      for call in jobs:
        _R.pm_exec.rewrite(call, wctx)
      stats["worker_ms"] += (time.perf_counter() - t0) * 1e3
      self.done.set()

  def enqueue(self, jobs, wctx):
    assert self.done.is_set(), "previous batch not joined"
    self.done.clear()
    with self.cv:
      self.jobs = (jobs, wctx)
      self.cv.notify()

  def wait(self):
    self.done.wait()


def install() -> None:
  worker = _Worker()
  orig = _R.run_linear

  def patched(linear, var_vals=None, input_uops=(), update_stats=True, jit=False, wait=False):
    if not jit or not ENABLE or linear.op is not _Ops.LINEAR or len(linear.src) == 0:
      return orig(linear, var_vals, input_uops, update_stats, jit, wait)
    inputs = tuple(input_uops)
    ctx = _R.ExecContext(var_vals or {}, inputs, update_stats, jit, wait or _DEBUG >= 2)
    calls = linear.src
    i = 0
    while i < len(calls):
      call = calls[i].without_after
      if _is_npu(call):
        stats["npu_calls"] += 1
        outs, _ = _buf_ids(call, ctx)
        j, batch = i + 1, []
        while j < len(calls):
          cj = calls[j].without_after
          if _is_npu(cj): break                      # keep submits serial
          _, cins = _buf_ids(cj, ctx)
          if cins & outs: break                      # first reader: barrier here
          batch.append(cj)
          j += 1
        if stats["npu_calls"] <= 3 and _DEBUG:
          print(f"[overlap] npu#{stats['npu_calls']} outs={len(outs)} batch={len(batch)} "
                f"next={_R.get_call_name(calls[j].without_after, []) if j < len(calls) else 'end'}", flush=True)
        if batch:
          # A separate context with stats off: the worker must not race the
          # main thread on GlobalCounters or on ctx's mutable bookkeeping.
          wctx = _R.ExecContext(ctx.var_vals, ctx.input_uops, False, True, ctx.wait,
                                cache=ctx.cache)
          t0 = time.perf_counter()
          worker.enqueue(batch, wctx)                # returns immediately
          ets = _R.pm_exec.rewrite(call, ctx)        # main thread blocks in the ioctl
          blocked = (time.perf_counter() - t0) * 1e3
          worker.wait()                              # join before the first reader
          stats["blocked_ms"] += blocked
          stats["batches"] += 1
          stats["moved_calls"] += len(batch)
          stats["max_batch"] = max(stats["max_batch"], len(batch))
          _R.track_stats(ctx, call, t0, ets)
          i = j
          continue
      _R.track_stats(ctx, call, _R.perf_counter_us(), _R.pm_exec.rewrite(call, ctx))
      i += 1

  _R.run_linear = patched
  import tinygrad.engine.jit as _J  # jit.py holds its own from-import reference
  _J.run_linear = patched
