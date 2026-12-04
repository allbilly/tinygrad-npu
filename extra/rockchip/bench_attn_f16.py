#!/usr/bin/env python3
"""8-wide fp16 (H8) QK and PV for the TOK=1 decode attention: how much does fp16 arithmetic buy?

The kernel is load+widening+FMA at 3.1 cycles per float4 (measured). fp32 vectors are 4 lanes, so the
only way to halve the *work* - not just the loads - is fp16 arithmetic: `H8` vectors are 8 lanes and
operate in one instruction. That changes numerics (q is cast to half and the dot/PV accumulate in
fp16), so this compares with a tolerance, not bitwise, and both arms run SERIAL (RK_SPLIT=0) so the
four-way pool cannot flatter either one.

  DEV=CPU .venv/bin/python extra/rockchip/bench_attn_f16.py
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

WORK = HERE / "attn_f16"
H, KVH, D, CAP, POS, TOK = 16, 8, 128, 512, 200, 1
REF_COMMIT = "b3cd3d78d"

QK_NEST_OLD = '''  for (int j = 0; j <= last; j++) {
    const __fp16 *kj = k + ((size_t)bh_kv * CAP + j) * D_;
    for (int t = 0; t < nh; t++) {
      const float *qi = q + ((size_t)(h0 + t) * TOK + i) * D_;
      F4 acc = (F4){0, 0, 0, 0};
      for (int d = 0; d < D_; d += 4)
        acc = acc + *(const F4 *)(qi + d) * __builtin_convertvector(*(const H4 *)(kj + d), F4);
      sc[t][j] = (acc[0] + acc[1] + acc[2] + acc[3]) * inv;
    }
  }'''


def _hsum8(v: str) -> str:
  return " + ".join(f"(float){v}[{k}]" for k in range(8))


QK_NEST_NEW = f'''  if (nh == 2) {{
    /* fp16 (8 lanes) with the K row loaded once for the two heads that share it */
    for (int j = 0; j <= last; j++) {{
      const __fp16 *kj = k + ((size_t)bh_kv * CAP + j) * D_;
      const __fp16 *q0 = qh + ((size_t)(h0 + 0) * TOK + i) * D_;
      const __fp16 *q1 = qh + ((size_t)(h0 + 1) * TOK + i) * D_;
      H8 e0 = (H8){{0,0,0,0,0,0,0,0}}, e1 = (H8){{0,0,0,0,0,0,0,0}};
      for (int d = 0; d < D_; d += 8) {{
        const H8 kv = *(const H8 *)(kj + d);
        e0 = e0 + *(const H8 *)(q0 + d) * kv;
        e1 = e1 + *(const H8 *)(q1 + d) * kv;
      }}
      sc[0][j] = ({_hsum8("e0")}) * inv;
      sc[1][j] = ({_hsum8("e1")}) * inv;
    }}
  }} else {{
    for (int j = 0; j <= last; j++) {{
      const __fp16 *kj = k + ((size_t)bh_kv * CAP + j) * D_;
      for (int t = 0; t < nh; t++) {{
        const __fp16 *qi = qh + ((size_t)(h0 + t) * TOK + i) * D_;
        H8 acc8 = (H8){{0,0,0,0,0,0,0,0}};
        for (int d = 0; d < D_; d += 8)
          acc8 = acc8 + *(const H8 *)(qi + d) * *(const H8 *)(kj + d);
        sc[t][j] = ({_hsum8("acc8")}) * inv;
      }}
    }}
  }}'''

PV_OLD = '''      for (int j = 0; j <= last; j++) {
        const float p = s[j];
        const __fp16 *vj = v + ((size_t)bh_kv * CAP + j) * D_ + d0;
        const F4 pv = (F4){p, p, p, p};
        a0 = a0 + pv * __builtin_convertvector(*(const H4 *)(vj),      F4);
        a1 = a1 + pv * __builtin_convertvector(*(const H4 *)(vj + 4),  F4);
        a2 = a2 + pv * __builtin_convertvector(*(const H4 *)(vj + 8),  F4);
        a3 = a3 + pv * __builtin_convertvector(*(const H4 *)(vj + 12), F4);
      }'''

PV_NEW = '''        H8 b0 = (H8){0, 0, 0, 0, 0, 0, 0, 0}, b1 = (H8){0, 0, 0, 0, 0, 0, 0, 0};
        for (int j = 0; j <= last; j++) {
          const __fp16 p = (__fp16)s[j];
          const __fp16 *vj = v + ((size_t)bh_kv * CAP + j) * D_ + d0;
          const H8 pv = (H8){p, p, p, p, p, p, p, p};
          b0 = b0 + pv * *(const H8 *)(vj);
          b1 = b1 + pv * *(const H8 *)(vj + 8);
        }
        a0 = (F4){b0[0], b0[1], b0[2], b0[3]};
        a1 = (F4){b0[4], b0[5], b0[6], b0[7]};
        a2 = (F4){b1[0], b1[1], b1[2], b1[3]};
        a3 = (F4){b1[4], b1[5], b1[6], b1[7]};'''


def ref_body() -> str:
  return subprocess.run(["git", "show", f"{REF_COMMIT}:extra/rockchip/attn.c"], cwd=HERE,
                        capture_output=True, text=True, check=True).stdout


def apply(body: str, split: int) -> str:
  from thread_split import pool_address
  body = body.replace("RK_POOL_ADDR_ULL", f"{pool_address()}ULL")
  body = body.replace("RK_SPLIT", str(split))
  body = body.replace("#define TOK 128", f"#define TOK {TOK}")
  body = body.replace("#define CAP 512", f"#define CAP {CAP}")
  body = body.replace("#define H_ 16", f"#define H_ {H}")
  body = body.replace("#define KVH_ 4", f"#define KVH_ {KVH}")
  body = body.replace("#define D_ 256", f"#define D_ {D}")
  body = body.replace("const float inv = 1.0f / 16.0f;", f"const float inv = {1.0/(D**0.5):.9f}f;")
  body = body.replace("typedef __fp16 H4 __attribute__((vector_size(8), aligned(1)));",
                      "typedef __fp16 H4 __attribute__((vector_size(8), aligned(1)));\n"
                      "typedef __fp16 H8 __attribute__((vector_size(16), aligned(1)));")
  return body


def build(src: str, name: str) -> ctypes.CDLL:
  WORK.mkdir(parents=True, exist_ok=True)
  c, so = WORK / f"{name}.c", WORK / f"{name}.so"
  c.write_text(src)
  r = subprocess.run(["clang", "-O2", "-march=armv8.2-a+fp16", "-fPIC", "-shared", str(c), "-o", str(so)],
                     capture_output=True, text=True)
  if r.returncode:
    print(r.stderr[:1200]); raise SystemExit(1)
  return ctypes.CDLL(str(so))


def main() -> int:
  base = apply(ref_body(), 0)                 # serial reference
  assert QK_NEST_OLD in base, "QK block moved"
  # Patch only inside attn_headgroup's body: brace-match it so the Q=8 tiled function (which has its
  # own PV with b0..b3 and no a0..a3) is never touched.
  i0 = base.index("static void attn_headgroup(")
  depth, i = 0, base.index("{", i0)
  while True:
    if base[i] == "{": depth += 1
    elif base[i] == "}":
      depth -= 1
      if depth == 0: break
    i += 1
  body = base[i0:i + 1]
  assert QK_NEST_OLD in body and PV_OLD in body
  patched = body.replace(QK_NEST_OLD, QK_NEST_NEW).replace(PV_OLD, PV_NEW)
  f16 = base[:i0] + patched + base[i + 1:]
  # q becomes half in the fp16 arm (`qh`), in both attn_headgroup's signature and the caller's cast
  f16 = f16.replace("static void attn_headgroup(float *out, const float *q,",
                    "static void attn_headgroup(float *out, const __fp16 *qh,")
  f16 = f16.replace("attn_headgroup(out, q, k, v,", "attn_headgroup(out, qh, k, v,")
  # the Q=8 tiled caller has no `qh` and is never taken at TOK=1, but it must compile
  f16 = f16.replace("attn_headgroup(out, qh, k, v, kk,", "attn_headgroup(out, (const __fp16 *)q, k, v, kk,")
  ref, new = build(base, "ref_serial"), build(f16, "f16_serial")

  rng = np.random.default_rng(41)
  qf = (rng.standard_normal(H * D).astype(np.float32) * 0.5)
  qh = qf.astype(np.float16)
  kv = (rng.standard_normal(2 * KVH * CAP * D) * 0.5).astype(np.float16)
  o_ref = np.zeros(H * D, np.float32); o_new = np.zeros(H * D, np.float32)
  pos_buf = np.array([float(POS)], np.float32)

  def run(lib, out, qbuf):
    argv = (ctypes.c_void_p * 4)(out.ctypes.data, qbuf.ctypes.data, kv.ctypes.data, pos_buf.ctypes.data)
    lib["rockchip_attn"](ctypes.c_void_p(ctypes.addressof(argv)))

  run(ref, o_ref, qf); run(new, o_new, qh)
  rel = np.abs(o_ref - o_new).max() / max(1e-9, np.abs(o_ref).max())
  print(f"serial, (16,8,128) tok 1: max rel diff {rel:.3e}  (tolerance, not bitwise)")

  def t(fn, n=30):
    ts = []
    for _ in range(n):
      s0 = time.perf_counter(); fn(); ts.append((time.perf_counter() - s0) * 1e6)
    return st.median(ts)

  a1 = t(lambda: run(ref, o_ref, qf)); b1 = t(lambda: run(new, o_new, qh))
  b2 = t(lambda: run(new, o_new, qh)); a2 = t(lambda: run(ref, o_ref, qf))
  ta, tb = (a1 + a2) / 2, (b1 + b2) / 2
  print(f"per layer serial: fp32 {ta:7.1f} us   fp16(H8) {tb:7.1f} us   ratio {ta/tb:.2f}x")
  print(f"in model (attention 1.807 ms of a 25.66 ms token): step -> "
        f"{25.66-1.807*(1-tb/ta):.2f} ms = {1000/(25.66-1.807*(1-tb/ta)):.2f} tok/s (target 40.48)")
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
