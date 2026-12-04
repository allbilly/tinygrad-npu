#!/usr/bin/env python3
"""Bitwise gate for the merged column-tile INT8 Linear (Phi3's fused gate/up).

Two paths, one activation, one packed weight tile:

  A: two `packed_matmul_int8_fused` calls (12288 then 4096) + `Tensor.cat`   <- shipped behaviour
  B: one `packed_matmul_int8_fused_cols` call with the two tiles writing disjoint ranges

The quantisation is per row over the full K and feeds both tiles from one payload, and a tile's
output columns depend only on its own weight rows and K reduction order, so the two must be
**bitwise equal**. That is the gate: no model run and no timing claim until this passes.

  python docs/rknpu/results/phi3-cols/check_cols.py
"""
from __future__ import annotations

import pathlib, sys, time

ROOT = pathlib.Path(__file__).resolve().parents[4]
sys.path.insert(0, str(ROOT / "extra/rockchip"))
import decode_measure  # noqa: F401  # pins affinity to the A76 cluster
import thread_split; thread_split.install()
from tinygrad.llm.kernels import replay_c as RC
RC.install()

import numpy as np
from tinygrad import Tensor
from kernels.npu import npu_linear as NL

M, K, N0, N1 = 128, 3072, 12288, 4096   # Phi3's fused gate/up prefill geometry


def main() -> int:
  rng = np.random.default_rng(5)
  w = Tensor(rng.standard_normal((N0 + N1, K), dtype=np.float32) * 0.02)
  codes, scales = NL.pack_weight_int8(w, "ROCKCHIP")
  codes, scales = codes.realize(), scales.realize()
  x = Tensor(rng.standard_normal((M, K), dtype=np.float32))
  print(f"packed {codes.shape} int8 + {scales.shape} scales; activation {x.shape}", flush=True)

  t0 = time.perf_counter()
  a0 = NL.packed_matmul_int8_fused(x, codes, scales, N0, "ROCKCHIP", M, column_offset=0)
  a1 = NL.packed_matmul_int8_fused(x, codes, scales, N1, "ROCKCHIP", M, column_offset=N0)
  ref = a0.cat(a1, dim=1).realize()
  t_a = time.perf_counter() - t0

  t0 = time.perf_counter()
  got = NL.packed_matmul_int8_fused_cols(x, codes, scales, ((0, 0, N0), (N0, N0, N1)), "ROCKCHIP", M).realize()
  t_b = time.perf_counter() - t0

  r = ref.numpy(); g = got.numpy()
  same = np.array_equal(r.view(np.uint32), g.view(np.uint32))
  bad = int((r.view(np.uint32) != g.view(np.uint32)).sum())
  print(f"shapes: ref {r.shape} merged {g.shape}")
  print(f"bitwise equal: {same}   mismatching elements: {bad}")
  if not same:
    idx = np.argwhere(r.view(np.uint32) != g.view(np.uint32))[:6]
    for i, j in idx:
      print(f"  [{i},{j}] ref {r[i, j]!r} merged {g[i, j]!r}")
  print(f"wall: two calls + cat {t_a * 1e3:.2f} ms   merged {t_b * 1e3:.2f} ms")
  return 0 if same else 1


if __name__ == "__main__":
  sys.exit(main())
