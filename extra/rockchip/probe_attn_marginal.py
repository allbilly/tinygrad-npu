#!/usr/bin/env python3
"""Marginal cost of one attention query: `rockchip_attn_TOK_512` at TOK = 1, 2, 4, 8.

The decode kernel costs 64.5 us per layer for ONE query on Qwen3-0.6B (16 q heads, 8 kv heads,
d=128), while the prefill kernel of the same family costs about 21 us per query at TOK=128 on
Gemma4. If that gap is a fixed cost in the TOK=1 build, the per-query cost should halve from TOK=1
to TOK=2 and keep falling; if the per-query cost is constant, TOK=1 is simply what this kernel
costs and there is nothing to recover by restructuring the call.

Calls `attn_native.attention` directly - the real kernel, the real pool - so no model load.

  DEV=CPU .venv/bin/python extra/rockchip/probe_attn_marginal.py [heads] [kv_heads] [dim]
"""
from __future__ import annotations

import pathlib
import statistics as st
import sys
import time

HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))

import decode_measure  # noqa: E402,F401  pin the A76 cluster before any worker exists
import thread_split  # noqa: E402
thread_split.install()

from tinygrad import Tensor  # noqa: E402
from kernels.cpu import attn_native as AN  # noqa: E402

SERIAL = "--serial" in sys.argv
sys.argv = [a for a in sys.argv if a != "--serial"]
H = int(sys.argv[1]) if len(sys.argv) > 1 else 16
KVH = int(sys.argv[2]) if len(sys.argv) > 2 else 8
D = int(sys.argv[3]) if len(sys.argv) > 3 else 128
CAP, POS = 512, 200


def main() -> int:
  if SERIAL:
    AN.SPLIT_DECODE = False
    AN._PROGRAM.clear()
  print(f"heads={H} kv_heads={KVH} dim={D} cap={CAP} split_decode={AN.SPLIT_DECODE}")
  print(f"{'TOK':>4}{'ms/call':>10}{'us/query':>10}{'us/q vs TOK=1':>15}")
  base = None
  for tok in (1, 2, 4, 8, 16, 32, 64, 128):
    q = Tensor.empty(1, H, tok, D, device="CPU", dtype="float").contiguous().realize()
    kv = Tensor.empty(1, 2, KVH, CAP, D, device="CPU", dtype="half").contiguous().realize()
    for _ in range(3):
      AN.attention(q, kv, POS).realize()
    ts = []
    for _ in range(20):
      t0 = time.perf_counter()
      AN.attention(q, kv, POS).realize()
      ts.append((time.perf_counter() - t0) * 1e3)
    ms = st.median(ts)
    per = ms * 1e3 / tok
    if base is None:
      base = per
    print(f"{tok:4}{ms:10.3f}{per:10.1f}{per/base:14.2f}x")
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
