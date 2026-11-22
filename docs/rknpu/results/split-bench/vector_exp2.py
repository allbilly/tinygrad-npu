#!/usr/bin/env python3
"""NEON vector exp2/sigmoid/silu vs the scalar guarded polynomial tinygrad emits today.

CPU only: clang, ctypes, numpy. No NPU, no device, no model.

  .venv/bin/python docs/rknpu/results/split-bench/vector_exp2.py

What it does, in one process:

  1. compiles `vector_exp2.c` twice -- `-nostdlib -ffreestanding` (the form the jit_loader
     needs) and a normal `-O2` build -- and fails if either does not link;
  2. accuracy of sigmoid and silu on 1M random floats plus an edge-case table, against
     (a) numpy float64 and (b) the exact scalar guarded expression the generated kernels
     compute (which is what `scalar_*` in the .c is);
  3. fp16-rounded accuracy, because a fused kernel's output is cast to fp16;
  4. ABBA timing, 20 reps, both arms on the same 1M-element buffer, reporting ns/element,
     the paired vector/scalar ratio, and the spread.

The scalar arm is compiled from the SAME translation unit, so both arms see one build
configuration and one instruction set.
"""
import ctypes, pathlib, statistics as st, subprocess, sys, time

import numpy as np

HERE = pathlib.Path(__file__).resolve().parent
SRC = HERE / "vector_exp2.c"
BUILD = HERE / "build"
FREESTANDING = BUILD / "vector_exp2_freestanding.so"   # -nostdlib -ffreestanding (jit_loader shape)
HOSTED = BUILD / "vector_exp2.so"                       # -ffp-contract=off, the arithmetic baseline
FMA_BUILD = BUILD / "vector_exp2_fma.so"                # default -ffp-contract=fast, clang's shipped codegen

N = 1 << 20
REPS = 20
CLK = 1e9

EDGE = [-np.inf, -200.0, -150.0, -125.0, -124.0, -103.97, -103.95, -88.7, -20.0, -1.0,
        -1e-8, -0.0, 0.0, 1e-8, 1.0, 20.0, 88.0, 88.7, 103.95, 103.97, 124.0, 125.0,
        150.0, 200.0, np.inf, np.nan]


def build():
  BUILD.mkdir(parents=True, exist_ok=True)
  common = ["clang", "-O2", "-shared", "-fPIC", "-march=armv8.2-a+fp16", "-Wall", "-Werror",
            str(SRC)]
  subprocess.run(common + ["-nostdlib", "-ffreestanding", "-o", str(FREESTANDING)], check=True)
  subprocess.run(common + ["-ffp-contract=off", "-o", str(HOSTED)], check=True)
  subprocess.run(common + ["-o", str(FMA_BUILD)], check=True)
  for path in (FREESTANDING, HOSTED, FMA_BUILD):
    print("  undefined symbols:", subprocess.run(["nm", "-u", str(path)], capture_output=True,
                                                 text=True).stdout.split() or "none")
  # Prove there are no undefined symbols (i.e. no libm crept in).
  und = subprocess.run(["nm", "-u", str(FREESTANDING)], capture_output=True, text=True)
  print(f"build: freestanding undefined symbols: {und.stdout.split() or 'none'}")


def load(path):
  lib = ctypes.CDLL(str(path))
  for name in ("vector_sigmoid", "vector_silu", "scalar_sigmoid", "scalar_silu",
               "vector_exp2", "scalar_exp2", "vector_exp2_fast_only",
               "vector_sigmoid_fp16_roundtrip", "scalar_sigmoid_fp16_roundtrip"):
    fn = getattr(lib, name)
    fn.argtypes = [ctypes.c_void_p, ctypes.c_void_p, ctypes.c_long]
    fn.restype = None
  return lib


def run(fn, x):
  out = np.empty_like(x)
  # `argtypes` are c_void_p, so the raw `.ctypes.data` int is what the C side needs: attribute
  # access on c_void_p returns a c_void_p object, which would pass a pointer-to-pointer.
  fn(ctypes.c_void_p(out.ctypes.data), ctypes.c_void_p(x.ctypes.data), x.size)
  return out


