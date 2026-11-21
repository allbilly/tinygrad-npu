#!/usr/bin/env python3
"""Paired microbenchmark: shipped decode attention (fp32 + cast) vs fp16 vs the reference's shape.

Arms, all on the same buffers, interleaved A,B,C,C,B,A:
  A  cast_kv + attn_fp32   what currently runs: `kv.float()` then `attn.c`, accumulator in `out`
  B  attn_fp16             same loop, fp16 K/V, accumulator in `out` (the arm ABBA refuted)
  C  attn_ref              reference shape: fp16 K/V, float4 q, local accumulator + local softmax

`attn_ref` is a transcription of `rockchip_cpu_attention` in
`~/tinygrad/tinygrad/llm/kernels/rockchip_cpu.py` with our exp2 polynomial (that tree links libm
for `expf`; this tree compiles `-nostdlib`).

Checks first, timing second: every arm is compared with a float64 reference, and the arms must
agree with each other to float rounding. Then 5 rounds of 20 iterations each, temperature and
memory throughput recorded per round, and the result is reported as per-arm medians *and* paired
ratios, because a median alone hides a configuration that wins half the time.

  python docs/rknpu/results/attn-port/bench.py [rounds] [iters]
"""
import ctypes, os, pathlib, statistics as st, subprocess, sys, time

HERE = pathlib.Path(__file__).resolve().parent
ROOT = HERE.parents[3]
sys.path.insert(0, str(ROOT / "extra/rockchip"))
import numpy as np

H, KVH, D, CAP = 16, 4, 256, 512
ROUNDS = int(sys.argv[1]) if len(sys.argv) > 1 else 5
ITERS = int(sys.argv[2]) if len(sys.argv) > 2 else 20
CC = ["clang", "-O2", "-fPIC", "-shared", "-Werror=incompatible-pointer-types"]
POOL = str(ROOT / "extra/rockchip" / "librkpool.so")


def build(tag: str, extra=()) -> ctypes.CDLL:
  so = HERE / f"bench_{tag}.so"
  sys.path.insert(0, str(ROOT / "extra/rockchip"))
  from thread_split import pool_address
  r = subprocess.run(CC + list(extra) + [f"-DRK_POOL_ADDR_ULL={pool_address()}ULL",
                                         "-o", str(so), str(HERE / "bench.c"), POOL], capture_output=True, text=True)
  if r.returncode: raise SystemExit(f"compile failed ({tag}):\n{r.stderr[:2000]}")
  return ctypes.CDLL(str(so))


def ref_f64(q, cache, used):
  """float64 reference: out[h] = softmax(q[h] @ k / 16) @ v, over the first `used` keys."""
  k = cache[0].astype(np.float64)   # (KVH, CAP, D)
  v = cache[1].astype(np.float64)
  out = np.zeros((H, D), np.float64)
  for h in range(H):
    g = h // (H // KVH)
    s = (k[g, :used] @ q[h].astype(np.float64)) / 16.0
    p = np.exp(s - s.max()); p /= p.sum()
    out[h] = p @ v[g, :used]
  return out


