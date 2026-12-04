#!/usr/bin/env python3
"""End-to-end gate for the fused 6-expert NPU program (moe_npu.ExpertPlan).

One call does: index rule -> quantise -> patch 18 command-buffer bodies -> one submit -> six-plane
dequantise. Synthetic permutation and activation, compared against float64 `x @ W_e.T` for the experts
the rule selects, so the C program's own arithmetic is the only thing under test.

  python docs/rknpu/results/dsocr-npu/check_moe_npu.py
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
from tinygrad.runtime.ops_rockchip import Device  # noqa: E402
from kernels.npu import moe_npu  # noqa: E402
from kernels.npu import npu_linear as NL  # noqa: E402
from tinygrad.runtime.ops_rockchip import _int8_padded_depth  # noqa: E402

CK = "/home/orangepi/vlm-bench/baseline-20261021/checkpoints/DeepSeekOCR-3B(A570M)/DeepSeek-OCR-Q8_0.gguf"
N, K = 896, 1280


def dequant_expert(data: np.ndarray, expert: int, n: int, k: int) -> np.ndarray:
  blocks, row_bytes = k // 32, (k // 32) * 34
  e = data[expert * n * row_bytes:(expert + 1) * n * row_bytes].reshape(n, blocks, 34)
  scales = e[:, :, 0:2].copy().view(np.float16).astype(np.float32)
  codes = e[:, :, 2:34].view(np.int8).astype(np.float32)
  return (codes * scales).reshape(n, k)


def main() -> int:
  dev = Device["ROCKCHIP"]
  kv, entries = gguf_parse(CK)
  raw = entries["blk.1.ffn_gate_exps.weight"][0].numpy()
  padded = _int8_padded_depth(K)
  expert_bytes = N * padded

  buf = np.zeros((64 * expert_bytes,), dtype=np.uint8)
  wsc = np.zeros((64 * N,), dtype=np.float32)
  floats = {}
  for e in range(64):
    f = dequant_expert(raw, e, N, K)
    codes, scales = NL.pack_weight_int8(Tensor(f).pad((0, padded - K)), "ROCKCHIP")
    buf[e * expert_bytes:(e + 1) * expert_bytes] = codes.numpy().view(np.uint8).reshape(-1)
    wsc[e * N:(e + 1) * N] = scales.numpy()
    floats[e] = f.astype(np.float64)
  codes_t = Tensor(buf, dtype=dtypes.uint8).to("ROCKCHIP").realize()
  scales_t = Tensor(wsc, dtype=dtypes.float32).to("ROCKCHIP").realize()
  dev.sync(codes_t.uop.buffer._buf, __import__("tinygrad.runtime.autogen.rockchip", fromlist=["rk"]).RKNPU_MEM_SYNC_TO_DEVICE)
  print("packed 64 experts; building plan", flush=True)

  plan = moe_npu.ExpertPlan(N, K, codes_t, scales_t, dev)
  plan.compile()
  print(f"plan: {plan.tasks} tasks, cmd {plan.cmd.size} B, payload {plan.payload.size} B", flush=True)

  rng = np.random.default_rng(9)
  perm = rng.permutation(64).astype(np.int32)
  x = (rng.standard_normal(K) * 0.6).astype(np.float32)
  rule = [int(np.where(perm == 58 + k)[0][0]) for k in range(6)]
  print(f"rule experts: {rule}")

  # The plan reads the 64-entry rank array the model passes (`perm_f`, a permutation of 0..63), not the
  # six selected ids: the C scan looks for the values 58..63 and their positions are the experts. A
  # 6-entry array here makes that scan read out of bounds, leave every slot at expert 0, and fail at
  # ~1.4 with the chain itself correct.
  assert sorted(perm.tolist()) == list(range(64)) and all(int(np.where(perm == 58 + i)[0][0]) == rule[i] for i in range(6))
  perm_t = Tensor(perm.astype(np.float32)).to("ROCKCHIP").realize()
  x_t = Tensor(x).to("ROCKCHIP").realize()
  # ROCKCHIP has no renderer, so a device-side zeros() cannot run: copy a host array in instead
  out_t = Tensor(np.zeros(6 * N, dtype=np.float32)).to("ROCKCHIP").realize()
  dev.sync(perm_t.uop.buffer._buf, __import__("tinygrad.runtime.autogen.rockchip", fromlist=["rk"]).RKNPU_MEM_SYNC_TO_DEVICE)
  dev.sync(x_t.uop.buffer._buf, __import__("tinygrad.runtime.autogen.rockchip", fromlist=["rk"]).RKNPU_MEM_SYNC_TO_DEVICE)

  plan.call(x_t, perm_t, out_t)
  got = out_t.numpy()

  worst = 0.0
  for i, e in enumerate(rule):
    ref = x.astype(np.float64) @ floats[e].T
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
