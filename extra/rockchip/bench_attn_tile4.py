#!/usr/bin/env python3
"""Q=4 query tiling for the prefill attention: one K walk for four tokens.

`attn_headgroup` handles one token and re-walks the whole K row for it; at TOK=128 that is 128 walks
per head per layer (measured: per-query kernel cost flat to rising with TOK). This builds a variant
that walks the keys once and updates four query accumulators, keeping each token's ascending-d sum
and its softmax/PV stages byte for byte, so the result must be identical.

  DEV=CPU .venv/bin/python extra/rockchip/bench_attn_tile4.py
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

WORK = HERE / "attn_tile4"
H, KVH, D, CAP, TOK, POS = 16, 4, 256, 512, 128, 0

# caller: step by 4, tail handled by the original per-token path
OLD_CALL = '''    for (int i = 0; i < TOK; i++) attn_headgroup(out, q, k, v, i, pos, a, b - a, bh_kv);'''


def make_q(Q: int) -> tuple[str, str]:
  """Caller step and the Q-token kernel, generated so Q is a parameter."""
  call = f'''    for (int i = 0; i < TOK; i += {Q}) {{
      if (i + {Q-1} < TOK) attn_headgroup{Q}(out, q, k, v, i, pos, a, b - a, bh_kv);
      else for (int kk = i; kk < TOK; kk++) attn_headgroup(out, q, k, v, kk, pos, a, b - a, bh_kv);
    }}'''
  decl = "\n".join(f"      const float *q{k} = q + ((size_t)(h0 + t) * TOK + (i + {k})) * D_;"
                   for k in range(Q))
  accs = ", ".join(f"a{k} = (F4){{0, 0, 0, 0}}" for k in range(Q))
  body = "\n".join(f"        a{k} = a{k} + *(const F4 *)(q{k} + d) * kv;" for k in range(Q))
  store = "\n".join(f"      sc[t][{k}][j] = (a{k}[0] + a{k}[1] + a{k}[2] + a{k}[3]) * inv;"
                     for k in range(Q))
  fn = f'''
static void attn_headgroup{Q}(float *out, const float *q, const __fp16 *k, const __fp16 *v,
                             int i, int pos, int h0, int nh, int bh_kv) {{
  float sc[MAXG][{Q}][CAP];
  const float inv = 1.0f / 16.0f;
  const int lastmax = pos + i + {Q-1};
  for (int j = 0; j <= lastmax; j++) {{
    const __fp16 *kj = k + ((size_t)bh_kv * CAP + j) * D_;
    for (int t = 0; t < nh; t++) {{
{decl}
      F4 {accs};
      for (int d = 0; d < D_; d += 4) {{
        const F4 kv = __builtin_convertvector(*(const H4 *)(kj + d), F4);
{body}
      }}
{store}
    }}
  }}
  const float log2e = 1.4426950216293335f;
  for (int qi = 0; qi < {Q}; qi++) {{
    const int last = pos + i + qi;
    for (int t = 0; t < nh; t++) {{
      float *s = sc[t][qi];
      float mx = s[0];
      for (int j = 1; j <= last; j++) if (s[j] > mx) mx = s[j];
      float sum = 0.0f;
      for (int j = 0; j <= last; j++) {{ s[j] = exp2_scalar((s[j] - mx) * log2e); sum += s[j]; }}
      const float inv_sum = 1.0f / sum;
      for (int j = 0; j <= last; j++) s[j] *= inv_sum;
      float *oi = out + ((size_t)(i + qi) * H_ + (h0 + t)) * D_;
      for (int d0 = 0; d0 < D_; d0 += 16) {{
        F4 b0 = (F4){{0, 0, 0, 0}}, b1 = (F4){{0, 0, 0, 0}}, b2 = (F4){{0, 0, 0, 0}}, b3 = (F4){{0, 0, 0, 0}};
        for (int j = 0; j <= last; j++) {{
          const float p = s[j];
          const __fp16 *vj = v + ((size_t)bh_kv * CAP + j) * D_ + d0;
          const F4 pv = (F4){{p, p, p, p}};
          b0 = b0 + pv * __builtin_convertvector(*(const H4 *)(vj),      F4);
          b1 = b1 + pv * __builtin_convertvector(*(const H4 *)(vj + 4),  F4);
          b2 = b2 + pv * __builtin_convertvector(*(const H4 *)(vj + 8),  F4);
          b3 = b3 + pv * __builtin_convertvector(*(const H4 *)(vj + 12), F4);
        }}
        *(F4 *)(oi + d0)      = b0;
        *(F4 *)(oi + d0 + 4)  = b1;
        *(F4 *)(oi + d0 + 8)  = b2;
        *(F4 *)(oi + d0 + 12) = b3;
      }}
    }}
  }}
}}
'''
  return call, fn


def build(src: str, name: str) -> ctypes.CDLL:
  WORK.mkdir(parents=True, exist_ok=True)
  c, so = WORK / f"{name}.c", WORK / f"{name}.so"
  c.write_text(src)
  subprocess.run(["clang", "-O2", "-fPIC", "-shared", str(c), "-o", str(so)], check=True)
  return ctypes.CDLL(str(so))


def main() -> int:
  Q = int(sys.argv[1]) if len(sys.argv) > 1 else 4
  new_call, new_fn = make_q(Q)
  base = AN._source(TOK, CAP, H, KVH, D)
  if OLD_CALL not in base:
    # The tree already ships a tiled caller (Q=4 in attn.c), so rebuild the per-token reference by
    # stripping the inserted function and restoring the original loop.
    i0 = re.search(r"static void attn_headgroup\d+\(", base).start()
    i1 = base.index("static void rockchip_attn_part(void *args, int group) {")
    base = base[:i0] + base[i1:]
    base = re.sub(r"    for \(int i = 0; i < TOK; i \+= \d+\) \{.*?\n    \}", OLD_CALL, base, flags=re.S)
  assert OLD_CALL in base, "caller loop text moved"
  patched = base.replace(OLD_CALL, new_call)
  assert "static void rockchip_attn_part(void *args, int group) {" in patched
  patched = patched.replace("static void rockchip_attn_part(void *args, int group) {",
                            new_fn + "\nstatic void rockchip_attn_part(void *args, int group) {")
  ref, new = build(base, "ref"), build(patched, f"tile{Q}")
  print(f"geometry ({H},{KVH},{D}) cap {CAP} tok {TOK} pos {POS}  Q={Q}")

  rng = np.random.default_rng(23)
  q = (rng.standard_normal(H * TOK * D).astype(np.float32) * 0.5)
  kv = (rng.standard_normal(2 * KVH * CAP * D) * 0.5).astype(np.float16)
  o_ref = np.zeros(H * TOK * D, np.float32); o_new = np.zeros_like(o_ref)
  pos_buf = np.array([float(POS)], np.float32)

  def run(lib, out):
    argv = (ctypes.c_void_p * 4)(out.ctypes.data, q.ctypes.data, kv.ctypes.data, pos_buf.ctypes.data)
    lib["rockchip_attn"](ctypes.c_void_p(ctypes.addressof(argv)))

  run(ref, o_ref); run(new, o_new)
  same = np.array_equal(o_ref, o_new)
  print(f"bitwise identical: {same}  n_differ {int((o_ref != o_new).sum())} of {o_ref.size}  "
        f"max|diff| {np.abs(o_ref - o_new).max():.3e}")

  def t(fn, out, n=20):
    ts = []
    for _ in range(n):
      s0 = time.perf_counter(); fn(out); ts.append((time.perf_counter() - s0) * 1e3)
    return st.median(ts)

  a1, b1 = t(lambda o: run(ref, o), o_ref), t(lambda o: run(new, o), o_new)
  b2, a2 = t(lambda o: run(new, o), o_new), t(lambda o: run(ref, o), o_ref)
  ta, tb = (a1 + a2) / 2, (b1 + b2) / 2
  print(f"per layer (128 tokens): current {ta:6.2f} ms   tiled {tb:6.2f} ms   ratio {ta/tb:.2f}x")
  print(f"in-model class 93.4 ms -> {93.4*tb/ta:.1f} ms, prefill 579.0 -> {579.0-93.4*(1-tb/ta):.1f} ms "
        f"(target 479.1)")
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