def main() -> int:
  plain, phased = build("plain"), build("phase", ["-DPHASE"])
  rng = np.random.default_rng(11)
  cache = (rng.standard_normal((2, KVH, CAP, D)) * 0.5).astype(np.float16)
  q = (rng.standard_normal((H, D)) * 0.5).astype(np.float32)
  out = {a: np.zeros((H, D), np.float32) for a in ("fp32", "fp16", "ref")}
  kvc = np.zeros((2, KVH, CAP, D), np.float32)

  # ---- correctness ----
  print("correctness vs a float64 reference (max |rel| over all 4096 outputs)")
  for used in (CAP, 146):
    pos = np.array([used - 1], np.float32)
    args = {}
    for name, fn, kv, o in (
        ("fp32", plain.attn_fp32, kvc, out["fp32"]),
        ("fp16", plain.attn_fp16, cache, out["fp16"]),
        ("ref", plain.attn_ref, cache, out["ref"])):
      if name == "fp32":
        a = (ctypes.c_void_p * 2)(kvc.ctypes.data, cache.ctypes.data)
        plain.cast_kv(ctypes.cast(a, ctypes.c_void_p))
      a = (ctypes.c_void_p * 4)(o.ctypes.data, q.ctypes.data, kv.ctypes.data, pos.ctypes.data)
      getattr(plain, {"fp32": "attn_fp32", "fp16": "attn_fp16", "ref": "attn_ref"}[name])(ctypes.cast(a, ctypes.c_void_p))
      args[name] = a
    r = ref_f64(q, cache, used)
    line = f"  used={used:<4}"
    for name in ("fp32", "fp16", "ref"):
      d = np.abs(out[name].astype(np.float64) - r) / (np.abs(r) + 1e-6)
      line += f"  {name} {d.max():.2e}"
    print(line)
    for a, b in (("fp32", "fp16"), ("fp16", "ref")):
      d = np.abs(out[a].astype(np.float64) - out[b].astype(np.float64)).max()
      print(f"    arm agreement {a} vs {b}: max|abs| {d:.3e}")

  def timed(used: int):
    """ABCCBA rounds at one key length; returns per-arm medians in us per whole call."""
    pos = np.array([used - 1], np.float32)
    A = (ctypes.c_void_p * 4)(out["fp32"].ctypes.data, q.ctypes.data, kvc.ctypes.data, pos.ctypes.data)
    B = (ctypes.c_void_p * 4)(out["fp16"].ctypes.data, q.ctypes.data, cache.ctypes.data, pos.ctypes.data)
    C = (ctypes.c_void_p * 4)(out["ref"].ctypes.data, q.ctypes.data, cache.ctypes.data, pos.ctypes.data)
    CAST = (ctypes.c_void_p * 2)(kvc.ctypes.data, cache.ctypes.data)
    an, bn, cn = (ctypes.cast(x, ctypes.c_void_p) for x in (A, B, C))
    casn = ctypes.cast(CAST, ctypes.c_void_p)

    def arm(name):
      t0 = time.perf_counter_ns()
      for _ in range(ITERS):
        if name == "A": plain.cast_kv(casn); plain.attn_fp32(an)
        elif name == "B": plain.attn_fp16(bn)
        elif name == "D": plain.attn_ref_split(cn)
        elif name == "E": plain.attn_noop(cn)
        else: plain.attn_ref(cn)
      return (time.perf_counter_ns() - t0) / ITERS / 1e3

    def cast_only():
      t0 = time.perf_counter_ns()
      for _ in range(ITERS): plain.cast_kv(casn)
      return (time.perf_counter_ns() - t0) / ITERS / 1e3

    print(f"\n{ROUNDS} rounds x {ITERS} iterations, ABCCBA / DC inside each round, used={used}")
    print(f"{'round':>5}{'temp C':>9}{'mem GB/s':>10}{'A cast+f32':>12}{'B fp16':>10}{'C ref':>9}{'D split':>9}{'E floor':>9}{'C/D':>7}")
    rows, temps, mems = {k: [] for k in "ABCDE"}, [], []
    import decode_measure as dm
    for r in range(ROUNDS):
      temps.append(float(open("/sys/class/thermal/thermal_zone0/temp").read()) / 1000.0)
      mems.append(dm.mem_calibration())
      t = {}
      for name in ("E", "D", "C", "B", "A", "A", "B", "C", "D", "E"):
        t.setdefault(name, []).append(arm(name))
      for name in t: rows[name].append(min(t[name]))
      a, b, c, d = (st.median(rows[k]) for k in "ABCD")
      e = st.median(rows["E"])
      print(f"{r+1:>5}{temps[-1]:>9.1f}{mems[-1]:>10.1f}{a:>12.1f}{b:>10.1f}{c:>9.1f}{d:>9.1f}{e:>9.1f}{c/d:>7.3f}")
    a, b, c, d = (st.median(rows[k]) for k in "ABCD")
    spread = {k: (max(v) - min(v)) / st.median(v) * 100 for k, v in rows.items()}
    cs = [cast_only() for _ in range(5)]
    cspread = (max(cs) - min(cs)) / st.median(cs) * 100
    print(f"  median A cast+fp32 {a:7.1f} us (spread {spread['A']:4.1f}%)  "
          f"B fp16 {b:7.1f} (spread {spread['B']:4.1f}%)  C ref {c:7.1f} (spread {spread['C']:4.1f}%)  "
          f"D 4-way {d:7.1f} (spread {spread['D']:4.1f}%)  "
          f"E pool floor {st.median(rows['E']):6.1f} us (4 no-op parts)")
    print(f"  D minus floor: {d - st.median(rows['E']):.1f} us of actual kernel work across 4 parts")
    print(f"  cast alone {st.median(cs):7.1f} us (spread {cspread:4.1f}%)  "
          f"C/A {a/c:.3f}x  C/B {b/c:.3f}x  -> per token (8 layers) {(a-c)*8/1000:+.3f} ms vs shipped")
    return a, b, c, spread

  res = {u: timed(u) for u in (146, CAP)}

  # ---- phase split from the instrumented build ----
  print("\nphase split (instrumented build, median of 30 calls, one call = 16 heads, used=146)")
  arr = (ctypes.c_double * 3).in_dll(phased, "phase_ns")
  pos = np.array([145], np.float32)
  per_arm = {
    "fp32": (ctypes.c_void_p * 4)(out["fp32"].ctypes.data, q.ctypes.data, kvc.ctypes.data, pos.ctypes.data),
    "fp16": (ctypes.c_void_p * 4)(out["fp16"].ctypes.data, q.ctypes.data, cache.ctypes.data, pos.ctypes.data),
    "ref":  (ctypes.c_void_p * 4)(out["ref"].ctypes.data, q.ctypes.data, cache.ctypes.data, pos.ctypes.data),
  }
  fns = {"fp32": phased.attn_fp32, "fp16": phased.attn_fp16, "ref": phased.attn_ref}
  res_ph = {k: [] for k in per_arm}
  for _ in range(30):
    for name, fn in fns.items():
      # phase_ns is a C global that ACCUMULATES across calls; reading it without zeroing printed the
      # same running total for every arm (identical rows in every earlier run of this table).
      arr[0] = arr[1] = arr[2] = 0.0
      fn(ctypes.cast(per_arm[name], ctypes.c_void_p))
      res_ph[name].append(tuple(arr))
  print(f"  {'arm':<6}{'score':>9}{'softmax':>9}{'value':>9}{'sum':>9}   us per call")
  for name in ("fp32", "fp16", "ref"):
    med = [st.median(x[i] for x in res_ph[name]) / 1e3 for i in range(3)]
    print(f"  {name:<6}{med[0]:>9.1f}{med[1]:>9.1f}{med[2]:>9.1f}{sum(med):>9.1f}")
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
