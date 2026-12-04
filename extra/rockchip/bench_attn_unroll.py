#!/usr/bin/env python3
"""Is the decode attention kernel limited by its single-accumulator QK chain?

`attn_headgroup` computes each key's dot product as one F4 accumulator walked 32 times
(`acc = acc + qv * k`), i.e. a 32-deep dependency chain through a 4-cycle FMA, while the PV loop
right below it already keeps four accumulators. Keys are independent, so two keys can be walked at
once without touching either one's summation order - the result must be bitwise, and the chain
latency is hidden behind the second dot.

This builds the pristine kernel and the two-key version from the same `attn.c` text and checks both
properties on the real decode geometry (16 q heads, 8 kv heads, d=128, cap 512, 1 token).

  DEV=CPU .venv/bin/python extra/rockchip/bench_attn_unroll.py [keys-per-iter]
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

WORK = HERE / "attn_unroll"
H, KVH, D, CAP, POS = 16, 8, 128, 512, 200
UNROLL = int(sys.argv[1]) if len(sys.argv) > 1 else 2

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


def make_new(u: int) -> str:
  # u independent keys in flight; the tail repeats the last key and discards it, so no key's own
  # ascending-d sequence changes and the comparison stays exact.
  loads = "\n".join(f"    const __fp16 *kj{k} = k + ((size_t)bh_kv * CAP + jjs[{k}]) * D_;"
                    for k in range(u))
  accs = "\n".join(f"      F4 acc{k} = (F4){{0, 0, 0, 0}};" for k in range(u))
  body = "\n".join(f"        acc{k} = acc{k} + qv * __builtin_convertvector(*(const H4 *)(kj{k} + d), F4);"
                   for k in range(u))
  stores = "\n".join(f"      if (jjs[{k}] <= last) sc[t][jjs[{k}]] = (acc{k}[0] + acc{k}[1] + acc{k}[2] + acc{k}[3]) * inv;"
                     for k in range(u))
  inits = ", ".join(f"jjs[{k}]" for k in range(u))
  return f'''  for (int j = 0; j <= last; j += {u}) {{
    int jjs[{u}]; {{ int base = j; for (int k = 0; k < {u}; k++) jjs[k] = base + k <= last ? base + k : last; }}
{loads}
    for (int t = 0; t < nh; t++) {{
      const float *qi = q + ((size_t)(h0 + t) * TOK + i) * D_;
{accs}
      for (int d = 0; d < D_; d += 4) {{
        const F4 qv = *(const F4 *)(qi + d);
{body}
      }}
{stores}
    }}
  }}'''


def build(src: str, name: str) -> ctypes.CDLL:
  WORK.mkdir(parents=True, exist_ok=True)
  c, so = WORK / f"{name}.c", WORK / f"{name}.so"
  c.write_text(src)
  subprocess.run(["clang", "-O2", "-fPIC", "-shared", str(c), "-o", str(so)], check=True)
  return ctypes.CDLL(str(so))


def main() -> int:
  base = AN._source(1, CAP, H, KVH, D)
  assert OLD in base, "the QK loop text moved; re-read attn.c"
  ref = build(base, "ref")
  new = build(base.replace(OLD, make_new(UNROLL)), "new")
  print(f"geometry ({H},{KVH},{D}) cap {CAP} pos {POS}  keys-in-flight {UNROLL}")

  rng = np.random.default_rng(11)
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
  if not same:
    i = np.nonzero(o_ref != o_new)[0][:3]
    for k in i: print(f"  [{k}] ref {o_ref[k]!r} new {o_new[k]!r}")

  def t(fn, out, n=30):
    ts = []
    for _ in range(n):
      t0 = time.perf_counter(); fn(out); ts.append((time.perf_counter() - t0) * 1e6)
    return st.median(ts)

  a1, b1 = t(lambda o: run(ref, o), o_ref), t(lambda o: run(new, o), o_new)
  b2, a2 = t(lambda o: run(new, o), o_new), t(lambda o: run(ref, o), o_ref)
  ta, tb = (a1 + a2) / 2, (b1 + b2) / 2
  print(f"per layer: current {ta:7.1f} us   unrolled {tb:7.1f} us   ratio {ta/tb:.2f}x   "
        f"saving {(ta-tb)*28/1e3:.3f} ms/token over 28 layers")
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
