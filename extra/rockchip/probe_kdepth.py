#!/usr/bin/env python3
"""Is our INT8 submit time linear in MACs, and does splitting K help?

The prefill NPU row is 610.8-603.2 ms over 355 submits, and the per-geometry
throughput is not flat (`docs/rknpu/results/progcost/trace.jsonl`):

    m=64 n=10240 k=2560   527 GMAC/s
    m=64 n= 8192 k=2560   517
    m=64 n= 9216 k=2560   482
    m=64 n= 4096 k=2560   471
    m=64 n= 2560 k=4096   375   <-- 32% of the row, worst efficiency

That last shape is 194.6 ms of the row. If depth 4096 is intrinsically less
efficient than 2048, splitting each k=4096 submit into two k=2048 submits could
buy time even though it doubles the submit count.

This measures the REAL fused path (`_FusedInt8Plan.__call__`, which includes
quantize + both syncs + submit + dequantize), so the comparison is in-model per
call, not an isolated kernel. Both k values are inside the validated recipe
(512 <= k <= 4096, k % 512 == 0), so nothing here creates a new geometry.

A split in the real model would quantize once and dequantize once; this probe
charges the split arm two quantizes and two dequantizes, so any win it shows is
a lower bound.

Usage: DEV=CPU:CLANG .venv/bin/python extra/rockchip/probe_kdepth.py [reps]
"""
from __future__ import annotations

import pathlib
import statistics
import sys
import time

import numpy as np

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))

from tinygrad import Device, Tensor  # noqa: E402
from kernels.npu import npu_linear as NL  # noqa: E402

REPS = int(sys.argv[1]) if len(sys.argv) > 1 else 60


def make_weight(dev, n: int, k: int):
  """INT8 weights with an fp32 per-column scale, laid out as the packed tile expects."""
  codes = np.random.default_rng(0).integers(-127, 128, size=n * k, dtype=np.int16).astype(np.int8)
  buf = dev.allocate(n * k)
  dev.allocator._copyin(buf, memoryview(bytearray(codes.tobytes())))
  scales = np.abs(np.random.default_rng(1).standard_normal(n)).astype(np.float32) / 127.0
  sbuf = dev.allocate(n * 4)
  dev.allocator._copyin(sbuf, memoryview(bytearray(scales.tobytes())))
  return buf, sbuf


def build(dev, m: int, n: int, k: int, cores: int):
  # Geometry guard: only shapes the model itself already submits are allowed here.
  # `_int8_supported_depth` is the tree's own validator; m*k is not bounded by it but
  # every (m,k) pair below is copied from `progcost/trace.jsonl` kernel names.
  import tinygrad.runtime.ops_rockchip as opsrk
  if not opsrk._int8_supported_depth(k):
    raise SystemExit(f"refusing k={k}: outside the validated recipe")
  if m not in (1, 16, 64, 128):
    raise SystemExit(f"refusing m={m}: not a row_tile this tree emits")
  weight, w_scale = make_weight(dev, n, k)
  plan = NL._FusedInt8Plan(dev, m=m, n=n, k=k, depth_in=k, cores=cores, column_offset=0,
                           row_stride=k, row_offset=0, k_offset=0,
                           # weight is read by the NPU (device address); w_scale is read by the
                           # fused C function (CPU address). Mixing them up segfaults.
                           weight_dma=weight.dma, w_scale_addr=w_scale.addr)
  x = Tensor.ones(m, k, dtype="float", device="CPU").contiguous().realize()
  return plan, x


def timeit(plan, x, reps: int) -> float:
  plan(x).realize()                     # warm
  ts = []
  for _ in range(reps):
    t0 = time.perf_counter()
    plan(x).realize()
    ts.append((time.perf_counter() - t0) * 1e3)
  return statistics.median(ts)


def main() -> int:
  dev = Device["ROCKCHIP:0"]
  print(f"device domain={dev.domain}  reps={REPS}\n", flush=True)

  cases = [(64, 2560, 4096), (64, 9216, 2560), (64, 4096, 2560), (64, 8192, 2560)]
  print(f"{'geometry':22} {'MACs':>10} {'ms/call':>9} {'GMAC/s':>8}")
  base = {}
  for m, n, k in cases:
    plan, x = build(dev, m, n, k, 3)
    ms = timeit(plan, x, REPS)
    macs = m * n * k
    base[(m, n, k)] = ms
    print(f"m{m} n{n} k{k:<6} {macs/1e6:9.1f}M {ms:9.3f} {macs/ms/1e6:8.1f}")
    print(f"  -> as two k={k//2} submits: see below" if k % 2 == 0 and k // 2 >= 512 else "", end="")

  print("\n== K-split A/B (same MACs, half the depth per submit) ==")
  print(f"{'shape':22} {'1 submit':>10} {'2 submits':>11} {'delta':>9} {'verdict':>10}")
  for m, n, k in cases:
    if k // 2 < 512 or k % 1024:
      print(f"m{m} n{n} k{k:<6} {'--':>10} {'--':>11} {'--':>9} {'k/2 invalid':>10}")
      continue
    half_plan, xh = build(dev, m, n, k // 2, 3)
    ms_half = timeit(half_plan, xh, REPS)
    split_total = 2 * ms_half
    whole = base[(m, n, k)]
    delta = split_total - whole
    verdict = "SPLIT WINS" if delta < -0.05 else "no gain"
    print(f"m{m} n{n} k{k:<6} {whole:10.3f} {split_total:11.3f} {delta:+9.3f} {verdict:>10}")

  print("\nMeasured on the real fused path (quantize+sync+submit+dequant per call).")
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
