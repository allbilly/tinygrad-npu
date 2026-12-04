#!/usr/bin/env python3
"""Does splitting an INT8 matmul into narrower column calls make it faster?

Hypothesis under test, from the kernel dump: the reference tiles its FFN matmuls at
<=12288 total width (2 x 6144 for gate+up) and reaches ~1000+ GMAC/s, while our single
n=9216 / n=8192 calls run at ~450 GMAC/s. Our own `fuse_linears` was rejected at
"n=19456 exceeds the 12288 prefill width" (+14.7% prefill). If width is the cause, two
narrow calls must beat one wide call of the same total work.

Method: same MACs, same k, same m, only the column split differs. Both arms use the real
fused path (`_FusedInt8Plan`, including quantise + syncs + submit + dequantise), so this is
an in-model per-call measurement, not an isolated kernel.

Usage: PARALLEL=0 DEV=CPU:CLANG .venv/bin/python extra/rockchip/probe_nwidth.py [reps]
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

M, K = 64, 2560
REPS = int(sys.argv[1]) if len(sys.argv) > 1 else 40


def build(dev, n: int, weight, w_scale):
  return NL._FusedInt8Plan(dev, m=M, n=n, k=K, depth_in=K, cores=3, column_offset=0,
                           row_stride=K, row_offset=0, k_offset=0,
                           weight_dma=weight.dma, w_scale_addr=w_scale.addr)


def timed(plan, x, reps: int) -> float:
  plan(x).realize()
  ts = []
  for _ in range(reps):
    t0 = time.perf_counter()
    plan(x).realize()
    ts.append((time.perf_counter() - t0) * 1e3)
  return st.median(ts)


def main() -> int:
  assert NL.PARALLEL_DEQUANT is False, "run on the committed serial emitter"
  dev = Device["ROCKCHIP:0"]
  rng = np.random.default_rng(0)
  wide = 9216
  codes = rng.integers(-127, 128, size=wide * K, dtype=np.int16).astype(np.int8)
  weight = dev.allocate(wide * K)
  dev.allocator._copyin(weight, memoryview(bytearray(codes.tobytes())))
  scales = (np.abs(rng.standard_normal(wide)).astype(np.float32) / 127.0)
  w_scale = dev.allocate(wide * 4)
  dev.allocator._copyin(w_scale, memoryview(bytearray(scales.tobytes())))
  x = Tensor(((np.arange(M * K, dtype=np.float32) % 97) / 97.0 - 0.5).reshape(M, K),
             device="CPU").contiguous().realize()

  print(f"m={M} k={K} total columns={wide}  reps={REPS}\n")
  arms = [(wide,), (wide // 2, wide // 2), (wide // 3, wide // 3, wide // 3)]
  print(f"{'arm':22} {'ms total':>9} {'ms/call':>8} {'MACs':>10} {'GMAC/s':>8}")
  results = {}
  for split in arms:
    if any(s % 32 for s in split):
      print(f"{str(split):22} skipped (not multiple of 32)")
      continue
    NL._FUSED_PROGRAMS.clear()
    plans = []
    for i, n in enumerate(split):
      off = sum(split[:i])
      plans.append(build(dev, n, weight, w_scale))
    # column_offset is per-plan in the real model; here each plan reads its own n-wide slice
    def run_all():
      for p in plans:
        p(x).realize()
    run_all()                                  # warm
    ts = []
    for _ in range(REPS):
      t0 = time.perf_counter()
      run_all()
      ts.append((time.perf_counter() - t0) * 1e3)
    ms = st.median(ts)
    mac = M * sum(split) * K
    results[split] = ms
    label = "+".join(str(s) for s in split)
    print(f"{label:22} {ms:9.3f} {ms/len(split):8.3f} {mac/1e6:9.1f}M {mac/ms/1e6:8.1f}")

  base = results.get((wide,))
  if base:
    print()
    for split, ms in results.items():
        if split == (wide,): continue
        print(f"split {split} vs one call: {ms-base:+.3f} ms  ({100*(ms-base)/base:+.1f}%)"
              f"  {'NARROW WINS' if ms < base else 'no gain'}")
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
