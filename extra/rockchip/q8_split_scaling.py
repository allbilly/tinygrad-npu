#!/usr/bin/env python3
"""Does the DSOCR expert GEMM's four-way split actually scale 4x?

The kernel's aggregate is 86.8 GFLOP/s over 33 projections. Comparing that to an isolated single-threaded
body (40-45 GFLOP/s) required dividing by four, which assumes the split gives 4x - and that had never been
measured for `q8_grouped`. This runs one grouped projection with the transform present and removed.

`_grouped_program` is cached per config and `compile_cached` keys on the source, so the transform only
changes the binary if the cache is cleared between arms - otherwise the second arm silently reuses the
first arm's kernel.

  DEV=CPU .venv/bin/python extra/rockchip/q8_split_scaling.py
"""
from __future__ import annotations

import pathlib
import sys
import time

HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))

import numpy as np  # noqa: E402
import thread_split  # noqa: E402
thread_split.install()

from tinygrad import Tensor  # noqa: E402
import q8_experts as Q  # noqa: E402

N, K, E = 896, 1280, 64
PAIRS, TOKENS = 768, 128


def bench(split: bool, reps: int = 20) -> tuple[float, float]:
  if split:
    thread_split.THREAD_SPLIT["q8_grouped"] = 2
  else:
    thread_split.THREAD_SPLIT.pop("q8_grouped", None)
  Q._grouped_program.cache_clear()          # force the emitter to re-see the transform
  rng = np.random.default_rng(0)
  w = (rng.standard_normal((E, N, K)).astype(np.float32) * 0.05)
  plan = Q.Q8Plan(Q.pack_q8(w), N, K, rows=1)
  sel = rng.integers(0, E, size=PAIRS).astype(np.int32)
  x = rng.standard_normal((TOKENS, K)).astype(np.float32)
  rowmap = (np.arange(PAIRS) // 6).astype(np.int32)
  s, xt, rm = Tensor(sel), Tensor(x), Tensor(rowmap)
  plan.grouped(s, xt, rm).realize()
  for _ in range(2):
    plan.grouped(s, xt, rm).realize()
  t0 = time.perf_counter()
  for _ in range(reps):
    plan.grouped(s, xt, rm).realize()
  ms = (time.perf_counter() - t0) / reps * 1e3
  mac = PAIRS * N * K
  return ms, 2 * mac / ms / 1e9


def main() -> int:
  print(f"one grouped projection: {PAIRS} pairs x {N} x {K} = {2 * PAIRS * N * K / 1e9:.2f} GFLOP")
  print(f"{'arm':16}{'ms':>9}{'GFLOP/s':>10}")
  serial, s_gbs = bench(False)
  split, p_gbs = bench(True)
  print(f"{'serial':16}{serial:9.2f}{s_gbs:10.1f}")
  print(f"{'4-way split':16}{split:9.2f}{p_gbs:10.1f}")
  print(f"\nsplit/serial speedup {serial / split:.3f}x   (4x would be 4.000x)")
  print(f"per-thread rate under split {p_gbs / 4:.1f} GFLOP/s vs {s_gbs:.1f} single-threaded")
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
