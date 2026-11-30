#!/usr/bin/env python3
"""Time the reference tree's own INT8 Linear at gemma4's prefill shape.

Run against the archive, read-only:

  PYTHONPATH=/home/orangepi/tinygrad PYTHONDONTWRITEBYTECODE=1 .venv/bin/python \
    extra/rockchip/probe_ref_int8.py

Our own body at (128, 4096, 1536) is **759 us of device time** (probe_task_cost.py, driver counter,
2.12 TFLOP/s). This measures the reference's `RockchipInt8Linear` *wall* at the same shape, which
bounds their device time from above: a wall below 759 us would prove a faster body, and the 22% gap
gemma4 still needs would have a home. (Their device does not expose `submit_seconds`; only
`submit_count`.)
"""
from __future__ import annotations

import pathlib, statistics as st, sys, time

import numpy as np
from tinygrad import Tensor, dtypes, nn

from tinygrad.llm.kernels.rockchip_int8 import RockchipInt8Linear

M, N, K = 128, 4096, 1536
OUR_DEVICE_US = 759.0


def main() -> int:
  rng = np.random.default_rng(0)
  src = nn.Linear(K, N, bias=False)
  src.weight = Tensor(rng.standard_normal((N, K)).astype(np.float16)).contiguous().realize()
  lin = RockchipInt8Linear(src, "on", "on", N)
  lin.prepare()
  lin.phase = "prefill"
  x = Tensor(rng.standard_normal((M, K)).astype(np.float16)).contiguous().realize()
  out = lin(x).realize()                      # first call: build + execute
  ts = []
  for _ in range(20):
    t0 = time.perf_counter()
    lin(x).realize()
    ts.append((time.perf_counter() - t0) * 1e6)
  med = st.median(ts[5:])
  tf = 2 * M * N * K / (med * 1e-6) / 1e12
  print(f"reference RockchipInt8Linear {M}x{N}x{K}: wall {med:.1f} us  (>= its device time)  "
        f"{tf:.2f} TFLOP/s as a lower bound")
  print(f"ours: device {OUR_DEVICE_US:.0f} us, 2.12 TFLOP/s")
  print(f"verdict: {'FASTER body (gap has a home)' if med < OUR_DEVICE_US else 'not faster than our device time'}")
  return 0


if __name__ == "__main__":
  sys.exit(main())
