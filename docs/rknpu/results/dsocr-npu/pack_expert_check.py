#!/usr/bin/env python3
"""Q8_0 expert rows -> INT8 NPU tile, measured on real checkpoint data.

First component of the DeepSeekOCR NPU expert path. The GGUF stores each expert as Q8_0: per output
row, 40 blocks of a 2-byte fp16 scale followed by 32 signed codes. The NPU tile needs
`(n/16, k/32, 16, 32)` codes with a per-output-row fp32 scale, so the conversion is:

  Q8_0 bytes --(block scales)--> float32 rows --pack_weight_int8--> (codes, row scales)

and the padded depth is the recipe's (1280 -> 1536), exactly as `NPULinear.prepare` does. The gate is the
arithmetic: the NPU GEMM of a real activation against that tile must equal `x @ W.T` in float64 up to the
row-scale quantisation.

  python docs/rknpu/results/dsocr-npu/pack_expert_check.py
"""
from __future__ import annotations

import pathlib, sys, time

import numpy as np

ROOT = pathlib.Path(__file__).resolve().parents[4]
sys.path.insert(0, str(ROOT / "extra/rockchip"))
import decode_measure  # noqa: F401  # pins affinity
import thread_split; thread_split.install()
from tinygrad.llm.kernels import replay_c as RC
RC.install()

from tinygrad import Tensor, TinyJit  # noqa: E402
from tinygrad.llm.gguf import gguf_parse  # noqa: E402
from kernels.npu import npu_linear as NL  # noqa: E402
from tinygrad.runtime.ops_rockchip import _int8_padded_depth  # noqa: E402

CK = "/home/orangepi/vlm-bench/baseline-20261021/checkpoints/DeepSeekOCR-3B(A570M)/DeepSeek-OCR-Q8_0.gguf"
EXPERT, N, K = 7, 896, 1280      # expert 7 is one of the six the captured kernel selected


def dequant_expert(data: np.ndarray, expert: int, n: int, k: int) -> np.ndarray:
  """One expert's Q8_0 rows -> float32 (n, k)."""
  blocks = k // 32
  row_bytes = blocks * 34
  e = data[expert * n * row_bytes:(expert + 1) * n * row_bytes].reshape(n, blocks, 34)
  scales = e[:, :, 0:2].copy().view(np.float16).astype(np.float32)          # (n, blocks, 1)
  codes = e[:, :, 2:34].view(np.int8).astype(np.float32)                    # (n, blocks, 32)
  return (codes * scales).reshape(n, k)


def main() -> int:
  kv, entries = gguf_parse(CK)
  name = "blk.1.ffn_gate_exps.weight"
  raw = entries[name][0].numpy()
  w = Tensor(dequant_expert(raw, EXPERT, N, K))
  padded = _int8_padded_depth(K)
  wpad = w.pad((0, padded - K))
  codes, scales = NL.pack_weight_int8(wpad, "ROCKCHIP")
  codes, scales = codes.realize(), scales.realize()
  print(f"{name} expert {EXPERT}: {N}x{K} Q8_0 -> tile {codes.shape}, row scales {scales.shape}, "
        f"padded k {K}->{padded}")

  rng = np.random.default_rng(11)
  x = Tensor((rng.standard_normal((1, K)) * 0.6).astype(np.float32))
  step = TinyJit(lambda xx: NL.packed_matmul_int8_fused(xx, codes, scales, N, "ROCKCHIP", 1))
  got = step(x).realize()
  step(x).realize()
  ts = []
  for _ in range(20):
    t0 = time.perf_counter(); step(x).realize(); ts.append((time.perf_counter() - t0) * 1e3)

  # float64 reference on the same weights (the tile's own quantisation is the only allowed difference)
  w64 = w.numpy().astype(np.float64)
  ref = (x.numpy().astype(np.float64) @ w64.T)
  g = got.numpy().reshape(ref.shape) if got.numpy().shape != ref.shape else got.numpy()
  denom = np.abs(ref).max()
  err = np.abs(g - ref).max() / denom
  print(f"NPU tile GEMM vs float64 x@W.T: max relative error {err:.3e} (max|ref| {denom:.4g})")
  print(f"captured call: median {np.median(ts):.3f} ms  spread {min(ts):.3f}-{max(ts):.3f}")
  ok = err < 5e-2 and np.isfinite(g).all()
  print("PASS" if ok else "FAIL")
  return 0 if ok else 1


if __name__ == "__main__":
  sys.exit(main())
