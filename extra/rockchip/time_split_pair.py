#!/usr/bin/env python3
"""Standalone ABBA of the 2560x4096 row: full-depth submit vs two 2048-deep submits.

This measures, on one weight set and one activation:
  full  - packed_matmul_int8_fused, k=4096, one submit
  half  - packed_matmul_int8_fused on half A, k=2048, one submit
  pair  - _fused_split_pair, both 2048 halves in one C call (two submits)

It is an ISOLATED measurement, not an in-model one (AGENTS.md). Its only job is to put the
176.7 us / 353.4 us figures behind a logged artefact, and to re-check full vs pair bitwise on
identical inputs. Order is ABBA per round; report medians and per-arm spread.

Log: docs/rknpu/results/k-split/split-pair-time.log
"""
import pathlib
import statistics as st
import sys
import time

import numpy as np

HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))

from tinygrad import Tensor  # noqa: E402
from tinygrad.engine.jit import TinyJit  # noqa: E402

from kernels.npu import npu_linear as NL  # noqa: E402

N, K = 2560, 4096
rng = np.random.default_rng(0)

clock = {p: pathlib.Path(p).read_text().strip() for p in (
    "/sys/class/devfreq/fdab0000.npu/cur_freq",
    "/sys/class/devfreq/dmc/cur_freq",
    "/sys/devices/system/cpu/cpufreq/policy6/scaling_cur_freq")}
print("clocks", clock, flush=True)

w = Tensor(((rng.standard_normal((N, K)) * 0.02).astype(np.float16))).contiguous().realize()
codes, scales = (t.realize() for t in NL.pack_weight_int8(w, "ROCKCHIP"))
(c0a, cA, sA), (c0b, cB, sB) = NL.pack_weight_int8_ktiles(w, "ROCKCHIP", 2048)
cA, cB, shared = cA.realize(), cB.realize(), sA.realize()
x = Tensor(((rng.standard_normal((1, K)) * 0.5).astype(np.float32))).contiguous().realize()

arms = {
    "full": TinyJit(lambda: NL.packed_matmul_int8_fused(x, codes, scales, N, "ROCKCHIP", 1)),
    "half": TinyJit(lambda: NL.packed_matmul_int8_fused(x, cA, shared, N, "ROCKCHIP", 1, k_offset=0)),
    "pair": TinyJit(lambda: NL._fused_split_pair(x, cA, cB, shared, N, "ROCKCHIP", 1)),
}
out = {name: j().realize().numpy() for name, j in arms.items()}
print(f"full==pair {np.array_equal(out['full'].view(np.uint8), out['pair'].view(np.uint8))} "
      f"max|diff| {np.abs(out['full'] - out['pair']).max():g}", flush=True)
print(f"full==half {np.array_equal(out['full'].view(np.uint8), out['half'].view(np.uint8))}", flush=True)

for _ in range(2):
    for j in arms.values():
        j().realize()

times = {name: [] for name in arms}
for _ in range(5):
    for name, j in arms.items():
        t0 = time.perf_counter(); j().realize(); times[name].append((time.perf_counter() - t0) * 1e6)
    for name, j in reversed(list(arms.items())):
        t0 = time.perf_counter(); j().realize(); times[name].append((time.perf_counter() - t0) * 1e6)

for name, ts in times.items():
    print(f"{name:5s} median {st.median(ts):8.1f} us  min {min(ts):8.1f}  max {max(ts):8.1f}  "
          f"n {len(ts)}", flush=True)
print(f"pair/2 {st.median(times['pair']) / 2:8.1f} us  full/pair "
      f"{st.median(times['full']) / st.median(times['pair']):.4f}x", flush=True)
