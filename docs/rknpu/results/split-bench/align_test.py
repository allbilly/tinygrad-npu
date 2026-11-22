#!/usr/bin/env python3
"""Does the vector typedef's alignment declaration cost us? ours says aligned(4), theirs aligned(16).

tinygrad's renderer emits `typedef float float4 __attribute__((aligned(4), ext_vector_type(4)))`; the
reference tree's emitted kernels declare `aligned(16)`. If clang believes only 4-byte alignment, it
may split `ld1 {v4}` into narrower loads or avoid the vector unit at all. This compiles the SAME
captured kernel twice, changing only that attribute, checks the outputs are bitwise equal, and times
both ABBA in one process.

  make -C docs/rknpu align-test
"""
from __future__ import annotations
import ctypes, pathlib, re, statistics as st, subprocess, sys, time
import numpy as np

HERE = pathlib.Path(__file__).resolve().parent
ROOT = HERE.parents[3]
CAP = ROOT / "docs/rknpu/results/decode-kernels-fast3"
MANIFEST = (CAP / "MANIFEST.md").read_text()
BUFSZ, ROUNDS, ITERS = 1 << 20, 5, 200
KERNELS = ["E_2_16_32_4", "E_1024_4", "E_8_32_4_4", "r_16_32_4", "E_3072_3"]

def source_for(name: str) -> str:
  rows = [l for l in MANIFEST.splitlines() if l.startswith(f"| `{name}`")]
  best = max(rows, key=lambda l: float(l.split("|")[6]))
  return (CAP / "kernels" / best.split("`kernels/")[1].split("`")[0]).read_text()

def nargs(src: str) -> int:
  return max(int(m.group(1)) for m in re.finditer(r"\(unsigned long\*\)\(args_\d+\)\)\+(\d+)", src)) + 1

def build(src: str, tag: str, name: str) -> ctypes.CDLL:
  c, so = HERE / f"al_{name}_{tag}.c", HERE / f"al_{name}_{tag}.so"
  c.write_text(src)
  r = subprocess.run(["clang", "-O2", "-fPIC", "-shared", "-Werror=incompatible-pointer-types",
                      "-o", str(so), str(c)], capture_output=True, text=True)
  if r.returncode: raise SystemExit(f"{name}/{tag}: {r.stderr[:600]}")
  return ctypes.CDLL(str(so))

def bufs(n: int):
  return [((np.arange(BUFSZ, dtype=np.uint32) * (37 + i) + 12345) % 251).astype(np.uint8) for i in range(n)]

def call(lib, name: str, b) -> None:
  a = (ctypes.c_void_p * len(b))(*[x.ctypes.data for x in b])
  getattr(lib, name)(ctypes.c_void_p(ctypes.addressof(a)))

print(f"{'kernel':<16}{'aligned(4) us':>14}{'aligned(16) us':>15}{'ratio':>7}{'bitwise':>9}")
for name in KERNELS:
  src = source_for(name)
  wide = src.replace("aligned(4)", "aligned(16)").replace("aligned(2)", "aligned(8)")
  if wide == src:
    print(f"{name:<16}{'no vector typedef':>14}"); continue
  n = nargs(src)
  a4, a16 = build(src, "a4", name), build(wide, "a16", name)
  b1 = bufs(n); call(a4, name, b1); out4 = [x.copy() for x in b1]
  b2 = bufs(n); call(a16, name, b2)
  same = all((x == y).all() for x, y in zip(out4, b2))
  t4, t16 = [], []
  for _ in range(ROUNDS):
    for arm in ("a16", "a4", "a4", "a16"):
      b = bufs(n)
      t0 = time.perf_counter_ns()
      for _ in range(ITERS): call(a16 if arm == "a16" else a4, name, b)
      (t16 if arm == "a16" else t4).append((time.perf_counter_ns() - t0) / ITERS / 1e3)
  m4, m16 = st.median(t4), st.median(t16)
  print(f"{name:<16}{m4:>14.1f}{m16:>15.1f}{m4/m16:>7.3f}{str(same):>9}")
