#!/usr/bin/env python3
"""Numerical parity for Gemma4's fused causal attention against the explicit formula.

The ids cannot gate this (the tokenizer has no Gemma preset, so the prompt is the synthetic fixture
and its greedy output is one repeated token). What can be gated is the arithmetic: the same q and KV
cache through `_native_attention` (the kernel, with q pre-scaled by sqrt(D) to cancel its 1/sqrt(D)) and
through the explicit masked softmax evaluated in float64.

Gemma4's attention: per-head normalised Q/K, normalised V, score scale **1.0**, causal mask, and for a
sliding layer a window that is not narrower than the cache (so the causal mask is the whole mask).

  python docs/rknpu/results/gemma4-src/check_attn.py
"""
from __future__ import annotations

import pathlib, sys

import numpy as np

ROOT = pathlib.Path(__file__).resolve().parents[4]
sys.path.insert(0, str(ROOT / "extra/rockchip"))
import decode_measure  # noqa: F401  # pins affinity
import thread_split; thread_split.install()
from tinygrad.llm.kernels import replay_c as RC
RC.install()

from tinygrad import Tensor  # noqa: E402
from tinygrad.llm.gemma4 import _native_attention  # noqa: E402

HEADS, KV_HEADS, T, CAP, D = 8, 1, 128, 512, 512


def main() -> int:
  rng = np.random.default_rng(3)
  q = (rng.standard_normal((1, HEADS, T, D)) * 0.35).astype(np.float32)
  kv = np.zeros((1, 2, KV_HEADS, CAP, D), dtype=np.float16)
  kv[0, 0, 0, :T, :] = (rng.standard_normal((T, D)) * 0.5).astype(np.float16)   # keys
  kv[0, 1, 0, :T, :] = (rng.standard_normal((T, D)) * 0.5).astype(np.float16)   # values

  got = _native_attention(Tensor(q), Tensor(kv), T)
  if got is None:
    print("fused path declined this geometry")
    return 1
  g = got.numpy()

  # float64 reference: scale 1.0, causal, no window (window >= cache in this model)
  k64 = kv[0, 0, 0, :T, :].astype(np.float64)
  v64 = kv[0, 1, 0, :T, :].astype(np.float64)
  ref = np.zeros((1, HEADS, T, D), dtype=np.float64)
  mask = np.tril(np.ones((T, T), dtype=bool))
  for h in range(HEADS):
    s = q[0, h].astype(np.float64) @ k64.T
    s = np.where(mask, s, -np.inf)
    s = np.exp(s - s.max(axis=-1, keepdims=True))
    p = s / s.sum(axis=-1, keepdims=True)
    ref[0, h] = p @ v64

  denom = np.abs(ref).max()
  err = np.abs(g - ref).max() / denom
  print(f"fused vs float64 reference: max relative error {err:.3e}  (max|ref| {denom:.4g})")
  print(f"finite: {np.isfinite(g).all()}   shape {g.shape}")
  ok = err < 2e-3 and np.isfinite(g).all()
  print("PASS" if ok else "FAIL")
  return 0 if ok else 1


if __name__ == "__main__":
  sys.exit(main())
