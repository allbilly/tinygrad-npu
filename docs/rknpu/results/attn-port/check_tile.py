#!/usr/bin/env python3
"""Bitwise gate for the query-blocked attention tile.

`attn_tile` makes four queries share each K/V row read. Each query's arithmetic should be untouched -
the dot in the same d order, max/exp/sum ascending over the same j range, PV ascending over j - so the
output must be bit-identical to the pre-blocking kernel. This compiles both sources with the same
TOK/CAP/H_/KVH_/D_ defines and compares them on identical buffers, for the two geometries in use:
Qwen3-0.6B (16 heads, 8 KV, d=128) and TinyLlama (32 heads, 4 KV, d=64).

  python docs/rknpu/results/attn-port/check_tile.py
"""
from __future__ import annotations

import ctypes, pathlib, subprocess, sys, time

import numpy as np

ROOT = pathlib.Path(__file__).resolve().parents[4]
HERE = pathlib.Path(__file__).resolve().parent
NEW = ROOT / "extra/rockchip/attn.c"
OLD = pathlib.Path("/tmp/attn_before.c")
CC = ["clang", "-O2", "-fPIC", "-shared", "-Wno-unused-function", "-Wno-unused-variable"]


def source(path: pathlib.Path, tok: int, cap: int, heads: int, kvh: int, dim: int) -> str:
  body = path.read_text()
  if "#ifdef PROBE" in body: body = body[:body.index("#ifdef PROBE")]
  body = body.replace("RK_POOL_ADDR_ULL", "0ULL").replace("RK_SPLIT", "0")
  body = body.replace("#define TOK 128", f"#define TOK {tok}")
  body = body.replace("#define CAP 512", f"#define CAP {cap}")
  body = body.replace("#define H_ 16", f"#define H_ {heads}")
  body = body.replace("#define KVH_ 4", f"#define KVH_ {kvh}")
  body = body.replace("#define D_ 256", f"#define D_ {dim}")
  body = body.replace("const float inv = 1.0f / 16.0f;", f"const float inv = {1.0 / (dim ** 0.5):.9f}f;")
  return body


def build(tag: str, src: str) -> ctypes.CDLL:
  c, so = HERE / f"tile_{tag}.c", HERE / f"tile_{tag}.so"
  c.write_text(src)
  r = subprocess.run(CC + ["-o", str(so), str(c)], capture_output=True, text=True)
  if r.returncode: raise SystemExit(f"{tag}: compile failed\n{r.stderr[:1200]}")
  lib = ctypes.CDLL(str(so))
  lib.rockchip_attn.argtypes = [ctypes.c_void_p]
  return lib


def run(lib, q: np.ndarray, kv: np.ndarray, pos: int, heads: int, tok: int, dim: int) -> np.ndarray:
  out = np.zeros(heads * tok * dim, dtype=np.float32)
  posbuf = ctypes.c_float(float(pos))
  args = (ctypes.c_void_p * 4)(out.ctypes.data, q.ctypes.data, kv.ctypes.data,
                               ctypes.addressof(posbuf))
  lib.rockchip_attn(ctypes.cast(args, ctypes.c_void_p))
  return out


def case(name: str, tok: int, cap: int, heads: int, kvh: int, dim: int, pos: int) -> bool:
  rng = np.random.default_rng(11)
  q = (rng.standard_normal(heads * tok * dim) * 0.5).astype(np.float32)
  kv = (rng.standard_normal(2 * kvh * cap * dim) * 0.5).astype(np.float16)
  old = build(f"old_{name}", source(OLD, tok, cap, heads, kvh, dim))
  new = build(f"new_{name}", source(NEW, tok, cap, heads, kvh, dim))
  a = run(old, q, kv, pos, heads, tok, dim)
  b = run(new, q, kv, pos, heads, tok, dim)
  same = np.array_equal(a.view(np.uint32), b.view(np.uint32))
  ts = []
  for _ in range(3):
    t0 = time.perf_counter(); run(new, q, kv, pos, heads, tok, dim); ts.append((time.perf_counter() - t0) * 1e3)
  to = []
  for _ in range(3):
    t0 = time.perf_counter(); run(old, q, kv, pos, heads, tok, dim); to.append((time.perf_counter() - t0) * 1e3)
  print(f"{name:<22} tok={tok} pos={pos}  bitwise {same}  old {min(to):.2f} ms  new {min(ts):.2f} ms"
        f"  ({min(to)/min(ts):.2f}x)")
  return same


def main() -> int:
  if not OLD.exists(): return print(f"missing {OLD} (the pre-change copy)") or 1
  ok = case("qwen3-0.6b", 128, 512, 16, 8, 128, 0)
  ok &= case("qwen3-0.6b-pos", 128, 512, 16, 8, 128, 64)
  ok &= case("tinyllama", 128, 512, 32, 4, 64, 0)
  ok &= case("decode-1tok", 1, 512, 16, 8, 128, 127)
  print("PASS" if ok else "FAIL")
  return 0 if ok else 1


if __name__ == "__main__":
  sys.exit(main())
