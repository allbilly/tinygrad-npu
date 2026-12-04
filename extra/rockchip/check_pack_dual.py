#!/usr/bin/env python3
"""Gate for the one-dispatch dual pack: two down groups written by ONE scan, byte-for-byte equal.

The narrow FFN block's down groups are `[0,4096)` and `[4096,6144)` of the 6144-wide activation.
Today each group's plan runs its own pooled pack, i.e. two `rkq_dispatch` calls and two payloads.
`ffn_pack_native.loop_dual` writes both payloads in one scan. This compiles the emitted source and
compares it against the two single-group `loop_batch4` builds the model ships, on the model's own
geometry and SDK plane layout:

  * both payloads' headers (one fp32 scale per row per group) must be byte-identical;
  * all 128*4096 + 128*2048 code bytes must be byte-identical;
  * a negative control (group 1 built one column group early) must DIFFER, or the comparison is dead.

Then it times the shipped pair (two dispatches, back to back) against the dual (one dispatch) under
the real pool, which is the only quantity that can justify the rewrite:

  DEV=CPU .venv/bin/python extra/rockchip/check_pack_dual.py
"""
from __future__ import annotations

import ctypes
import pathlib
import subprocess
import sys
import tempfile
import time

import numpy as np

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
from kernels.cpu import ffn_pack_native as FP  # noqa: E402

ROWS, HALF, PW = 128, 6144, 4096
G0, G1 = (0, 4096), (4096, 2048)     # the narrow gemma4 down groups, contiguous, 4096 + 2048
HEADER = (ROWS * 4 + 63) // 64 * 64
REPS = 40
BLOCKED = True
P0BYTES = HEADER + ROWS * G0[1]
P1BYTES = HEADER + ROWS * G1[1]

_HDRS = f"""  float *hdr0 = (float *)ctx[0];
  signed char *codes0 = (signed char *)((unsigned char *)ctx[0] + {HEADER});
  float *hdr1 = (float *)ctx[1];
  signed char *codes1 = (signed char *)((unsigned char *)ctx[1] + {HEADER});
  const int *gate = (const int *)ctx[2];
  const int *up = (const int *)ctx[3];
  const float *gw = (const float *)ctx[4];
  const float *uw = (const float *)ctx[5];
  const float *gs = (const float *)ctx[6];
  const float *us = gs;"""


