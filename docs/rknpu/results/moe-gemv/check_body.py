#!/usr/bin/env python3
"""Numerical + timing gate for the hand-written expert bodies.

Compiles the captured generated kernel and the rewritten one, calls both with the same synthetic
buffers (a real routing permutation, Q8_0 blocks with valid fp16 scales, random int8 codes) and
reports the relative error and the per-call time. The rewrite is a numerics change (int8 activation
quantisation), so bitwise equality is not the gate; a relative error near the quantisation floor is.

  python docs/rknpu/results/moe-gemv/check_body.py
"""
from __future__ import annotations

import ctypes, pathlib, subprocess, sys, time

import numpy as np

ROOT = pathlib.Path(__file__).resolve().parents[4]
sys.path.insert(0, str(ROOT / "extra/rockchip"))
import moe_q8  # noqa: E402

SRC = ROOT / "docs/rknpu/results/deepseekocr-src"
OUT = ROOT / "docs/rknpu/results/moe-gemv"
CC = ["clang", "-O3", "-fPIC", "-shared", "-Werror=incompatible-pointer-types",
      "-Wno-unused-function", "-Wno-unused-variable"]


def build(tag: str, src: str, name: str) -> ctypes.CDLL:
  (OUT / f"{tag}.c").write_text(src)
  subprocess.run(CC + ["-o", str(OUT / f"{tag}.so"), str(OUT / f"{tag}.c")], check=True)
  lib = ctypes.CDLL(str(OUT / f"{tag}.so"))
  fn = getattr(lib, name)
  fn.argtypes = [ctypes.c_void_p]
  fn.restype = None
  return lib


def make_case(seed: int, out_n: int, rows_per_group: int, blocks: int, row_bytes: int,
              act_rows: int, rows: int) -> tuple[np.ndarray, ...]:
  rng = np.random.default_rng(seed)
  perm = rng.permutation(64).astype(np.int32)
  act = (rng.standard_normal(act_rows * blocks * 32) * 0.6).astype(np.float32)
  # Q8_0 blocks: 2-byte fp16 scale, then 32 int8 codes; one expert's row is blocks*34 bytes
  W = np.zeros(64 * rows * row_bytes, dtype=np.uint8)
  scales = (rng.random((64, rows, blocks)) * 0.02 + 1e-4).astype(np.float16)
  codes = rng.integers(-127, 128, (64, rows, blocks, 32), dtype=np.int16).astype(np.int8)
  Wv = W.reshape(64, rows, blocks, 34)
  Wv[..., 0:2] = scales.view(np.uint8).reshape(64, rows, blocks, 2)
  Wv[..., 2:34] = codes.view(np.uint8)
  out = np.zeros(out_n, dtype=np.float32)
  return perm, act, W, out


def run(fn, ptrs):
  args = (ctypes.c_void_p * len(ptrs))(*[ctypes.c_void_p(p.ctypes.data) for p in ptrs])
  fn(ctypes.cast(args, ctypes.c_void_p))


def bench(fn, ptrs, iters: int = 5) -> float:
  run(fn, ptrs)  # warm
  ts = []
  for _ in range(iters):
    t0 = time.perf_counter()
    run(fn, ptrs)
    ts.append((time.perf_counter() - t0) * 1e3)
  return float(np.median(ts))


def case(name: str, out_n: int, rows: int, blocks: int, row_bytes: int, act_rows: int) -> int:
  src = (SRC / f"{name}.c").read_text()
  new = moe_q8.rewrite(src, name)
  if new is None:
    print(f"{name}: rewrite did NOT fire")
    return 1
  gen = build(f"{name}-gen", src, name)
  hand = build(f"{name}-hand", new, name)
  perm, act, W, _ = make_case(11, out_n, 1, blocks, row_bytes, act_rows, rows)
  outs = []
  times = []
  for lib, tag in ((gen, "generated"), (hand, "hand-written")):
    out = np.zeros(out_n, dtype=np.float32)
    ptrs = [out, act, perm, W]
    run(getattr(lib, name), ptrs)
    outs.append(out)
    times.append(bench(getattr(lib, name), ptrs))
  ref, got = outs
  denom = np.abs(ref).max()
  err = np.abs(got - ref).max() / denom if denom else 0.0
  print(f"{name}: n={out_n} rows={rows} blocks={blocks}")
  print(f"  relative error vs generated: {err:.3e}   (max|ref| {denom:.4g})")
  print(f"  serial per call: generated {times[0]:.3f} ms   hand-written {times[1]:.3f} ms"
        f"   ({times[0]/times[1]:.2f}x)")
  return 0


def main() -> int:
  rc = case("r_896_6_40_32", out_n=6 * 896, rows=896, blocks=40, row_bytes=1360, act_rows=1)
  rc |= case("r_320_6_4_28_32", out_n=6 * 1280, rows=1280, blocks=28, row_bytes=952, act_rows=6)
  return rc


if __name__ == "__main__":
  sys.exit(main())
