#!/usr/bin/env python3
"""Gate for the fp32 KV cache: does the kernel stay closer to exact, and is it faster?

The kernel converted every K/V lane group from fp16 to fp32 (`fcvtl`), one extra instruction per 4-lane
MAC in a loop that is instruction-bound. The cache is now fp32, so the convert is gone and the cache
reads 4 bytes per lane instead of 2. This compiles the current kernel (`extra/rockchip/attn.c`, fp32
cache) and the frozen fp16-cache kernel (`attn_ref.c`), feeds them the same values (the fp16 arm gets the
fp16-rounded copy it would have had), and compares both against a float64 reference.

PASS requires the fp32 arm to be at least as close to exact as the fp16 arm and under 1e-3.

  python docs/rknpu/results/attn-port/check_tile.py
"""
from __future__ import annotations

import ctypes, pathlib, subprocess, sys, time

import numpy as np

ROOT = pathlib.Path(__file__).resolve().parents[4]
HERE = pathlib.Path(__file__).resolve().parent
NEW = ROOT / "extra/rockchip/attn.c"
OLD = HERE / "attn_ref.c"   # frozen fp16-cache kernel
CC = ["clang", "-O2", "-mcpu=native", "-fPIC", "-shared", "-Wno-unused-function", "-Wno-unused-variable"]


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
  args = (ctypes.c_void_p * 4)(out.ctypes.data, q.ctypes.data, kv.ctypes.data, ctypes.addressof(posbuf))
  lib.rockchip_attn(ctypes.cast(args, ctypes.c_void_p))
  return out


def ref64(q: np.ndarray, kv32: np.ndarray, tok: int, cap: int, heads: int, kvh: int, dim: int, pos: int):
  qq, kk = q.reshape(heads, tok, dim).astype(np.float64), kv32[:kvh*cap*dim].reshape(kvh, cap, dim).astype(np.float64)
  vv = kv32[kvh*cap*dim:].reshape(kvh, cap, dim).astype(np.float64)
  out = np.zeros((heads, tok, dim), dtype=np.float64)
  for h in range(heads):
    kh = h // (heads // kvh)
    for i in range(tok):
      last = pos + i
      s = qq[h, i] @ kk[kh, :last+1].T / np.sqrt(dim)
      p = np.exp2((s - s.max()) * np.log2(np.e))
      p /= p.sum()
      out[h, i] = p @ vv[kh, :last+1]
  return out.transpose(1, 0, 2).reshape(-1)   # token-major, the layout both kernels are compared in


def case(name: str, tok: int, cap: int, heads: int, kvh: int, dim: int, pos: int) -> bool:
  rng = np.random.default_rng(11)
  q = (rng.standard_normal(heads * tok * dim) * 0.5).astype(np.float32)
  kv32 = (rng.standard_normal(2 * kvh * cap * dim) * 0.5).astype(np.float32)
  kv16 = kv32.astype(np.float16)
  new = build(f"new_{name}", source(NEW, tok, cap, heads, kvh, dim))
  old = build(f"old_{name}", source(OLD, tok, cap, heads, kvh, dim))
  a = run(new, q, kv32, pos, heads, tok, dim)
  b = run(old, q, kv16, pos, heads, tok, dim).reshape(heads, tok, dim).transpose(1, 0, 2).reshape(-1)
  r = ref64(q, kv32, tok, cap, heads, kvh, dim, pos)
  den = max(float(np.abs(r).max()), 1e-9)
  ea, eb = float(np.abs(a - r).max() / den), float(np.abs(b - r).max() / den)
  tn, to = [], []
  for _ in range(3):
    t0 = time.perf_counter(); run(new, q, kv32, pos, heads, tok, dim); tn.append((time.perf_counter() - t0) * 1e3)
    t0 = time.perf_counter(); run(old, q, kv16, pos, heads, tok, dim); to.append((time.perf_counter() - t0) * 1e3)
  print(f"{name:<16} fp32 err {ea:.2e}  fp16 err {eb:.2e}  |  fp32 {min(tn):.2f} ms  fp16 {min(to):.2f} ms "
        f"({min(to)/min(tn):.2f}x)")
  return ea <= eb and ea < 1e-3


def main() -> int:
  if not OLD.exists(): return print(f"missing {OLD}") or 1
  ok = case("tinyllama", 128, 512, 32, 4, 64, 0)
  ok &= case("qwen2-0.5b", 128, 512, 14, 2, 64, 0)
  ok &= case("decode-1tok", 1, 512, 16, 8, 128, 127)
  print("PASS" if ok else "FAIL")
  return 0 if ok else 1


if __name__ == "__main__":
  sys.exit(main())