def plane_buf(rng: np.random.Generator) -> np.ndarray:
  """12288-wide int32 plane in the SDK `[colgroup][row][4]` order (`pk_plane`'s own index)."""
  return rng.integers(-127, 128, size=(12288 // 4, ROWS, 4), dtype=np.int32).reshape(-1)


def compile_so(d: pathlib.Path, stem: str, src: str) -> ctypes.CDLL:
  c, so = d / f"{stem}.c", d / f"{stem}.so"
  c.write_text(src)
  r = subprocess.run(["clang", "-O3", "-march=armv8.2-a", "-shared", "-fPIC", str(c), "-o", str(so)],
                     capture_output=True, text=True)
  if r.returncode != 0:
    raise SystemExit(f"{stem} build failed:\n" + r.stderr[-3000:])
  return ctypes.CDLL(str(so))


def build_single(d: pathlib.Path, stem: str, k0: int, dep: int) -> ctypes.CDLL:
  """The shipped form for one group: its own payload, its own `dep`-wide row stride."""
  src = FP.helpers() + FP.plane_helpers(ROWS, PW, BLOCKED, False, HALF) + f"""
void run(void **ctx) {{
{_HDRS}
  (void)hdr1; (void)codes1;
  float *hdr = hdr0; signed char *codes = codes0;
  {FP.loop_batch4(ROWS, dep, k0, HALF, PW, BLOCKED, False)}
}}
"""
  lib = compile_so(d, stem, src)
  lib.run.restype = None
  lib.run.argtypes = [ctypes.POINTER(ctypes.c_void_p)]
  return lib


def build_dual_serial(d: pathlib.Path, stem: str) -> ctypes.CDLL:
  src = FP.helpers() + FP.plane_helpers(ROWS, PW, BLOCKED, False, HALF) + f"""
void run(void **ctx) {{
{_HDRS}
  {FP.loop_dual(ROWS, G0[0], G0[1], G1[1], HALF, PW, BLOCKED, False)}
}}
"""
  lib = compile_so(d, stem, src)
  lib.run.restype = None
  lib.run.argtypes = [ctypes.POINTER(ctypes.c_void_p)]
  return lib


def build_pool(d: pathlib.Path, stem: str, pool: int, dual: bool, k0: int = 0,
               dep: int = G0[1]) -> ctypes.CDLL:
  """One dispatch over four row bands, with either one group's pack or the dual pack inside."""
  body = (FP.loop_dual(ROWS, G0[0], G0[1], G1[1], HALF, PW, BLOCKED, False, lo="lo", hi="hi")
          if dual else
          FP.loop_batch4(ROWS, dep, k0, HALF, PW, BLOCKED, False, lo="lo", hi="hi"))
  src = FP.helpers() + FP.plane_helpers(ROWS, PW, BLOCKED, False, HALF) + f"""
typedef void rkq_fn_t(void**,int,int);
typedef int rkq_dispatch_t(rkq_fn_t*,void**,int);
static void band(void **ctx, int unused, int group) {{
  (void)unused;
{_HDRS}
  int lo = {ROWS} * group / 4, hi = {ROWS} * (group + 1) / 4;
  (void)lo; (void)hi;
  float *hdr = hdr0; signed char *codes = codes0;
  {body}
}}
void run(void **ctx) {{
  void *c[7];
  for (int i = 0; i < 7; i++) c[i] = ctx[i];
  volatile unsigned long pt[2];
  pt[0] = {pool}ULL >> 32; pt[1] = {pool}ULL & 0xFFFFFFFFUL;
  rkq_dispatch_t *fp = (rkq_dispatch_t *)((pt[0] << 32) | pt[1]);
  if (fp(band, c, 4) != 0) __builtin_trap();
}}
"""
  lib = compile_so(d, stem, src)
  lib.run.restype = None
  lib.run.argtypes = [ctypes.POINTER(ctypes.c_void_p)]
  return lib


def time_ms(fn, reps: int = REPS) -> float:
  fn()
  best = float("inf")
  for _ in range(reps):
    t = time.perf_counter()
    fn()
    best = min(best, (time.perf_counter() - t) * 1e3)
  return best


def main() -> int:
  rng = np.random.default_rng(11)
  d = pathlib.Path(tempfile.mkdtemp(prefix="pkdual-"))
  gate, up = plane_buf(rng), plane_buf(rng)
  gw = rng.uniform(4e-4, 5e-3, 12288).astype(np.float32)
  gs = rng.uniform(0.8, 1.6, ROWS).astype(np.float32)

  p0, p1 = np.zeros(P0BYTES, np.uint8), np.zeros(P1BYTES, np.uint8)
  q0, q1 = np.zeros(P0BYTES, np.uint8), np.zeros(P1BYTES, np.uint8)
  q1_bad = np.zeros(P1BYTES, np.uint8)
  buf = lambda a, b: (ctypes.c_void_p * 7)(a.ctypes.data, b.ctypes.data, gate.ctypes.data,
                                           up.ctypes.data, gw.ctypes.data, gw.ctypes.data,
                                           gs.ctypes.data)

  print(f"geometry rows={ROWS} half={HALF} pw={PW} blocked={BLOCKED} "
        f"groups {G0} + {G1} header={HEADER}", flush=True)

  g0 = build_single(d, "single_g0", *G0)
  g1 = build_single(d, "single_g1", *G1)
  g0.run(buf(q0, q0))
  g1.run(buf(q1, q1))

  dual = build_dual_serial(d, "dual")
  dual.run(buf(p0, p1))

  ok0 = p0.tobytes() == q0.tobytes()
  ok1 = p1.tobytes() == q1.tobytes()
  h0, h1 = q0[:HEADER].view(np.float32), q1[:HEADER].view(np.float32)
  print(f"group 0 payload {P0BYTES} B: headers+{ROWS*G0[1]} codes identical = {ok0}", flush=True)
  print(f"group 1 payload {P1BYTES} B: headers+{ROWS*G1[1]} codes identical = {ok1}", flush=True)
  print(f"bytes differing: group 0 {int((p0 != q0).sum())}/{P0BYTES}  "
        f"group 1 {int((p1 != q1).sum())}/{P1BYTES}", flush=True)
  print(f"scales group 0 [{h0.min():.6g},{h0.max():.6g}]  "
        f"group 1 [{h1.min():.6g},{h1.max():.6g}]", flush=True)

  # A group-1 pack over a window one column group early: same emitter, wrong boundary.
  bad = build_single(d, "single_g1_bad", G1[0] - 4, G1[1])
  bad.run(buf(q1_bad, q1_bad))
  control = q1_bad.tobytes() != p1.tobytes()
  print(f"negative control (group 1 window shifted by -4 columns) differs = {control}", flush=True)

  verdict = ok0 and ok1 and control
  print("VERDICT:", "BITWISE" if verdict else "MISMATCH", flush=True)
  if not verdict:
    return 1

  # Pooled: the shipped pair is TWO dispatches; the dual is ONE. Same buffers, same 4-band split.
  import thread_split  # noqa: E402  registers rkpool, else `_pool_addr()` is None
  thread_split.install()
  from kernels.npu import npu_linear as NL  # noqa: E402
  pool = NL._pool_addr()
  if pool is None:
    print("pool unavailable: no `rkq_dispatch` number", flush=True)
    return 1
  poolg0 = build_pool(d, "pool_g0", pool, False, *G0)
  poolg1 = build_pool(d, "pool_g1", pool, False, *G1)
  poold = build_pool(d, "pool_dual", pool, True)
  r0, r1 = np.zeros(P0BYTES, np.uint8), np.zeros(P1BYTES, np.uint8)
  d0, d1 = np.zeros(P0BYTES, np.uint8), np.zeros(P1BYTES, np.uint8)
  pa, pb = buf(q0, q1), buf(p0, p1)
  poolg0.run(buf(r0, r0)); poolg1.run(buf(r1, r1))
  poold.run(buf(d0, d1))
  print(f"pooled group 0 == serial = {r0.tobytes() == q0.tobytes()}  "
        f"pooled group 1 == serial = {r1.tobytes() == q1.tobytes()}", flush=True)
  print(f"pooled dual == serial dual = {d0.tobytes() == p0.tobytes() and d1.tobytes() == p1.tobytes()}",
        flush=True)
  ms_g0 = time_ms(lambda: poolg0.run(pa))
  ms_g1 = time_ms(lambda: poolg1.run(pa))
  ms_dual = time_ms(lambda: poold.run(pb))
  elems = ROWS * (G0[1] + G1[1])
  print(f"pooled, 4 bands, best of {REPS}, one block = {elems} elements:", flush=True)
  print(f"  group 0 alone  {ms_g0:7.3f} ms  {ms_g0 * 1e6 / (ROWS * G0[1]):5.2f} ns/element", flush=True)
  print(f"  group 1 alone  {ms_g1:7.3f} ms  {ms_g1 * 1e6 / (ROWS * G1[1]):5.2f} ns/element", flush=True)
  print(f"  shipped pair   {ms_g0 + ms_g1:7.3f} ms  (two dispatches)", flush=True)
  print(f"  dual           {ms_dual:7.3f} ms  {ms_dual * 1e6 / elems:5.2f} ns/element "
        f"(one dispatch)", flush=True)
  print(f"  dual vs shipped pair {ms_dual / (ms_g0 + ms_g1):.4f}x  "
        f"({ms_dual - (ms_g0 + ms_g1):+.3f} ms per block)", flush=True)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
