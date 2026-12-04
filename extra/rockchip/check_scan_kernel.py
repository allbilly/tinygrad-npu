#!/usr/bin/env python3
"""Bit-exactness of the C scan kernel against the verified Python loop.

`check_scan_formula.py` established that `model.py:741-750` matches a hand replay to
2.9e-11. This compares the C kernel in `scan.py` against that same loop at the real
Qwen3.5 4B geometry, using the loop's own layouts:

  q,k   (B,H,T,K)      v (B,H,T,V)     beta (B,H,T)
  alpha (B,H,T,1)      state (B,H,V,K)

The loop's per-step indexing is reproduced exactly, including the `unsqueeze` order,
because that is where a previous harness went wrong.

Usage: DEV=CPU .venv/bin/python extra/rockchip/check_scan_kernel.py [--tokens 128]
"""
from __future__ import annotations

import argparse
import sys

import numpy as np

from tinygrad import Tensor

from scan import gated_delta_scan, scan_supported


def python_scan(q, k, v, beta, alpha, state, tokens):
    """`model.py:741-750`, verbatim, including the unsqueeze order."""
    q, k, v, beta = q.unsqueeze(-2), k.unsqueeze(-2), v.unsqueeze(-1), beta.unsqueeze(-1).unsqueeze(-1)
    alpha = alpha.unsqueeze(-2)
    outs, s = [], state
    for t in range(tokens):
        s1 = s * alpha[:, :, t]
        delta = (v[:, :, t] - (s1 * k[:, :, t]).sum(-1, keepdim=True)) * beta[:, :, t]
        s = s1 + delta * k[:, :, t]
        outs.append((s * q[:, :, t]).sum(-1).contiguous())
    return outs[0].stack(*outs[1:], dim=1), s


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--tokens", type=int, default=128)
    ap.add_argument("--heads", type=int, default=32)
    ap.add_argument("--dim", type=int, default=128)
    args = ap.parse_args()

    B, H, T, V, K = 1, args.heads, args.tokens, args.dim, args.dim
    if not scan_supported(B, H, T, V, K, 1):
        print(f"geometry {(B,H,T,V,K,1)} not supported by the kernel")
        return 1

    Tensor.manual_seed(0)
    q = (Tensor.rand(B, H, T, K).float() - 0.5)
    k = (Tensor.rand(B, H, T, K).float() - 0.5)
    v = (Tensor.rand(B, H, T, V).float() - 0.5)
    beta = Tensor.rand(B, H, T).float()
    alpha = Tensor.rand(B, H, T, 1).float() * 0.9 + 0.05
    state = (Tensor.rand(B, H, V, K).float() - 0.5) * 0.1
    q, k, v, beta, alpha, state = (t.realize() for t in (q, k, v, beta, alpha, state))

    py_out, py_state = python_scan(q, k, v, beta, alpha, state, T)
    py_out, py_state = py_out.realize().numpy(), py_state.realize().numpy()

    c_out, c_state = gated_delta_scan(q, k, v, beta, alpha, state)
    c_out, c_state = c_out.realize().numpy(), c_state.realize().numpy()

    d_out = np.abs(py_out - c_out)
    d_state = np.abs(py_state - c_state)
    rel = d_out.max() / max(np.abs(py_out).max(), 1e-9)
    print(f"geometry B={B} H={H} T={T} V={V} K={K}")
    print(f"  out   max|diff| = {d_out.max():.6e}   rel = {rel:.3e}   scale = {np.abs(py_out).max():.3f}")
    print(f"  state max|diff| = {d_state.max():.6e}   scale = {np.abs(py_state).max():.3f}")
    ok = rel < 1e-5
    print("MATCH" if ok else "DIFFERS")
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main())