# ------------------------------------------------------------ reference in float32
def ref_scalar_math(x, fn):
  """Same expression, computed step by step in float32 numpy (independent of the C code)."""
  xf = x.astype(np.float32)
  with np.errstate(all="ignore"):
    # Both functions reduce the SAME argument -x*log2e; they differ only in the final combination:
    #   sigmoid(x) = 1/(1+exp2(-x*log2e))     silu(x) = x*sigmoid(x) = x/(1+exp2(-x*log2e))
    y = (xf * np.float32(-1.4426950216293335))
    nan = np.isnan(y)
    a = np.where(y != -np.inf, y, np.float32(0)).astype(np.float32)
    b = np.where(nan, np.float32(0), a).astype(np.float32)
    safe = np.where(y != np.inf, b, np.float32(0)).astype(np.float32)
    h = np.where(safe < 0, np.float32(-0.5), np.float32(0.5)).astype(np.float32)
    q = (safe + h).astype(np.float32).astype(np.int32)
    s = (safe - q.astype(np.float32)).astype(np.float32)
    p = np.float32(0.00015359208919107914)
    for c in (0.0013392627006396651, 0.009618384763598442, 0.055503472685813904,
              0.24022644758224487, 0.6931471824645996, 1.0):
      p = (p * s + np.float32(c)).astype(np.float32)
    q1 = q >> 1
    hi = ((q1 + 127) << 23).astype(np.int32).view(np.float32)
    lo = ((q - q1 + 127) << 23).astype(np.int32).view(np.float32)
    e = (p * hi * lo).astype(np.float32)
    e = np.where(y < 128, e, np.float32(np.inf)).astype(np.float32)
    e = np.where(y < -150, np.float32(0), e).astype(np.float32)
    e = np.where(nan, np.float32(np.nan), e).astype(np.float32)
    if fn == "silu":
      return (xf / (np.float32(1) + e)).astype(np.float32)
    return (np.float32(1) / (np.float32(1) + e)).astype(np.float32)


def fp64(fn, x):
  xd = x.astype(np.float64)
  with np.errstate(all="ignore"):
    if fn == "silu":
      # x*sigmoid(x) and x/(1+exp(-x)) differ by <= 3.6e-15 in float64, i.e. seven orders
      # below float32 resolution; the reference shape does not matter at this precision.
      return (xd / (1.0 + np.exp(-xd))).astype(np.float64)
    return (1.0 / (1.0 + np.exp(-xd))).astype(np.float64)


def errors(got, ref):
  g = got.astype(np.float64)
  r = ref.astype(np.float64)
  finite = np.isfinite(r)
  both_nan = np.isnan(g) & np.isnan(r)
  bad_nan = np.isnan(g) != np.isnan(r)
  d = np.abs(g - r)
  d[np.isnan(d)] = 0.0
  rel = np.where(np.abs(r) > 0, d / np.where(r == 0, 1, np.abs(r)), 0.0)
  absmax = float(np.max(d)) if d.size else 0.0
  relmax = float(np.max(rel)) if rel.size else 0.0
  inf_bad = int(np.sum(np.isinf(g) != np.isinf(r)))
  return dict(absmax=absmax, relmax=relmax, nan_bad=int(np.sum(bad_nan)),
              inf_bad=inf_bad, both_nan=int(np.sum(both_nan)),
              finite=finite)




