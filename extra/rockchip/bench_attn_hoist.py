#!/usr/bin/env python3
"""Hoist the shared K load out of the per-head loop in attn_headgroup, and measure it.

`attn_headgroup` runs `for j { kj = ...; for t in nh { dot(q_t, kj) } }`, so the same K row is loaded
and widened once per query head, even though every head in the group reads the identical row (they
share a KV head by construction, `nh = H_/KVH_`). Swapping the two inner loops reads and widens once
per key and keeps one accumulator per head, so each head's ascending-d sum is untouched: bitwise.

  DEV=CPU .venv/bin/python extra/rockchip/bench_attn_hoist.py
"""
from __future__ import annotations

import ctypes, pathlib, statistics as st, subprocess, sys, time

import numpy as np

HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))

import decode_measure  # noqa: E402,F401  pin the A76 cluster
import thread_split  # noqa: E402
thread_split.install()
from kernels.cpu import attn_native as AN  # noqa: E402

WORK = HERE / "attn_hoist"
H, KVH = (int(sys.argv[1]), int(sys.argv[2])) if len(sys.argv) > 2 else (16, 8)
D = int(sys.argv[3]) if len(sys.argv) > 3 else 128
CAP, POS = 512, 200
NH = H // KVH

OLD = '''  for (int j = 0; j <= last; j++) {
    const __fp16 *kj = k + ((size_t)bh_kv * CAP + j) * D_;
    for (int t = 0; t < nh; t++) {
      const float *qi = q + ((size_t)(h0 + t) * TOK + i) * D_;
      F4 acc = (F4){0, 0, 0, 0};
      for (int d = 0; d < D_; d += 4)
        acc = acc + *(const F4 *)(qi + d) * __builtin_convertvector(*(const H4 *)(kj + d), F4);
      sc[t][j] = (acc[0] + acc[1] + acc[2] + acc[3]) * inv;
    }
  }'''

def make_new(nh: int) -> str:
  accs = ", ".join(f"a{k} = (F4){{0, 0, 0, 0}}" for k in range(nh))
  ptrs = "\n".join(f"      const float *q{k} = q + ((size_t)(h0 + {k}) * TOK + i) * D_;"
                    for k in range(nh))
  body = "\n".join(f"        a{k} = a{k} + *(const F4 *)(q{k} + d) * kv;" for k in range(nh))
  store = "\n".join(f"      sc[{k}][j] = (a{k}[0] + a{k}[1] + a{k}[2] + a{k}[3]) * inv;"
                     for k in range(nh))
  return f'''  if (nh == {nh}) {{
    for (int j = 0; j <= last; j++) {{
      const __fp16 *kj = k + ((size_t)bh_kv * CAP + j) * D_;
{ptrs}
      F4 {accs};
      for (int d = 0; d < D_; d += 4) {{
        const F4 kv = __builtin_convertvector(*(const H4 *)(kj + d), F4);
{body}
      }}
{store}
    }}
  }} else'''


def build(src: str, name: str) -> ctypes.CDLL:
  WORK.mkdir(parents=True, exist_ok=True)
  c, so = WORK / f"{name}.c", WORK / f"{name}.so"
  c.write_text(src)
  subprocess.run(["clang", "-O2", "-fPIC", "-shared", str(c), "-o", str(so)], check=True)
  return ctypes.CDLL(str(so))


def main() -> int:
  base = AN._source(1, CAP, H, KVH, D)
  assert OLD in base, "the QK loop text moved; re-read attn.c"
  ref, new = build(base, "ref"), build(base.replace(OLD, make_new(NH) + " " + OLD.strip()), "hoist")
  print(f"geometry ({H},{KVH},{D}) cap {CAP} pos {POS}, nh = {H//KVH}")

  rng = np.random.default_rng(17)
  q = (rng.standard_normal(H * D).astype(np.float32) * 0.5)
  kv = (rng.standard_normal(2 * KVH * CAP * D) * 0.5).astype(np.float16)
  o_ref = np.zeros(H * D, np.float32); o_new = np.zeros(H * D, np.float32)
  pos_buf = np.array([float(POS)], np.float32)

  def run(lib, out):
    argv = (ctypes.c_void_p * 4)(out.ctypes.data, q.ctypes.data, kv.ctypes.data, pos_buf.ctypes.data)
    lib["rockchip_attn"](ctypes.c_void_p(ctypes.addressof(argv)))

  run(ref, o_ref); run(new, o_new)
  same = np.array_equal(o_ref, o_new)
  print(f"bitwise identical: {same}  n_differ {int((o_ref != o_new).sum())}  "
        f"max|diff| {np.abs(o_ref - o_new).max():.3e}")

  def t(fn, out, n=30):
    ts = []
    for _ in range(n):
      s0 = time.perf_counter(); fn(out); ts.append((time.perf_counter() - s0) * 1e6)
    return st.median(ts)

  a1, b1 = t(lambda o: run(ref, o), o_ref), t(lambda o: run(new, o), o_new)
  b2, a2 = t(lambda o: run(new, o), o_new), t(lambda o: run(ref, o), o_ref)
  ta, tb = (a1 + a2) / 2, (b1 + b2) / 2
  print(f"per layer: current {ta:7.1f} us   hoisted {tb:7.1f} us   ratio {ta/tb:.2f}x   "
        f"in-model attention 1.807 -> {1.807*tb/ta:.3f} ms, step 25.66 -> "
        f"{25.66-1.807*(1-tb/ta):.2f} ms = {1000/(25.66-1.807*(1-tb/ta)):.2f} tok/s")
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
