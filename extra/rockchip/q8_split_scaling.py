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
import statistics as _st
import sys
import threading
import time

HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))

import numpy as np  # noqa: E402
# Pin first: without this EAS can park pool workers on the A55 cluster, which reads as contention (the
# in-model benches all pin via `bench_llm` -> `decode_measure`). This probe did not, so its first sweep
# measured placement as much as scaling.
import decode_measure  # noqa: E402,F401  (affinity side effect)
import thread_split  # noqa: E402
thread_split.install()

from tinygrad import Tensor  # noqa: E402
from kernels.npu import q8_experts as Q  # noqa: E402

N, K, E = 896, 1280, 64
PAIRS, TOKENS = 768, 128


def _sample_freq(core: int, stop: threading.Event, out: list) -> None:
  path = f"/sys/devices/system/cpu/cpufreq/policy{core}/scaling_cur_freq"
  while not stop.is_set():
    try:
      out.append(int(pathlib.Path(path).read_text()))
    except OSError:
      pass
    time.sleep(0.005)


def bench(threads: int, reps: int = 20, nrows: int = N) -> tuple[float, float]:
  """threads=0 means no split at all; 1..4 is the pool split with that many workers."""
  if threads:
    thread_split.THREAD_SPLIT["q8_grouped"] = 2
    thread_split.THREAD_SPLIT_THREADS = threads
  else:
    thread_split.THREAD_SPLIT.pop("q8_grouped", None)
  Q._grouped_program.cache_clear()          # force the emitter to re-see the transform
  rng = np.random.default_rng(0)
  w = (rng.standard_normal((E, nrows, K)).astype(np.float32) * 0.05)
  plan = Q.Q8Plan(Q.pack_q8(w), nrows, K, rows=1)
  sel = rng.integers(0, E, size=PAIRS).astype(np.int32)
  x = rng.standard_normal((TOKENS, K)).astype(np.float32)
  rowmap = (np.arange(PAIRS) // 6).astype(np.int32)
  s, xt, rm = Tensor(sel), Tensor(x), Tensor(rowmap)
  plan.grouped(s, xt, rm).realize()
  for _ in range(2):
    plan.grouped(s, xt, rm).realize()
  stop, freqs = threading.Event(), []
  sampler = threading.Thread(target=_sample_freq, args=(6, stop, freqs), daemon=True)
  sampler.start()
  t0 = time.perf_counter()
  for _ in range(reps):
    plan.grouped(s, xt, rm).realize()
  ms = (time.perf_counter() - t0) / reps * 1e3
  stop.set(); sampler.join(timeout=1)
  bench.freq = (max(freqs) if freqs else 0, _st.median(freqs) if freqs else 0)
  mac = PAIRS * nrows * K
  return ms, 2 * mac / ms / 1e6          # GFLOP/s


def main() -> int:
  print(f"one grouped projection: {PAIRS} pairs x {N} x {K} = {2 * PAIRS * N * K / 1e9:.2f} GFLOP")
  print(f"{'arm':14}{'ms':>9}{'GFLOP/s':>10}{'per worker':>12}{'speedup':>9}{'':>3}{'clock':>26}")
  serial_ms, serial_gbs = bench(0)
  hi, med = bench.freq
  print(f"{'serial':14}{serial_ms:9.2f}{serial_gbs:10.1f}{'-':>12}{1.0:9.3f}x"
        f"   cpu6 {med/1e6:.2f} GHz (max {hi/1e6:.2f})")
  for t in (1, 2, 4):
    ms, gbs = bench(t)
    hi, med = bench.freq
    print(f"{'split x' + str(t):14}{ms:9.2f}{gbs:10.1f}{gbs / t:12.1f}{serial_ms / ms:8.3f}x"
          f"   cpu6 {med/1e6:.2f} GHz (max {hi/1e6:.2f})")
  print("\nreading: if 'per worker' is flat the limit is contention; if it falls with t, handoff/imbalance;")
  print("if split x1 ~ serial the wrapper costs little and the gap is in the body.")
  print("\nworking-set sweep (4 workers): does a smaller expert row count go faster per FLOP?")
  for nrows in (64, 256, 896):
    ms, gbs = bench(4, nrows=nrows)
    print(f"  n={nrows:4d}  weights {E * nrows * K / 1e6:6.1f} MB  {ms:7.2f} ms  {gbs:6.1f} GFLOP/s")
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