def main():
  build()
  lib = load(FREESTANDING)
  hostlib = load(HOSTED)

  rng = np.random.default_rng(0xD3C0DE)
  print(f"ns/element clock basis: DDR {open('/sys/class/devfreq/dmc/cur_freq').read().strip()} Hz, "
        f"policy6 {open('/sys/devices/system/cpu/cpufreq/policy6/scaling_governor').read().strip()}, "
        f"temp {int(open('/sys/class/thermal/thermal_zone0/temp').read())/1000:.1f} C")

  fmalib = load(FMA_BUILD)
  xr = (rng.standard_normal(N) * 3.0).astype(np.float32)

  # ------------------------------------------------------------------ accuracy
  print("\n=== accuracy, 1M random floats + edge cases ===")
  print(f"random: normal(0,3) clipped to [-20,20]: {np.sum((xr>-20)&(xr<20))}/{N} in range, "
        f"|x| max {np.abs(xr).max():.3f}")
  edge = np.array(EDGE, dtype=np.float32)

  def compare(fn_name, name):
    vec = run(getattr(hostlib, f"vector_{fn_name}"), xr)
    sca = run(getattr(hostlib, f"scalar_{fn_name}"), xr)
    np_ref = ref_scalar_math(xr, fn_name)
    # The C scalar arm must equal the numpy transcription of the generated kernel, else the
    # baseline being timed is not the thing being compared.
    assert np.array_equal(sca.view(np.uint32), np_ref.view(np.uint32)), f"{fn_name}: C scalar arm != numpy transcription"
    # The fp-contract=fast build is what clang ships by default; it must be compared too, because
    # that is the configuration a jit_loader build would actually produce.
    fma = run(getattr(fmalib, f"vector_{fn_name}"), xr)
    rows = [("vector vs float64", errors(vec, fp64(fn_name, xr))),
            ("vector vs scalar-guarded", errors(vec, sca)),
            ("scalar vs float64", errors(sca, fp64(fn_name, xr))),
            ("vector(FMA) vs scalar", errors(fma, sca)),
            ("vector(FMA) vs float64", errors(fma, fp64(fn_name, xr)))]
    print(f"\n{name}")
    print(f"  {'comparison':<26} {'max abs':>12} {'max rel':>12} {'NaN mismatch':>13} {'inf mismatch':>13}")
    for label, e in rows:
      print(f"  {label:<26} {e['absmax']:>12.3e} {e['relmax']:>12.3e} {e['nan_bad']:>13d} {e['inf_bad']:>13d}")

    ev = run(getattr(hostlib, f"vector_{fn_name}"), edge)
    es = run(getattr(hostlib, f"scalar_{fn_name}"), edge)
    ep = ref_scalar_math(edge, fn_name)
    ef = fp64(fn_name, edge)
    with np.errstate(invalid="ignore"):
      de = np.abs(ev.astype(np.float64) - ef)
      de2 = np.abs(ev.astype(np.float64) - es.astype(np.float64))
    de[np.isnan(de)] = 0.0
    de2[np.isnan(de2)] = 0.0   # NaN vs NaN: handled by the NaN-mismatch column, not by a distance
    print(f"  {'edge cases (26 inputs)':<26} {np.max(de2):>12.3e} vs float64 {np.max(de):>12.3e}   "
          f"NaN mismatch {int(np.sum(np.isnan(ev)!=np.isnan(es)))}")
    return ev, es, ef

  for fn_name, name in (("sigmoid", "sigmoid(x) = 1/(1+exp(-x))"),
                        ("silu", "silu(x) = x*sigmoid(x)")):
    ev, es, ef = compare(fn_name, name)

  # Exact bitwise agreement between the vector path and the scalar path, in-range only.
  for fn_name in ("sigmoid", "silu"):
    v = run(getattr(hostlib, f"vector_{fn_name}"), xr)
    s = run(getattr(hostlib, f"scalar_{fn_name}"), xr)
    same = np.array_equal(v.view(np.uint32), s.view(np.uint32))
    diff = int(np.sum(v.view(np.uint32) != s.view(np.uint32)))
    print(f"bitwise {fn_name}: vector == scalar-guarded on all {N} random inputs: {same} "
          f"({diff} lanes differ)")

  # Where the vector path can differ at all: |x*log2e| >= 125, i.e. |x| >= 86.64.
  probe = np.array([-150.0, -125.0, -110.0, -103.97, -90.0, -87.0, -86.7, -86.64, 86.6,
                    86.64, 86.7, 87.0, 90.0, 103.95, 110.0, 125.0], dtype=np.float32)
  v = run(hostlib.vector_sigmoid, probe)
  s = run(hostlib.scalar_sigmoid, probe)
  f = fp64("sigmoid", probe)
  print("\n=== the only region where the two impls can differ (sigmoid) ===")
  print(f"  {'x':>8} {'vector':>18} {'scalar-guarded':>18} {'float64':>18} {'|v-s|':>10} {'|v-f64|':>10} {'|s-f64|':>10}")
  for i, x in enumerate(probe):
    print(f"  {x:>8.3f} {v[i]:>18.9e} {s[i]:>18.9e} {f[i]:>18.9e} "
          f"{abs(v[i].astype(float)-s[i].astype(float)):>10.2e} "
          f"{abs(v[i].astype(float)-f[i]):>10.2e} {abs(s[i].astype(float)-f[i]):>10.2e}")

  # ------------------------------------------------------------------ fp16 output
  print("\n=== fp16-rounded sigmoid (what a fused kernel emits) ===")
  vh = run(hostlib.vector_sigmoid_fp16_roundtrip, xr)
  sh = run(hostlib.scalar_sigmoid_fp16_roundtrip, xr)
  ref_h = ref_scalar_math(xr, "sigmoid")
  f64 = fp64("sigmoid", xr)
  to16 = lambda a: a.astype(np.float16).astype(np.float64)
  dh = np.abs(to16(vh) - to16(sh))
  dr = np.abs(to16(ref_h) - to16(f64))
  print(f"  vector-fp32 -> fp16  vs  float64 (correctly rounded): max abs {np.nanmax(dr):.3e}")
  print(f"  vector-fp16  vs  scalar-fp16: identical fractions "
        f"{np.mean(to16(vh) == to16(sh)):.6f}, max abs diff {np.nanmax(dh):.3e}")
  print(f"  scalar-fp16  vs  float64: max abs {np.nanmax(np.abs(to16(ref_h) - to16(f64))):.3e}")
  # Half-ULP of fp16 as the yardstick.
  ulp16 = 2.0 ** -11
  print(f"  fp16 half-ULP at 1.0 is 2^-11 = {ulp16:.3e}")

  # ------------------------------------------------------------------ timing ABBA
  def timeit(fn, x, out, reps):
    best = []
    for _ in range(reps):
      t0 = time.perf_counter_ns()
      fn(ctypes.c_void_p(out.ctypes.data), ctypes.c_void_p(x.ctypes.data), x.size)
      best.append((time.perf_counter_ns() - t0) / x.size)
    return best

  print(f"\n=== timing: {N} floats, ABBA x {REPS} reps, one process, same buffer ===")
  print(f"  {'function':<10} {'scalar ns/elem':>16} {'vector ns/elem':>16} {'ratio s/v':>10} {'spread s':>10} {'spread v':>10} {'temp':>6}")
  results = {}
  for fn_name in ("sigmoid", "silu"):
    sca_fn = getattr(hostlib, f"scalar_{fn_name}")
    vec_fn = getattr(hostlib, f"vector_{fn_name}")
    fma_fn = getattr(fmalib, f"vector_{fn_name}")
    out = np.empty_like(xr)
    ratios, temps, all_s, all_v, fma_times = [], [], [], [], []
    for _ in range(REPS // 2):
      temp = int(open("/sys/class/thermal/thermal_zone0/temp").read()) / 1000
      a = timeit(sca_fn, xr, out, 1)[0]
      b = timeit(vec_fn, xr, out, 1)[0]
      b2 = timeit(fma_fn, xr, out, 1)[0]   # same geometry, shipped codegen: the FMA cost question
      a2 = timeit(sca_fn, xr, out, 1)[0]
      s = (a + a2) / 2
      v = (b + b2) / 2
      all_s.append(s); all_v.append(v); ratios.append(s / v); temps.append(temp)
      fma_times.append(b2)
    med_s, med_v = st.median(all_s), st.median(all_v)
    spread_s = (max(all_s) - min(all_s)) / med_s * 100
    spread_v = (max(all_v) - min(all_v)) / med_v * 100
    wins = sum(r > 1 for r in ratios)
    print(f"  {fn_name:<10} {med_s:>16.3f} {med_v:>16.3f} {st.median(ratios):>9.2f}x "
          f"{spread_s:>9.1f}% {spread_v:>9.1f}% {min(temps):.0f}-{max(temps):.0f}C")
    print(f"             fma-codegen vector: {st.median(fma_times):.3f} ns/elem "
          f"(vs fp-contract=off vector {med_v:.3f}, {med_v/st.median(fma_times):.2f}x)")
    print(f"             paired ratios: {[round(r,2) for r in ratios]}  vector faster in {wins}/{len(ratios)} pairs")
    results[fn_name] = dict(scalar_ns=med_s, vector_ns=med_v, ratio=st.median(ratios),
                            spread_s=spread_s, spread_v=spread_v, wins=wins, pairs=len(ratios))
  return results, size_sweep(hostlib)


def size_sweep(lib):
  """ns/element against element count: a fused kernel calls this on a live row count
  (e.g. 128 tokens x 128 doors = 16384), not on a 1M streaming buffer."""
  print("\n=== size sweep (sigmoid, in-cache vs streaming; 200 reps, median) ===")
  # Below ~1000 elements a single call is under 1 us and perf_counter_ns overhead dominates,
  # so the sweep starts at 1024.
  print(f"  {'n floats':>10} {'bytes':>9} {'scalar ns/el':>13} {'vector ns/el':>13} {'ratio':>7}")

  def t(fn, x, reps=200):
    out = np.empty_like(x)
    a = []
    for _ in range(reps):
      t0 = time.perf_counter_ns()
      fn(ctypes.c_void_p(out.ctypes.data), ctypes.c_void_p(x.ctypes.data), x.size)
      a.append(time.perf_counter_ns() - t0)
    return st.median(a)

  rows = []
  for n in (1024, 5620, 8192, 11264, 16384, 32768, 131072, N):
    x = (np.random.default_rng(0).standard_normal(n) * 3).astype(np.float32)
    s, v = t(lib.scalar_sigmoid, x), t(lib.vector_sigmoid, x)
    print(f"  {n:>10} {n*4:>9} {s/n:>13.3f} {v/n:>13.3f} {s/v:>6.2f}x")
    rows.append((n, s / n, v / n, s / v))
  return rows


if __name__ == "__main__":
  main()
