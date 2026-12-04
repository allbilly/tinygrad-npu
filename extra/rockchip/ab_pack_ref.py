#!/usr/bin/env python3
"""A/B the reference's own pack loop against ours on identical buffers and one part.

The reference's exported C (`kernel-part-4ca4a74697a1.c`) contains its final lowered
`rockchip_int8_gelu_pack`. It is the only place the reference's *loop shape* exists, and our
`loop_batch4` measures ~3.4 ns/element against the reference's reported ~0.9. Before porting
anything, this compiles both and times them on the same blocked planes, serial, one 4096-wide part
of a 128-row block.

  DEV=CPU .venv/bin/python extra/rockchip/ab_pack_ref.py
"""
from __future__ import annotations

import ctypes
import pathlib
import subprocess
import sys
import tempfile
import time

import threading

import numpy as np

HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import fixture_pack_invariants as F  # noqa: E402

REF = HERE.parents[1] / "docs/rknpu/results/ref-gemma4-schedule/c/kernel-part-4ca4a74697a1.c"
ROWS, DEP, HALF, PW = 128, 4096, 6144, 4096
REPS = 7


def build_ref(d: pathlib.Path) -> ctypes.CDLL:
  src = REF.read_text()
  # The exported entry dispatches `pool_part` through an absolute address baked for the reference
  # process. Replace it with the serial `part` over all rows: same arithmetic, no pool.
  marker = "Work work={out,raw,sa,sw,scales,*active};void *args[4]={&work,0,0,0};"
  start = src.index(marker)
  end = src.index("__builtin_trap();", src.index("pool_part,args,0)", start)) + len("__builtin_trap();")
  src = src[:start] + "part(out,raw,sa,sw,scales,*active,0,*active);" + src[end:]
  c, so = d / "ref_pack.c", d / "ref_pack.so"
  c.write_text(src)
  r = subprocess.run(["clang", "-O3", "-march=armv8.2-a", "-shared", "-fPIC", str(c), "-o", str(so)],
                     capture_output=True, text=True)
  if r.returncode != 0:
    raise SystemExit("reference pack build failed:\n" + r.stderr[-3000:])
  lib = ctypes.CDLL(str(so))
  fn = lib.rockchip_int8_gelu_pack
  fn.restype = None
  fn.argtypes = [ctypes.c_void_p, ctypes.c_void_p, ctypes.c_void_p, ctypes.c_void_p,
                 ctypes.c_void_p, ctypes.c_void_p, ctypes.c_void_p]
  return lib


def build_ours(d: pathlib.Path) -> tuple[ctypes.CDLL, str]:
  # separate=True: the wide geometry's two planes, so `ucol=0` and each plane is HALF wide.
  src, name = F.build(ROWS, DEP, True, 0, DEP, 0, dump=False)
  c, so = d / "our_pack.c", d / "our_pack.so"
  c.write_text(src)
  r = subprocess.run(["clang", "-O3", "-march=armv8.2-a", "-shared", "-fPIC", str(c), "-o", str(so)],
                     capture_output=True, text=True)
  if r.returncode != 0:
    raise SystemExit("our pack build failed:\n" + r.stderr[-3000:])
  lib = ctypes.CDLL(str(so))
  fn = getattr(lib, name)
  fn.restype = None
  fn.argtypes = [ctypes.POINTER(ctypes.c_void_p)]
  lib.fix_set_dump.argtypes = [ctypes.POINTER(ctypes.c_float)]
  return lib, name


