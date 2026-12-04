#!/usr/bin/env python3
"""What does the load path cost? Same attention kernel reading an fp32 KV cache instead of fp16.

The decode kernel runs at ~3.1 cycles per float4 op, which is what an fp16 load + a widening
convert + an FMA costs. An fp32 cache removes the convert (16-byte load + FMA), so this measures the
ceiling of that change: it is a *numerics-changing* variant - the current path rounds K/V to fp16 on
store, an fp32 cache does not - so it cannot be gated by bitwise equality and would need a quality
screen before any model change.

  DEV=CPU .venv/bin/python extra/rockchip/bench_attn_fp32kv.py
"""
from __future__ import annotations

import ctypes, pathlib, re, statistics as st, subprocess, sys, time

import numpy as np

HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))

import decode_measure  # noqa: E402,F401  pin the A76 cluster
import thread_split  # noqa: E402
thread_split.install()
from kernels.cpu import attn_native as AN  # noqa: E402

WORK = HERE / "attn_fp32kv"
H, KVH, D, CAP, POS = 16, 8, 128, 512, 200
CV = re.compile(r"__builtin_convertvector\(\*\(const H4 \*\)(.*?),[ ]*F4\)")


def to_fp32(src: str) -> str:
  out = CV.sub(lambda m: f"*(const F4 *){m.group(1)}", src)
  for a, b in (("const __fp16 *k", "const float *k"), ("const __fp16 *v", "const float *v"),
               ("const __fp16 *kv", "const float *kv"),
               ("(const __fp16 **)args + 2", "(const float **)args + 2")):
    out = out.replace(a, b)
  assert "const H4" not in out.replace("typedef __fp16 H4", ""), "a half read survived the rewrite"
  return out


def build(src: str, name: str) -> ctypes.CDLL:
  WORK.mkdir(parents=True, exist_ok=True)
  c, so = WORK / f"{name}.c", WORK / f"{name}.so"
  c.write_text(src)
  subprocess.run(["clang", "-O2", "-fPIC", "-shared", str(c), "-o", str(so)], check=True)
  return ctypes.CDLL(str(so))


def main() -> int:
  base = AN._source(1, CAP, H, KVH, D)
  ref, new = build(base, "ref"), build(to_fp32(base), "fp32")
  print(f"geometry ({H},{KVH},{D}) cap {CAP} pos {POS}: fp16 cache vs fp32 cache")

  rng = np.random.default_rng(13)
  q = (rng.standard_normal(H * D).astype(np.float32) * 0.5)
  kv16 = (rng.standard_normal(2 * KVH * CAP * D) * 0.5).astype(np.float16)
  kv32 = kv16.astype(np.float32)          # the same values, so only the read path differs
  o_ref = np.zeros(H * D, np.float32); o_new = np.zeros(H * D, np.float32)
  pos_buf = np.array([float(POS)], np.float32)

  def run(lib, out, kv):
    argv = (ctypes.c_void_p * 4)(out.ctypes.data, q.ctypes.data, kv.ctypes.data, pos_buf.ctypes.data)
    lib["rockchip_attn"](ctypes.c_void_p(ctypes.addressof(argv)))

  run(ref, o_ref, kv16); run(new, o_new, kv32)
  # same stored values, so any difference is the kernel doing the widening in a different place
  same = np.array_equal(o_ref, o_new)
  print(f"bitwise identical on identical values: {same}  n_differ {int((o_ref != o_new).sum())}  "
        f"max|diff| {np.abs(o_ref - o_new).max():.3e}")
  bad = np.nonzero(o_ref != o_new)[0]
  if bad.size:
    print("  first differing lanes:", bad[:12].tolist())
    print("  lane % 16 histogram:", np.bincount(bad % 16, minlength=16).tolist())

  def t(fn, n=30):
    ts = []
    for _ in range(n):
      t0 = time.perf_counter(); fn(); ts.append((time.perf_counter() - t0) * 1e6)
    return st.median(ts)

  a1 = t(lambda: run(ref, o_ref, kv16)); b1 = t(lambda: run(new, o_new, kv32))
  b2 = t(lambda: run(new, o_new, kv32)); a2 = t(lambda: run(ref, o_ref, kv16))
  ta, tb = (a1 + a2) / 2, (b1 + b2) / 2
  print(f"per layer: fp16 {ta:7.1f} us   fp32 {tb:7.1f} us   ratio {ta/tb:.2f}x   "
        f"saving {(ta-tb)*28/1e3:.3f} ms/token over 28 layers")
  print(f"KV bytes per layer: fp16 {201*KVH*D*2/1024:.0f} KB   fp32 {201*KVH*D*4/1024:.0f} KB")
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
