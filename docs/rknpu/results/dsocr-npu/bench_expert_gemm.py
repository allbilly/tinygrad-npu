#!/usr/bin/env python3
"""Feasibility of DeepSeekOCR's expert GEMMs on the NPU: what does one expert-shaped call cost?

The CPU expert path is 21.7 ms/token (r_896 15.18 ms over 22 calls + r_320 6.46 over 11), and its
measured ceiling is 31.4 tok/s at the cold-set rate, 36.2 at the pure stream ceiling - both below the
reference's 37.24. So the NPU is the only route, and the question that decides whether to build it is
the per-call cost at the expert shapes, not the aggregate.

Per token there would be 22 gate/up calls (n=896, k=1280, one or two per expert per layer) and 11 down
calls (n=1280, k=896), i.e. 33. If one call costs more than ~0.65 ms the route cannot beat the CPU.

  python docs/rknpu/results/dsocr-npu/bench_expert_gemm.py
"""
from __future__ import annotations

import pathlib, statistics as st, sys, time

import numpy as np

ROOT = pathlib.Path(__file__).resolve().parents[4]
sys.path.insert(0, str(ROOT / "extra/rockchip"))
import decode_measure  # noqa: F401  # pins affinity
import thread_split; thread_split.install()
from tinygrad.llm.kernels import replay_c as RC
RC.install()

from tinygrad import Tensor, TinyJit  # noqa: E402
from kernels.npu import npu_linear as NL  # noqa: E402
from tinygrad.runtime.ops_rockchip import _int8_padded_depth  # noqa: E402

CPU_GATE_UP_MS, CPU_DOWN_MS = 15.18, 6.46      # measured, after the 4-way split
CPU_EXPERT_TOTAL_MS = CPU_GATE_UP_MS + CPU_DOWN_MS


def bench(n: int, k: int, iters: int = 30) -> float:
  rng = np.random.default_rng(7)
  # The INT8 recipe only accepts 512-multiple depths (or its natural depths): 1280 pads to 1536 and
  # 896 to 1024, exactly as NPULinear.prepare does. The padded weight columns are zeros and the plan
  # zeroes the matching activation columns (`depth_in < k`), so the result is unchanged; the cost is
  # the extra MACs, which is what this bench is measuring.
  padded = _int8_padded_depth(k)
  w = Tensor((rng.standard_normal((n, k)) * 0.02).astype(np.float32)).pad((0, padded - k))
  codes, scales = NL.pack_weight_int8(w, "ROCKCHIP")
  codes, scales = codes.realize(), scales.realize()
  x = Tensor((rng.standard_normal((1, k)) * 0.6).astype(np.float32))
  from tinygrad.runtime.ops_rockchip import Device
  stats = Device["ROCKCHIP"].hw.fused_stats
  # The in-model path runs inside a captured function; an eager call pays graph construction (~2.8 ms
  # here) that the model never pays. Jit the call so the number is the one that would reach the wall.
  step = TinyJit(lambda xx: NL.packed_matmul_int8_fused(xx, codes, scales, n, "ROCKCHIP", 1))
  step(x).realize(); step(x).realize()     # capture
  for i in range(len(stats)): stats[i] = 0
  ts = []
  for _ in range(iters):
    t0 = time.perf_counter()
    step(x).realize()
    ts.append((time.perf_counter() - t0) * 1e3)
  med = st.median(ts)
  print(f"m=1 n={n} k={k}: {med:.3f} ms/call (median of {iters}, spread {min(ts):.3f}-{max(ts):.3f})")
  from tinygrad.runtime.ops_rockchip import Device
  f = Device["ROCKCHIP"].hw.fused_stats
  print(f"  counters: submit {f[0]/1e6:.2f} ms, submits {f[1]}, tasks {f[2]}, "
        f"sync_ns {f[5]/1e6:.2f} ms, dq_pool {f[13]}")
  return med


def main() -> int:
  up = bench(896, 1280)
  down = bench(1280, 896)
  proj = 22 * up + 11 * down
  print(f"\nprojected expert total: 22 x {up:.3f} + 11 x {down:.3f} = {proj:.2f} ms/token")
  print(f"CPU expert total now:   {CPU_EXPERT_TOTAL_MS:.2f} ms/token")
  print(f"verdict: {'NPU wins' if proj < CPU_EXPERT_TOTAL_MS else 'NPU loses'} "
        f"({proj / CPU_EXPERT_TOTAL_MS:.2f}x of the CPU time)")
  return 0


if __name__ == "__main__":
  sys.exit(main())
