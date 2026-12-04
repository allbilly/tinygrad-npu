#!/usr/bin/env python3
"""Why is our 2560x4096 submit 402 us when the reference's is 352 us?

The down projection is the largest single device item in the decode gap: 96 calls per token,
38.63 ms ours against 33.77 ms theirs at identical geometry, identical call count and identical
weight bytes. Everything about the two calls is the same except how the work is spread over the
three NPU cores, so that is what this varies: the same `n=2560, k=4096` matmul as one task (one
core, n=2560 fits the per-core 4096 limit) and as three tasks (864+864+832, the shipped split).

Measured quantity is `fused_stats[0]`, the submit ioctl duration -- device time, which is stable
to ~1% across runs, unlike the wall. The wall and the submit are both printed so the difference
(quantise + syncs + dequantise) stays visible.

  PARALLEL=0 DEV=CPU:CLANG .venv/bin/python extra/rockchip/probe_down_cores.py [reps]
"""
from __future__ import annotations

import pathlib
import statistics as st
import sys
import time

import numpy as np

HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))

from tinygrad import Device, Tensor  # noqa: E402
from kernels.npu import npu_linear as NL  # noqa: E402

M, N, K = 1, 2560, 4096          # the ffn_down K tile, decode
BYTES = N * K
REPS = int(sys.argv[1]) if len(sys.argv) > 1 else 60


def build(dev, cores: int, weight, w_scale):
  return NL._FusedInt8Plan(dev, m=M, n=N, k=K, depth_in=K, cores=cores, column_offset=0,
                           row_stride=K, row_offset=0, k_offset=0,
                           weight_dma=weight.dma, w_scale_addr=w_scale.addr)


def main() -> int:
  dev = Device["ROCKCHIP:0"]
  FS = dev.hw.fused_stats
  rng = np.random.default_rng(0)
  codes = rng.integers(-127, 128, size=BYTES, dtype=np.int16).astype(np.int8)
  weight = dev.allocate(BYTES)
  dev.allocator._copyin(weight, memoryview(bytearray(codes.tobytes())))
  scales = (np.abs(rng.standard_normal(N)).astype(np.float32) / 127.0)
  w_scale = dev.allocate(N * 4)
  dev.allocator._copyin(w_scale, memoryview(bytearray(scales.tobytes())))
  x = Tensor((np.arange(K, dtype=np.float32) % 97 / 97.0 - 0.5).reshape(1, K),
             device="CPU").contiguous().realize()

  print(f"m={M} n={N} k={K}  {BYTES/1e6:.2f} MB of weights per call  reps={REPS}")
  print(f"ceiling at 33.79 GB/s: {BYTES/33.79e9*1e6:.1f} us\n")
  print(f"{'cores':>5} {'tasks':>5} {'submit us':>10} {'wall us':>8} {'GB/s':>6} {'% ceiling':>9}")
  for cores in (1, 3):
    NL._FUSED_PROGRAMS.clear()
    plan = build(dev, cores, weight, w_scale)
    plan(x).realize()                                  # warm + capture
    sub, wall = [], []
    for _ in range(REPS):
      s0 = FS[0]
      t0 = time.perf_counter()
      plan(x).realize()
      wall.append((time.perf_counter() - t0) * 1e6)
      sub.append((FS[0] - s0) / 1e3)
    s_med, w_med = st.median(sub), st.median(wall)
    print(f"{cores:>5} {plan.key.tasks:>5} {s_med:>10.1f} {w_med:>8.1f} {BYTES/s_med/1e3:>6.1f} "
          f"{100*BYTES/s_med/1e3/33.79:>8.1f}%")
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
