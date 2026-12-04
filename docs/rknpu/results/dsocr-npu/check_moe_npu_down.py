#!/usr/bin/env python3
"""Gate for the down-projection variant: six experts, six *different* activation rows.

The gate/up projection shares one activation across the six experts (rows=1); the down projection's
input is each expert's own gated activation, so the payload carries six rows and every source's `lhs`
points at its own row. Shape: 1280x896 (padded 1024), real Q8_0 weights, random six-row activation and a
random permutation, compared against float64 `xr @ W_e.T` for the experts the rule selects.

  python docs/rknpu/results/dsocr-npu/check_moe_npu_down.py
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

from tinygrad import Tensor, dtypes  # noqa: E402
from tinygrad.llm.gguf import gguf_parse  # noqa: E402
from tinygrad.runtime.autogen import rockchip as rk  # noqa: E402
from tinygrad.runtime.ops_rockchip import Device, _int8_padded_depth  # noqa: E402
from kernels.npu import moe_npu  # noqa: E402
from kernels.npu import npu_linear as NL  # noqa: E402

CK = "/home/orangepi/vlm-bench/baseline-20261021/checkpoints/DeepSeekOCR-3B(A570M)/DeepSeek-OCR-Q8_0.gguf"
N, K = 1280, 896      # down projection: in 896 (padded 1024), out 1280


def dequant_all(data: np.ndarray, n: int, k: int) -> np.ndarray:
  blocks, row_bytes = k // 32, (k // 32) * 34
  e = data[:64 * n * row_bytes].reshape(64, n, blocks, 34)
  scales = e[:, :, :, 0:2].copy().view(np.float16).astype(np.float32)
  codes = e[:, :, :, 2:34].view(np.int8).astype(np.float32)
  return (codes * scales).reshape(64, n, k)


def main() -> int:
  dev = Device["ROCKCHIP"]
  kv, entries = gguf_parse(CK)
  padded = _int8_padded_depth(K)
  expert_bytes = N * padded
  raw = entries["blk.1.ffn_down_exps.weight"][0].numpy()

  t0 = time.perf_counter()
  floats = dequant_all(raw, N, K)
  stacked = np.concatenate([floats.reshape(64 * N, K),
                            np.zeros((64 * N, padded - K), dtype=np.float32)], axis=1)
  codes_t, scales_t = NL.pack_weight_int8(Tensor(stacked), "ROCKCHIP")
  codes_t, scales_t = codes_t.realize(), scales_t.realize()
  print(f"packed 64 down experts (stacked): {time.perf_counter()-t0:.1f}s, "
        f"codes {codes_t.numpy().nbytes>>20} MB, stride {expert_bytes} B", flush=True)
  dev.sync(codes_t.uop.buffer._buf, rk.RKNPU_MEM_SYNC_TO_DEVICE)

  plan = moe_npu.ExpertPlan(N, K, codes_t, scales_t, dev, rows=6)
  plan.compile()
  print(f"plan: {plan.tasks} tasks, payload {plan.payload.size} B", flush=True)

  rng = np.random.default_rng(13)
  perm = rng.permutation(64).astype(np.int32)
  x = (rng.standard_normal((6, K)) * 0.6).astype(np.float32)
  rule = [int(np.where(perm == 58 + k)[0][0]) for k in range(6)]
  print(f"rule experts: {rule}")

  # The plan reads the 64-entry rank array (a permutation of 0..63), not six ids: the C scan looks for
  # the values 58..63 and their positions are the experts. Six entries made that scan read out of
  # bounds and leave every slot at expert 0, which is how this gate "failed" from 5fd19c193.
  assert sorted(perm.tolist()) == list(range(64)) and all(int(np.where(perm == 58 + i)[0][0]) == rule[i] for i in range(6))
  perm_t = Tensor(perm.astype(np.float32)).to("ROCKCHIP").realize()
  x_t = Tensor(x.reshape(-1)).to("ROCKCHIP").realize()
  out_t = Tensor(np.zeros(6 * N, dtype=np.float32)).to("ROCKCHIP").realize()
  dev.sync(perm_t.uop.buffer._buf, rk.RKNPU_MEM_SYNC_TO_DEVICE)
  dev.sync(x_t.uop.buffer._buf, rk.RKNPU_MEM_SYNC_TO_DEVICE)

  plan.call(x_t, perm_t, out_t)
  got = out_t.numpy()

  worst = 0.0
  for i, e in enumerate(rule):
    ref = x[i].astype(np.float64) @ floats[e].astype(np.float64).T
    err = np.abs(got[i * N:(i + 1) * N].astype(np.float64) - ref).max() / max(np.abs(ref).max(), 1e-9)
    worst = max(worst, err)
    print(f"  slot {i} expert {e:2d}: relative error {err:.3e}")
  ts = []
  for _ in range(20):
    t0 = time.perf_counter(); plan.call(x_t, perm_t, out_t); ts.append((time.perf_counter() - t0) * 1e3)
  print(f"worst {worst:.3e}   per call median {np.median(ts):.3f} ms")
  ok = worst < 5e-2
  print("PASS" if ok else "FAIL")
  return 0 if ok else 1


if __name__ == "__main__":
  sys.exit(main())
