#!/usr/bin/env python3
"""Per-geometry device rate for the *decode* shapes of a model, in one process.

The decode step is 70% device time and that time had never been split by shape. Each
`_FusedInt8Plan` here is the same call the model makes (m=1, one submit), so the rate is
weight bytes over the device's own submit time - no wall clock, no executor.

  DEV=CPU .venv/bin/python extra/rockchip/probe_decode_shapes.py qwen2-05b
  DEV=CPU .venv/bin/python extra/rockchip/probe_decode_shapes.py tinyllama
"""
from __future__ import annotations

import statistics as st
import sys

import numpy as np

sys.path.insert(0, "/home/orangepi/pr/tinygrad/extra/rockchip")
sys.path.insert(0, "/home/orangepi/pr/tinygrad")

from tinygrad import Tensor  # noqa: E402
from kernels.npu import npu_linear as NL  # noqa: E402

# (label, n, k, count_of_this_submit_in_a_decode_step)
SHAPES = {
  # qwen2-05b: 24 layers, hidden 896, 14 q / 2 kv heads of 64 -> qkv 1152, gate+up 9728,
  # down 4864 split at the 4096 K wall into 4096 + 768, head 151936 split by width 24576.
  "qwen2-05b": [("qkv", 1152, 896, 24), ("o", 896, 896, 24), ("gate/up", 9728, 896, 24),
                ("down a", 896, 4096, 24), ("down b", 896, 768, 24),
                ("head", 24576, 896, 6), ("head tail", 4672, 896, 1)],
  # tinyllama: 22 layers, hidden 2048, 32 q / 4 kv of 64 -> qkv 2560, gate+up 11264,
  # down 5632 split into 4096 + 1536, head 32000 split into 24576 + 7424.
  "tinyllama": [("qkv", 2560, 2048, 22), ("o", 2048, 2048, 22), ("gate/up", 11264, 2048, 22),
                ("down a", 2048, 4096, 22), ("down b", 2048, 1536, 22),
                ("head", 24576, 2048, 1), ("head tail", 7424, 2048, 1)],
}


def rate(dev, N: int, K: int, cores: int) -> float:
  rng = np.random.default_rng(1)
  W = Tensor((rng.standard_normal((N, K)) * 0.05).astype(np.float32))
  codes, scales = (t.realize() for t in NL.pack_weight_int8(W, "ROCKCHIP"))
  x = Tensor((rng.standard_normal((1, K)) * 0.3).astype(np.float32)).contiguous().realize()
  plan = NL._FusedInt8Plan(dev, m=1, n=N, k=K, depth_in=K, cores=cores, column_offset=0,
                           row_stride=K, row_offset=0, k_offset=0,
                           weight_dma=codes.uop.buffer._buf.dma, w_scale_addr=int(scales.uop.buffer._buf))
  for _ in range(3): plan(x).realize()
  ts = []
  for _ in range(20):
    s0, c0 = int(dev.hw.fused_stats[0]), int(dev.hw.fused_stats[1])
    plan(x).realize()
    n = int(dev.hw.fused_stats[1]) - c0
    ts.append((int(dev.hw.fused_stats[0]) - s0) / n / 1e3)
  return st.median(ts)


def main() -> int:
  which = sys.argv[1] if len(sys.argv) > 1 else "qwen2-05b"
  dev = NL._device("ROCKCHIP")
  ddr = int(open("/sys/class/devfreq/dmc/cur_freq").read())
  print(f"{which}: m=1, cores=3, DDR {ddr/1e9:.2f} GHz, peak {ddr*16/1e9:.1f} GB/s")
  print(f"{'shape':11}{'n':>7}{'k':>6}{'x/step':>7}{'us':>9}{'GB/s':>8}{'%peak':>7}{'ms/step':>9}")
  tot_us = 0.0
  for label, n, k, cnt in SHAPES[which]:
    us = rate(dev, n, k, 3)
    gbs = n * k / 1e3 / us
    tot_us += us * cnt
    print(f"{label:11}{n:7d}{k:6d}{cnt:7d}{us:9.1f}{gbs:8.1f}{100*gbs/(ddr*16/1e9):7.0f}"
          f"{us*cnt/1e3:9.2f}", flush=True)
  print(f"{'TOTAL':11}{'':13}{'':7}{tot_us/1e3:24.2f} ms   (device only, one step)")
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
