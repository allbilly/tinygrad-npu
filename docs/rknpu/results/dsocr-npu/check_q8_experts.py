#!/usr/bin/env python3
"""Gate the packed Q8_0 expert body against the gather-matmul path it replaces.

One block, real DeepSeekOCR expert weights, both projections:
  gate/up  n=896,  k=1280, rows=1 (six experts share one activation row)
  down     n=1280, k=896,  rows=6 (one activation row per expert slot)
at decode (T=1) and prefill (T=8) token counts, compared against
`x @ weight[sel].T` on the same f16 weights.

int8 quantisation of both operands is a numerics change, so the threshold is the Q8 body's own measured
error class (8.1e-3 / 9.3e-3 in docs/rknpu/results/moe-gemv/check_body.py), not bitwise.

  python docs/rknpu/results/dsocr-npu/check_q8_experts.py
"""
from __future__ import annotations

import pathlib, sys, time

import numpy as np

ROOT = pathlib.Path(__file__).resolve().parents[4]
sys.path.insert(0, str(ROOT / "extra/rockchip"))
import decode_measure  # noqa: F401  # pins affinity
import thread_split; thread_split.install()

from tinygrad import Tensor  # noqa: E402
from tinygrad.llm.gguf import gguf_parse  # noqa: E402
from tinygrad.llm.model import Transformer  # noqa: E402
from kernels.npu import q8_experts as Q8  # noqa: E402

CK = "/home/orangepi/vlm-bench/baseline-20261021/checkpoints/DeepSeekOCR-3B(A570M)/DeepSeek-OCR-Q8_0.gguf"


def rel(a: np.ndarray, b: np.ndarray) -> float:
  return float(np.abs(a - b).max() / max(np.abs(b).max(), 1e-9))


def main() -> int:
  model, _ = Transformer.from_gguf(CK, max_context=64)
  blk = model.blk[1]
  ok = True
  rng = np.random.default_rng(7)
  for name, rows, tokens in (("ffn_gate_exps", 1, 1), ("ffn_gate_exps", 1, 8), ("ffn_down_exps", 6, 1), ("ffn_down_exps", 6, 8)):
    ew = getattr(blk, name)
    w = ew.weight.numpy().astype(np.float32)                       # (64, n, k)
    _, n, k = w.shape
    plan = Q8.Q8Plan(Q8.pack_q8(w), n, k, rows)
    sel_np = rng.choice(64, size=(tokens, 6), replace=False).astype(np.int32)
    sel = Tensor(sel_np)
    x_np = (rng.standard_normal((tokens * rows, k)) * 0.6).astype(np.float32)
    x = Tensor(x_np)
    got = plan(sel, x).numpy()
    ts = []
    for _ in range(12):
      t0 = time.perf_counter(); plan(sel, x).realize(); ts.append((time.perf_counter() - t0) * 1e3)
    dt = sorted(ts)[len(ts)//2]
    # the path being replaced, on the same values (float64 so the int8 error is what is measured)
    w64 = w.astype(np.float64)
    ref = np.empty((tokens, 6, n), dtype=np.float64)
    for t in range(tokens):
      for e in range(6):
        row = t * rows + (e if rows > 1 else 0)
        ref[t, e] = x_np[row].astype(np.float64) @ w64[sel_np[t, e]].T
    err = rel(got, ref)
    good = err < 2e-2
    ok &= good
    print(f"  {name:14s} n={n:4d} k={k:4d} rows={rows} T={tokens}: rel {err:.3e}  "
          f"{dt:6.2f} ms  {'OK' if good else 'FAIL'}")
  # grouped prefill path: same pairs, routed into expert buckets; must match the per-pair body
  for name, rows in (("ffn_gate_exps", 1), ("ffn_down_exps", 6)):
    ew = getattr(blk, name)
    w = ew.weight.numpy().astype(np.float32)
    _, n, k = w.shape
    plan = Q8.Q8Plan(Q8.pack_q8(w), n, k, rows)
    tokens = 8
    pairs = tokens * 6
    sel_np = rng.choice(64, size=(tokens, 6), replace=False).astype(np.int32)
    x_np = (rng.standard_normal((tokens * rows, k)) * 0.6).astype(np.float32)
    sel_t, x_t = Tensor(sel_np.reshape(pairs)), Tensor(x_np)
    # per-pair reference (the path that measured the 3+3) and the grouped candidate
    if rows == 1:
      base = plan(sel_t.reshape(tokens, 6), x_t).reshape(pairs, n)
      rowmap = Tensor((np.arange(pairs) // 6).astype(np.int32))
    else:
      base = plan(sel_t.reshape(tokens, 6), x_t).reshape(pairs, n)
      rowmap = Tensor(np.arange(pairs).astype(np.int32))
    got = plan.grouped(sel_t, x_t, rowmap)
    err = rel(got.numpy(), base.numpy())
    good = err < 2e-3
    ok &= good
    print(f"  grouped {name:14s} pairs={pairs} rows={rows}: vs per-pair rel {err:.3e}  {'OK' if good else 'FAIL'}")
  print("PASS" if ok else "FAIL")
  return 0 if ok else 1


if __name__ == "__main__":
  sys.exit(main())
