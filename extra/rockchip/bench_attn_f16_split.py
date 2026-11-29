#!/usr/bin/env python3
"""Why the fp16 attention arm delivers ~half its isolated ratio in model: a 2x2 at the row's key count.

`bench_attn_f16.py` measured 1.69x, but it ran SERIAL (RK_SPLIT=0) at 201 keys. The model runs the same
kernel POOLED - `SPLIT_DECODE = True` - at a mean of 160 keys, and its attention class is 1.807 ms,
which is exactly 28 x 258/4, i.e. the fourth of the serial per-layer time. So two things differ: the
window (201 -> 160) and the four-way pool. This separates them:

    {fp32, fp16} x {split 0, split 1} at pos 160

  DEV=CPU .venv/bin/python extra/rockchip/bench_attn_f16_split.py
"""
from __future__ import annotations

import ctypes
import pathlib
import statistics as st
import sys
import time

import numpy as np

HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))

import decode_measure  # noqa: E402,F401  pin the A76 cluster
import thread_split  # noqa: E402
thread_split.install()
import bench_attn_f16 as B  # noqa: E402  the transforms and the builder live there

H, KVH, D, CAP, TOK = 16, 8, 128, 512, 1
POS = 160          # the row decodes positions 129..191, so the mean key count is ~160
KEYS = POS + 1


def arm(split: int, f16: bool) -> ctypes.CDLL:
  B.H, B.KVH, B.D, B.CAP, B.TOK = H, KVH, D, CAP, TOK
  base = B.apply(B.ref_body(), split)
  if not f16:
    return B.build(base, f"ref_s{split}")
  i0 = base.index("static void attn_headgroup(")
  depth, i = 0, base.index("{", i0)
  while True:
    if base[i] == "{": depth += 1
    elif base[i] == "}":
      depth -= 1
      if depth == 0: break
    i += 1
  body = base[i0:i + 1]
  assert B.QK_NEST_OLD in body and B.PV_OLD in body, "kernel moved"
  patched = body.replace(B.QK_NEST_OLD, B.QK_NEST_NEW).replace(B.PV_OLD, B.PV_NEW)
  src = base[:i0] + patched + base[i + 1:]
  src = src.replace("static void attn_headgroup(float *out, const float *q,",
                    "static void attn_headgroup(float *out, const __fp16 *qh,")
  src = src.replace("attn_headgroup(out, q, k, v,", "attn_headgroup(out, qh, k, v,")
  src = src.replace("attn_headgroup(out, qh, k, v, kk,",
                    "attn_headgroup(out, (const __fp16 *)q, k, v, kk,")
  return B.build(src, f"f16_s{split}")


def main() -> int:
  libs = {(s, f): arm(s, f) for s in (0, 1) for f in (False, True)}
  rng = np.random.default_rng(41)
  qf = (rng.standard_normal(H * D).astype(np.float32) * 0.5)
  qh = qf.astype(np.float16)
  kv = (rng.standard_normal(2 * KVH * CAP * D) * 0.5).astype(np.float16)
  pos_buf = np.array([float(POS)], np.float32)
  out = {(s, f): np.zeros(H * D, np.float32) for s in (0, 1) for f in (False, True)}

  def run(split: int, f16: bool, n: int = 20) -> float:
    lib, o, qb = libs[(split, f16)], out[(split, f16)], (qh if f16 else qf)
    argv = (ctypes.c_void_p * 4)(o.ctypes.data, qb.ctypes.data, kv.ctypes.data, pos_buf.ctypes.data)
    fn = lib["rockchip_attn"]
    for _ in range(3): fn(ctypes.c_void_p(ctypes.addressof(argv)))
    ts = []
    for _ in range(n):
      s0 = time.perf_counter(); fn(ctypes.c_void_p(ctypes.addressof(argv)))
      ts.append((time.perf_counter() - s0) * 1e6)
    return st.median(ts)

  # ABBA per arm so a thermal ramp cannot favour the first
  times = {}
  for s in (0, 1):
    a1, b1 = run(s, False), run(s, True)
    b2, a2 = run(s, True), run(s, False)
    times[(s, False)], times[(s, True)] = (a1 + a2) / 2, (b1 + b2) / 2

  d = np.abs(out[(0, False)] - out[(0, True)]).max() / max(1e-9, np.abs(out[(0, False)]).max())
  print(f"(16,8,128) TOK=1 at pos {POS} ({KEYS} keys), max rel diff fp32 vs fp16: {d:.3e}")
  print(f"{'arm':22}{'fp32 us':>10}{'fp16 us':>10}{'ratio':>8}{'28 layers fp32':>16}{'saved ms':>10}")
  for s in (0, 1):
    a, b = times[(s, False)], times[(s, True)]
    print(f"{'split=' + str(s):22}{a:10.1f}{b:10.1f}{a/b:7.2f}x{a*28/1e3:16.2f}{(a-b)*28/1e3:10.2f}")
  a0, b0 = times[(0, False)], times[(0, True)]
  a1, b1 = times[(1, False)], times[(1, True)]
  print(f"\nwindow effect  (201 -> {KEYS} keys, serial): fp32 {a0:.1f} us vs 258.6 at 201 keys "
        f"= {a0/258.6:.2f}x of the bench's work")
  print(f"pool effect    (serial -> 4-way, fp32): {a0/a1:.2f}x, and the fp16 ratio moves "
        f"{a0/b0:.2f}x -> {a1/b1:.2f}x")
  print(f"in model: 28 x pooled fp32 {a1*28/1e3:.2f} ms against the ledger's 1.807; "
        f"pooled fp16 saves {(a1-b1)*28/1e3:.2f} ms, measured saved 0.39")
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
