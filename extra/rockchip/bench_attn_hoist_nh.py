#!/usr/bin/env python3
"""Generalise the K/V hoist: one K load per key for nh query heads, generated per nh.

`attn_headgroup` re-reads the shared K row once per query head; the nh==2 version hoists that and is
bitwise (0 of 2048 lanes) and 1.13x. For nh = 4/7/8 the same transform needs an unrolled body (a
runtime-bounded `F4 acc[nh]` would spill). This builds the reference from the commit before the hoist
was wired and the candidate from a generated body, on the real geometries.

  DEV=CPU .venv/bin/python extra/rockchip/bench_attn_hoist_nh.py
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

WORK = HERE / "attn_hoist_nh"
CAP, POS = 512, 200
REF_COMMIT = "b3cd3d78d"      # last commit before the nh==2 hoist was wired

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


def ref_body() -> str:
  return subprocess.run(["git", "show", f"{REF_COMMIT}:extra/rockchip/attn.c"], cwd=HERE,
                        capture_output=True, text=True, check=True).stdout


def apply_defines(body: str, tok: int, h: int, kvh: int, dim: int) -> str:
  """The same replacements attn_native._source makes, applied to an arbitrary body."""
  from thread_split import pool_address
  body = body.replace("RK_POOL_ADDR_ULL", f"{pool_address()}ULL")
  body = body.replace("RK_SPLIT", "1" if (tok >= 8 or AN.SPLIT_DECODE) else "0")
  body = body.replace("#define TOK 128", f"#define TOK {tok}")
  body = body.replace("#define CAP 512", f"#define CAP {CAP}")
  body = body.replace("#define H_ 16", f"#define H_ {h}")
  body = body.replace("#define KVH_ 4", f"#define KVH_ {kvh}")
  body = body.replace("#define D_ 256", f"#define D_ {dim}")
  return body.replace("const float inv = 1.0f / 16.0f;", f"const float inv = {1.0/(dim**0.5):.9f}f;")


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
  }} else {OLD}'''


def build(src: str, name: str) -> ctypes.CDLL:
  WORK.mkdir(parents=True, exist_ok=True)
  c, so = WORK / f"{name}.c", WORK / f"{name}.so"
  c.write_text(src)
  subprocess.run(["clang", "-O2", "-fPIC", "-shared", str(c), "-o", str(so)], check=True)
  return ctypes.CDLL(str(so))


def case(tok: int, h: int, kvh: int, dim: int) -> None:
  base = apply_defines(ref_body(), tok, h, kvh, dim)
  assert OLD in base, "per-head QK text not in the reference commit"
  nh = h // kvh
  ref = build(base, f"ref_{tok}_{h}_{kvh}_{dim}")
  new = build(base.replace(OLD, make_new(nh)), f"hoist{nh}_{tok}_{h}_{dim}")

  rng = np.random.default_rng(31)
  q = (rng.standard_normal(h * tok * dim).astype(np.float32) * 0.5)
  kv = (rng.standard_normal(2 * kvh * CAP * dim) * 0.5).astype(np.float16)
  o_ref = np.zeros(h * tok * dim, np.float32); o_new = np.zeros_like(o_ref)
  pos_buf = np.array([float(POS)], np.float32)

  def run(lib, out):
    argv = (ctypes.c_void_p * 4)(out.ctypes.data, q.ctypes.data, kv.ctypes.data, pos_buf.ctypes.data)
    lib["rockchip_attn"](ctypes.c_void_p(ctypes.addressof(argv)))

  run(ref, o_ref); run(new, o_new)
  same = np.array_equal(o_ref, o_new)
  print(f"({h},{kvh},{dim}) tok {tok} nh {nh}: bitwise {same}  n_differ {int((o_ref != o_new).sum())}  "
        f"max|diff| {np.abs(o_ref - o_new).max():.3e}")

  def t(fn, out, n=20):
    ts = []
    for _ in range(n):
      s0 = time.perf_counter(); fn(out); ts.append((time.perf_counter() - s0) * 1e3)
    return st.median(ts)

  a1, b1 = t(lambda o: run(ref, o), o_ref), t(lambda o: run(new, o), o_new)
  b2, a2 = t(lambda o: run(new, o), o_new), t(lambda o: run(ref, o), o_ref)
  ta, tb = (a1 + a2) / 2, (b1 + b2) / 2
  print(f"   per layer: current {ta:6.2f} ms   hoist{nh} {tb:6.2f} ms   ratio {ta/tb:.2f}x")


def main() -> int:
  for tok, h, kvh, dim in ((1, 16, 4, 256), (1, 14, 2, 64), (1, 32, 4, 64)):
    case(tok, h, kvh, dim)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