def blocked(rng, cols: int) -> np.ndarray:
  """`(col/pw)*pw*rows + (col%pw)/4*rows*4 + row*4 + col%4` for one 4096-wide part."""
  out = rng.integers(-127, 128, size=(cols // 4, ROWS, 4), dtype=np.int32)
  return out.reshape(-1)


def dispatch_kernel(d: pathlib.Path, pool: int):
  """The pack under the real `rkq_dispatch` pool: four row bands, one dispatch, as in the model."""
  from kernels.cpu import ffn_pack_native as FP
  loop = FP.loop_batch4(ROWS, DEP, 0, HALF, PW, True, True, lo="lo", hi="hi", dump=False)
  src = ("static float *g_fix_vals = 0;\n#define PACK_VALS_DUMP g_fix_vals\n"
         + FP.helpers() + FP.plane_helpers(ROWS, PW, True, True, HALF) + f"""
typedef void rkq_fn_t(void**,int,int);
typedef int rkq_dispatch_t(rkq_fn_t*,void**,int);
static void band(void **ctx, int unused, int group) {{
  (void)unused;
  unsigned char *base = (unsigned char *)ctx[0];
  float *hdr = (float *)base;
  signed char *codes = (signed char *)(base + 512);
  const int *gate = (const int *)ctx[1];
  const int *up = (const int *)ctx[2];
  const float *gw = (const float *)ctx[3];
  const float *uw = (const float *)ctx[4];
  const float *gs = (const float *)ctx[5];
  const float *us = gs;
  int lo = {ROWS} * group / 4, hi = {ROWS} * (group + 1) / 4;
  {loop}
}}
void run_pool(void **ctx) {{
  volatile unsigned long pt[2];
  pt[0] = {pool}ULL >> 32; pt[1] = {pool}ULL & 0xFFFFFFFFUL;
  rkq_dispatch_t *fp = (rkq_dispatch_t *)((pt[0] << 32) | pt[1]);
  if (fp(band, ctx, 4) != 0) __builtin_trap();
}}
""")
  c, so = d / "disp.c", d / "disp.so"
  c.write_text(src)
  r = subprocess.run(["clang", "-O3", "-march=armv8.2-a", "-shared", "-fPIC", str(c), "-o", str(so)],
                     capture_output=True, text=True)
  if r.returncode != 0:
    raise SystemExit("dispatch build failed:\n" + r.stderr[-3000:])
  lib = ctypes.CDLL(str(so))
  lib.run_pool.argtypes = [ctypes.POINTER(ctypes.c_void_p)]
  lib.run_pool.restype = None
  return lib


def time_it(fn, reps: int = REPS) -> float:
  fn()
  best = float("inf")
  for _ in range(reps):
    t = time.perf_counter()
    fn()
    best = min(best, (time.perf_counter() - t) * 1e3)
  return best


def main() -> int:
  only = sys.argv[1] if len(sys.argv) > 1 else "both"
  rng = np.random.default_rng(7)
  d = pathlib.Path(tempfile.mkdtemp(prefix="abpack-"))
  ref = build_ref(d)
  ours, ours_name = build_ours(d)

  # Reference planes: 12288 wide each, one part of 4096 used by this call.
  gate = blocked(rng, 12288)
  up = blocked(rng, 12288)
  sw = rng.uniform(4e-4, 5e-3, 24576).astype(np.float32)
  sa = rng.uniform(0.03, 0.06, ROWS).astype(np.float32)
  active = ctypes.c_int(ROWS)
  ref_out = np.zeros(4 << 20, dtype=np.uint8)
  ref_scales = np.zeros(8192, dtype=np.float32)

  # Ours reads gate/up as separate `HALF`-wide bases through `pk_plane` with pw=4096; the fixture's
  # builder bakes PW=4096 and `separate`, so the same blocked planes are valid for both.
  our_out = np.zeros(512 + ROWS * DEP, dtype=np.uint8)
  vals = np.zeros(ROWS * DEP + ROWS, dtype=np.float32)
  ours.fix_set_dump(vals.ctypes.data_as(ctypes.POINTER(ctypes.c_float)))
  our_args = (ctypes.c_void_p * 6)(our_out.ctypes.data, gate.ctypes.data, up.ctypes.data,
                                   sw.ctypes.data, sw.ctypes.data, sa.ctypes.data)
  our_fn = getattr(ours, ours_name)

  ref_ms = our_ms = float("nan")
  if only in ("both", "ref"):
    print("calling reference", flush=True)
    ref_ms = time_it(lambda: ref.rockchip_int8_gelu_pack(
        ref_out.ctypes.data, gate.ctypes.data, up.ctypes.data, sa.ctypes.data, sw.ctypes.data,
        ctypes.byref(active), ref_scales.ctypes.data))
    print("reference ok", flush=True)
  if only in ("both", "ours", "pool"):
    print("calling ours", flush=True)
    our_ms = time_it(lambda: our_fn(our_args))
    print("ours ok", flush=True)
  if only == "disp":
    import thread_split; thread_split.install()   # registers rkpool, else `_pool_addr()` is None
    from kernels.npu import npu_linear as NL
    pool = NL._pool_addr()
    print("pool_addr", pool, flush=True)
    lib = dispatch_kernel(d, pool)
    ctx = (ctypes.c_void_p * 6)(our_out.ctypes.data, gate.ctypes.data, up.ctypes.data,
                                sw.ctypes.data, sw.ctypes.data, sa.ctypes.data)
    ms = time_it(lambda: lib.run_pool(ctx))
    print(f"pooled 4 bands (rkq_dispatch): {ms:7.3f} ms   {ms * 1e6 / (ROWS * DEP):5.2f} ns/element")
    return 0
  if only == "pool":
    fns = pool_kernels(d)
    # Each band indexes its own rows via `r0`, so all four share one output base.
    bars = [(ctypes.c_void_p * 6)(our_out.ctypes.data, gate.ctypes.data, up.ctypes.data,
                                  sw.ctypes.data, sw.ctypes.data, sa.ctypes.data)
            for _ in (0, 1, 2, 3)]

    def run():
      th = [threading.Thread(target=fn, args=(bar,)) for fn, bar in zip(fns, bars)]
      [t.start() for t in th]; [t.join() for t in th]
    run()
    best = min((lambda t0: (run(), (time.perf_counter() - t0) * 1e3)[1])(time.perf_counter())
               for _ in range(REPS))
    print(f"pooled 4 bands: {best:7.3f} ms   {best * 1e6 / (ROWS * DEP):5.2f} ns/element")
    return 0
  if only in ("both", "ours", "pool"):
    print("calling ours", flush=True)
    our_ms = time_it(lambda: our_fn(our_args))
    print("ours ok", flush=True)
  elems = ROWS * DEP
  print(f"part 128x{DEP} = {elems} elements, best of {REPS}, serial, one 4096-wide part")
  print(f"reference loop : {ref_ms:7.3f} ms   {ref_ms * 1e6 / elems:5.2f} ns/element")
  print(f"our loop_batch4: {our_ms:7.3f} ms   {our_ms * 1e6 / elems:5.2f} ns/element")
  print(f"ratio ours/ref : {our_ms / ref_ms:.2f}x")
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
