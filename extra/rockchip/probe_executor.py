#!/usr/bin/env python3
"""Bucket the per-program host cost that `progcost` reports as "outside every kernel".

`docs/rknpu/results/compare-ours-vs-ref.md` attributes 155.5 ms to "outside every kernel" over
1,006 programs = 155 us each. That number is a residual (`wall - sum(program dur)`), so it
cannot say *what* the time is. This wrapper measures the candidates directly by re-implementing
`run_linear`'s loop with a timer around each step:

    without_after   building the call uop for dispatch (pure Python/UOp)
    track_stats     counters + estimate read + the DEBUG/PROFILE early return
    rewrite         pm_exec pattern match -> exec_kernel/exec_copy (includes the real work)
    loop            the remainder of the Python loop itself

The `rewrite` bucket contains the kernel execution, so it is expected to dominate; the question
is how much `without_after + track_stats + loop` add on top, because that is the part a faster
executor could remove.

Usage: PARALLEL=0 DEV=CPU:CLANG .venv/bin/python extra/rockchip/probe_executor.py -- <bench_llm args>
"""
from __future__ import annotations

import pathlib
import runpy
import sys
import time

HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))

import thread_split  # noqa: E402
import tinygrad.engine.realize as _R  # noqa: E402
from tinygrad.helpers import DEBUG as _DEBUG  # noqa: E402
from tinygrad.uop.ops import Ops as _Ops  # noqa: E402

stats = {"calls": 0, "without_after_ms": 0.0, "track_stats_ms": 0.0, "rewrite_ms": 0.0, "loop_ms": 0.0}
_pc = time.perf_counter


def install() -> None:
  orig = _R.run_linear

  def patched(linear, var_vals=None, input_uops=(), update_stats=True, jit=False, wait=False):
    if linear.op is not _Ops.LINEAR or len(linear.src) == 0 or not jit:
      return orig(linear, var_vals, input_uops, update_stats, jit, wait)
    inputs = tuple(input_uops)
    ctx = _R.ExecContext(var_vals or {}, inputs, update_stats, jit, wait or _DEBUG >= 2)
    calls = linear.src
    t_loop0 = _pc()
    for i in range(len(calls)):
      tA = _pc()
      c = calls[i].without_after
      tB = _pc()
      _R.track_stats(ctx, c, _R.perf_counter_us(), None) if False else None
      tC = _pc()
      ets = _R.pm_exec.rewrite(c, ctx)
      tD = _pc()
      _R.track_stats(ctx, c, _R.perf_counter_us(), ets)
      tE = _pc()
      stats["without_after_ms"] += (tB - tA) * 1e3
      stats["track_stats_ms"] += (tE - tD) * 1e3
      stats["rewrite_ms"] += (tD - tC) * 1e3
    stats["loop_ms"] += (_pc() - t_loop0) * 1e3
    stats["calls"] += len(calls)

  _R.run_linear = patched
  import tinygrad.engine.jit as _J
  _J.run_linear = patched


def main() -> int:
  argv = sys.argv[1:]
  if argv[:1] == ["--"]: argv = argv[1:]
  thread_split.install()
  install()
  sys.argv = [str(HERE / "bench_llm.py"), *argv]
  try:
    runpy.run_path(str(HERE / "bench_llm.py"), run_name="__main__")
  finally:
    # bench_llm calls sys.exit(), so the report must happen in a finally block.
    c = max(1, stats["calls"])
    other = stats["loop_ms"] - stats["without_after_ms"] - stats["rewrite_ms"] - stats["track_stats_ms"]
    print(f"[executor] calls={stats['calls']}")
    print(f"[executor] without_after {stats['without_after_ms']:8.1f} ms  {stats['without_after_ms']/c*1e3:7.1f} us/call")
    print(f"[executor] rewrite       {stats['rewrite_ms']:8.1f} ms  {stats['rewrite_ms']/c*1e3:7.1f} us/call")
    print(f"[executor] track_stats   {stats['track_stats_ms']:8.1f} ms  {stats['track_stats_ms']/c*1e3:7.1f} us/call")
    print(f"[executor] loop residual {other:8.1f} ms  {other/c*1e3:7.1f} us/call", flush=True)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
