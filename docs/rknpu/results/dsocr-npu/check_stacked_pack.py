#!/usr/bin/env python3
"""Does one packed op over the stacked 64 experts give the same bytes as 64 separate packs?

The runtime patch assumes expert `e`'s tile sits at `base + e*(n*padded)` in one contiguous buffer.
Packing each expert separately produced that layout in the gates; packing all 64 in a single
`pack_weight_int8` call would turn 2112 pack calls into 33 and make the load time viable. This checks the
premise: the stacked tile must be byte-identical to the concatenation of the individual tiles, and the
row scales identical too.

  python docs/rknpu/results/dsocr-npu/check_stacked_pack.py
"""
from __future__ import annotations

import pathlib, sys, time

import numpy as np

ROOT = pathlib.Path(__file__).resolve().parents[4]
sys.path.insert(0, str(ROOT / "extra/rockchip"))
import decode_measure  # noqa: F401
import thread_split; thread_split.install()
from tinygrad.llm.kernels import replay_c as RC
RC.install()

from tinygrad import Tensor  # noqa: E402
from tinygrad.llm.gguf import gguf_parse  # noqa: E402
from kernels.npu import npu_linear as NL  # noqa: E402
from tinygrad.runtime.ops_rockchip import _int8_padded_depth  # noqa: E402

CK = "/home/orangepi/vlm-bench/baseline-20261021/checkpoints/DeepSeekOCR-3B(A570M)/DeepSeek-OCR-Q8_0.gguf"
N, K = 896, 1280


def dequant_all(data: np.ndarray, n: int, k: int) -> np.ndarray:
  """(64, n, k) float32 from the raw Q8_0 bytes, done as one reshape (no per-expert loop)."""
  blocks, row_bytes = k // 32, (k // 32) * 34
  e = data[:64 * n * row_bytes].reshape(64, n, blocks, 34)
  scales = e[:, :, :, 0:2].copy().view(np.float16).astype(np.float32)     # (64, n, blocks)
  codes = e[:, :, :, 2:34].view(np.int8).astype(np.float32)              # (64, n, blocks, 32)
  return (codes * scales).reshape(64, n, k)   # scales is already (64, n, blocks, 1)


def main() -> int:
  kv, entries = gguf_parse(CK)
  padded = _int8_padded_depth(K)
  expert_bytes = N * padded
  raw = entries["blk.1.ffn_gate_exps.weight"][0].numpy()

  t0 = time.perf_counter()
  floats = dequant_all(raw, N, K)
  t_deq = time.perf_counter() - t0
  stacked = np.ascontiguousarray(floats.reshape(64 * N, K))
  pad = np.zeros((64 * N, padded - K), dtype=np.float32)
  stacked_padded = np.concatenate([stacked, pad], axis=1)

  t0 = time.perf_counter()
  codes_all, scales_all = NL.pack_weight_int8(Tensor(stacked_padded), "ROCKCHIP")
  codes_all, scales_all = codes_all.realize(), scales_all.realize()
  t_pack = time.perf_counter() - t0
  cb, sb = codes_all.numpy().view(np.uint8).reshape(-1), scales_all.numpy()
  print(f"stacked pack: codes {cb.size>>20} MB (expected {64*expert_bytes>>20}), scales {sb.size} "
        f"(expected {64*N}); dequantise {t_deq:.1f}s, pack {t_pack:.1f}s")

  bad_bytes = bad_scales = 0
  for e in (0, 7, 20, 63):
    one = np.ascontiguousarray(floats[e])
    one = np.concatenate([one, np.zeros((N, padded - K), dtype=np.float32)], axis=1)
    c1, s1 = NL.pack_weight_int8(Tensor(one), "ROCKCHIP")
    c1, s1 = c1.numpy().view(np.uint8).reshape(-1), s1.numpy()
    same_c = np.array_equal(cb[e * expert_bytes:(e + 1) * expert_bytes], c1)
    same_s = np.array_equal(sb[e * N:(e + 1) * N], s1)
    bad_bytes += not same_c; bad_scales += not same_s
    print(f"  expert {e:2d}: codes identical {same_c}   scales identical {same_s}")
  ok = cb.size == 64 * expert_bytes and bad_bytes == 0 and bad_scales == 0
  print("PASS" if ok else "FAIL")
  return 0 if ok else 1


if __name__ == "__main__":
  sys.exit(main())
