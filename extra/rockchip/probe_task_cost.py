#!/usr/bin/env python3
"""One int8 task at a chosen (m, n, k): device time vs the traffic+submit floor.

gemma4-e2b's prefill measures 268.0 ms of device against a 79.4 ms floor (8.6 GB/s). The cores split n
(`_matmul_parts` returns column ranges), so no part should re-read a weight. This measures single tasks
at m=128, 64 and 1 to see whether the m=128 shape itself is what leaves the ceiling.

  DEV=CPU HALF=1 JIT=1 CAPTURING=1 PARALLEL=0 .venv/bin/python extra/rockchip/probe_task_cost.py [reps]
"""
import statistics as st, sys, time, pathlib
import numpy as np
HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import thread_split  # noqa: E402
thread_split.install()
import npu_linear as NL  # noqa: E402
from tinygrad import Tensor  # noqa: E402

REPS = int(sys.argv[1]) if len(sys.argv) > 1 else 30
SHAPES = [(128, 4096, 1536, 3), (128, 8192, 1536, 3), (128, 12288, 1536, 3), (1, 12288, 1536, 3)]
BW, PER = 31.3e9, 20.5e-6
dev = NL._device("ROCKCHIP")
rng = np.random.default_rng(0)
print("   m      n     k  cores  weight MB  device us  floor us  GB/s  %ceiling  TFLOP/s")
for m, n, k, cores in SHAPES:
  w = Tensor((rng.standard_normal((n, k)) * 0.02).astype(np.float32))
  codes, scales = (t.realize() for t in NL.pack_weight_int8(w, "ROCKCHIP"))
  rows = NL._fused_plan(dev, m, n, k, k, cores, 0, k, 0, 0, codes, scales)
  x = Tensor((rng.standard_normal((m, k)) * 0.5).astype(np.float32)).realize()
  for _ in range(5):
    rows(x).realize()
  s0, w0 = dev.submit_count, dev.submit_seconds
  for _ in range(REPS):
    rows(x).realize()
  dn = max(dev.submit_count - s0, 1)
  us = (dev.submit_seconds - w0) / dn * 1e6
  mb = n * k / 1e6
  floor = mb * 1e6 / BW * 1e6 + PER * 1e6
  print(f"{m:4d} {n:6d} {k:5d}  {cores:4d}  {mb:9.2f}  {us:9.1f}  {floor:8.1f}  {mb * 1e6 / (us * 1e-6) / 1e9:5.1f}  "
        f"{mb * 1e6 / (us * 1e-6) / BW * 100:5.1f}%  {2.0 * m * n * k / (us * 1e-6) / 1e12:6.2f}", flush=True)
