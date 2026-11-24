#!/usr/bin/env python3
"""One whole DeepSeekOCR MoE layer through the batched NPU expert path, against the dense reference.

The kernel-level chain is proven (`check_batch_patch.py`: 5.306e-04, 4.995 ms). This is the program
around it: three `ExpertBatch` calls (gate, up, down), each doing counts -> gather -> 17-word patch ->
submit -> sync -> token-major scatter, with swiglu and the router mixture in between.

Model-level truth is the dense product: for every (token, slot) pair, gate/up/down of that expert, the
same arithmetic the CPU path does, in float64. The weights are the checkpoint's, not synthetic.

  DEV=CPU python docs/rknpu/results/dsocr-npu/check_layer_batch.py
"""
from __future__ import annotations

import pathlib, sys, time

import numpy as np

ROOT = pathlib.Path(__file__).resolve().parents[4]
sys.path.insert(0, str(ROOT / "extra/rockchip"))
sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
import decode_measure  # noqa: F401  # pins affinity
import thread_split; thread_split.install()

from tinygrad import Device, Tensor, dtypes  # noqa: E402
from tinygrad.llm.gguf import gguf_parse  # noqa: E402
from expert_batch_ref import ExpertBatch  # noqa: E402  # REFERENCE ONLY: its C submit is the open defect

CK = "/home/orangepi/vlm-bench/baseline-20261021/checkpoints/DeepSeekOCR-3B(A570M)/DeepSeek-OCR-Q8_0.gguf"
TOK, PER = 128, 6
NG, KG = 896, 1280      # gate/up
ND, KD = 1280, 896      # down


def dequant(data: np.ndarray, expert: int, n: int, k: int) -> np.ndarray:
  blocks = k // 32
  row_bytes = blocks * 34
  e = data[expert * n * row_bytes:(expert + 1) * n * row_bytes].reshape(n, blocks, 34)
  scales = e[:, :, 0:2].copy().view(np.float16).astype(np.float32)
  codes = e[:, :, 2:34].view(np.int8).astype(np.float32)
  return (codes * scales).reshape(n, k)


def pack_all(w: np.ndarray, n: int, k: int) -> np.ndarray:
  """(64,n,k) f16 -> (64, n/16, k/32, 16, 32) f16: a permutation, values untouched."""
  return w.reshape(64, n // 16, 16, k // 32, 32).transpose(0, 1, 3, 2, 4).copy()


def main() -> int:
  dev = Device["ROCKCHIP"]
  kv, entries = gguf_parse(CK)
  rng = np.random.default_rng(21)
  sel = np.stack([rng.choice(64, PER, replace=False) for _ in range(TOK)])
  probs = rng.random((TOK, PER)).astype(np.float32)
  probs /= probs.sum(axis=1, keepdims=True)
  x = (rng.standard_normal((TOK, KG)) * 0.6).astype(np.float32)

  # the model's own expert tensors, dequantised and packed in the body's layout
  print("dequantising + packing layer 1 experts", flush=True)
  wg = np.stack([dequant(entries["blk.1.ffn_gate_exps.weight"][0].numpy(), e, NG, KG) for e in range(64)])
  wu = np.stack([dequant(entries["blk.1.ffn_up_exps.weight"][0].numpy(), e, NG, KG) for e in range(64)])
  wd = np.stack([dequant(entries["blk.1.ffn_down_exps.weight"][0].numpy(), e, ND, KD) for e in range(64)])
  pg, pu, pd = pack_all(wg.astype(np.float16), NG, KG), pack_all(wu.astype(np.float16), NG, KG), \
      pack_all(wd.astype(np.float16), ND, KD)

  rows = TOK * PER
  t0 = time.perf_counter()
  plans = {"g": ExpertBatch(NG, KG, pg, dev, rows),
           "u": ExpertBatch(NG, KG, pu, dev, rows),
           "d": ExpertBatch(ND, KD, pd, dev, rows)}
  print(f"built 3 chains in {time.perf_counter()-t0:.1f}s, "
        f"{plans['g'].tasks} tasks each, cmd {plans['g'].cmd.size} B", flush=True)

  # token-major pair order: p = t*6 + j, so pair p reads token p // 6
  xp = np.ascontiguousarray(x[np.repeat(np.arange(TOK), PER)])   # (rows, KG)
  pairs = sel.reshape(-1).astype(np.float32)

  def run(plan, inp: np.ndarray):
    xt = Tensor(inp, dtype=dtypes.float).to("ROCKCHIP").realize()
    pt = Tensor(pairs, dtype=dtypes.float).to("ROCKCHIP").realize()
    out = Tensor(np.zeros((inp.shape[0], plan.n), np.float32)).to("ROCKCHIP").realize()
    plan.call(xt, pt, out, inp.shape[0])
    return out.numpy()

  t0 = time.perf_counter()
  g = run(plans["g"], xp)
  u = run(plans["u"], xp)
  act = (g / (1.0 + np.exp(-g)) * u).astype(np.float32)
  d = run(plans["d"], act)
  npu_s = time.perf_counter() - t0
  print(f"3 submits + gather in {npu_s*1e3:.1f} ms ({npu_s*1e3/3:.1f} ms per matrix)")

  mix = (d.reshape(TOK, PER, ND) * probs[:, :, None]).sum(axis=1)

  # dense float64 truth
  print("dense reference", flush=True)
  ref = np.zeros((TOK, ND), np.float64)
  gerr = uerr = derr = 0.0
  for t in range(TOK):
    for j in range(PER):
      e = int(sel[t, j])
      gv = x[t].astype(np.float64) @ wg[e].astype(np.float64).T
      uv = x[t].astype(np.float64) @ wu[e].astype(np.float64).T
      av = (gv / (1.0 + np.exp(-gv))) * uv
      dv = av @ wd[e].astype(np.float64).T
      gerr = max(gerr, np.abs(g[t * PER + j] - gv).max() / np.abs(gv).max())
      uerr = max(uerr, np.abs(u[t * PER + j] - uv).max() / np.abs(uv).max())
      derr = max(derr, np.abs(d[t * PER + j] - dv).max() / np.abs(dv).max())
      ref[t] += probs[t, j] * dv
  merr = float(np.abs(mix - ref).max() / np.abs(ref).max())
  print(f"gate {gerr:.3e}  up {uerr:.3e}  down {derr:.3e}  mixture {merr:.3e}")
  ok = max(gerr, uerr, derr, merr) < 5e-3
  print("PASS" if ok else "FAIL")
  return 0 if ok else 1


if __name__ == "__main__":
  sys.exit(main())
