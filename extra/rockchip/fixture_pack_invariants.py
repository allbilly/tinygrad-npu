#!/usr/bin/env python3
"""Phase 3, gate 1: a pack fixture whose payload satisfies its own two invariants.

Ten instruments died because the payload read and the values compared did not come from the same
execution. This fixture removes that whole class of error: it compiles the pack kernel standalone
with the `vals` dump wired to a **global pointer it owns**, runs it once, and then requires - on the
same run's buffers - both invariants a correct pack must satisfy:

  (a) scale[r] == max_c |vals[r][c]| / 127                     for every row
  (b) codes[r][c] == clip(rint(vals[r][c] / scale[r]), -127, 127)  for every column

If either fails the fixture is wrong (or the kernel is); the check prints the first offending row and
column so the difference is a number, not a story.

  .venv/bin/python extra/rockchip/fixture_pack_invariants.py [rows] [dep]
"""
from __future__ import annotations

import ctypes
import pathlib
import subprocess
import sys
import tempfile

import numpy as np

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
from kernels.cpu import ffn_pack_native as FP  # noqa: E402

HALF, PW = 6144, 4096


def build(rows: int, dep: int, separate: bool, wf: int, scan: int, tile_rows: int = 0,
          hdr_off: int = 0, codes_off: int = 0, dump: bool = True,
          lo: str = "0", hi: str | None = None) -> tuple[str, str]:
  header = (rows * 4 + 63) // 64 * 64
  name = FP._name(rows, dep, 0, HALF, PW, True, separate) + f"_w{wf}_{scan}_{tile_rows}_{lo}_{hi}"
  # Assemble the kernel here so `dump=True` reaches `loop_batch4`; `_body` does not forward it.
  src = ("static float *g_fix_vals = 0;\n#define PACK_VALS_DUMP g_fix_vals\n"
         + FP.helpers()
         + FP.plane_helpers(rows, PW, True, separate, HALF)
         + f"""
void {name}(void **args) {{
  unsigned char *base = (unsigned char *)args[0];
  float *hdr = (float *)(base + {hdr_off});
  signed char *codes = (signed char *)(base + {codes_off if codes_off else header});
  const int *gate = (const int *)args[1];
  const int *up = (const int *)args[2];
  const float *gw = (const float *)args[3];
  const float *uw = (const float *)args[4];
  const float *gs = (const float *)args[5];
  const float *us = gs;
""" + FP.loop_batch4(rows, dep, 0, HALF, PW, True, separate, write_from=wf, scan_depth=scan,
                             tile_rows=tile_rows, dump=True) + """
}
void fix_set_dump(float *p) { g_fix_vals = p; }
""")
  return src, name


def check_groups(rows: int, dep: int, groups: int) -> int:
  """One payload shared by `groups` calls: scales at g*512, codes at groups*512 + g*rows*dep.

  Each call still scans the full depth, so this tests the *layout contract* the model needs (one
  buffer, per-group offsets) before any wiring; it does not yet save the re-scan.
  """
  header = (rows * 4 + 63) // 64 * 64
  codes_base = groups * header
  payload = np.zeros(codes_base + groups * rows * dep, dtype=np.uint8)
  ok = True
  for g in range(groups):
    src_g, name_g = build(rows, dep, True, 0, 12288, hdr_off=g * header,
                          codes_off=codes_base + g * rows * dep)
    d = pathlib.Path(tempfile.mkdtemp(prefix=f"pk{g}-")); c, so = d / "k.c", d / "k.so"
    c.write_text(src_g)
    r = subprocess.run(["clang", "-O3", "-march=armv8.2-a", "-shared", "-fPIC", str(c), "-o", str(so)],
                       capture_output=True, text=True)
    if r.returncode != 0:
      print(f"group {g}: clang failed {r.stderr[-300:]}"); return 1
    lib = ctypes.CDLL(str(so)); fn = getattr(lib, name_g)
    fn.restype = None; fn.argtypes = [ctypes.POINTER(ctypes.c_void_p)]
    lib.fix_set_dump.argtypes = [ctypes.POINTER(ctypes.c_float)]
    rng = np.random.default_rng(23 + g)
    plane = rng.integers(-127, 128, size=(max(12288, dep) * rows,), dtype=np.int32)
    # The scan window is `scan` columns wide, so `gw`/`uw` must cover it, not just `dep`.
    gw = rng.uniform(4e-4, 5e-3, max(12288, dep)).astype(np.float32)
    gs = rng.uniform(0.8, 1.6, rows).astype(np.float32)
    vals = np.zeros(rows * max(12288, dep) + rows, dtype=np.float32)   # + dump_scale[rows]
    lib.fix_set_dump(vals.ctypes.data_as(ctypes.POINTER(ctypes.c_float)))
    args = (ctypes.c_void_p * 6)(payload.ctypes.data, plane.ctypes.data, plane.ctypes.data,
                                 gw.ctypes.data, gw.ctypes.data, gs.ctypes.data)
    fn(args)
    scales = payload[g * header:g * header + rows * 4].view(np.float32)
    codes = payload[codes_base + g * rows * dep:codes_base + (g + 1) * rows * dep].reshape(rows, dep).astype(np.int8)
    scan_ = max(12288, dep)
    vfull = vals[:rows * scan_].reshape(rows, scan_)
    v = vfull[:, :dep]          # the columns this group wrote (wf=0)
    vmax = np.abs(vfull).max(axis=1) / 127.0   # the scale's own window is the full scan
    # `m / 127.0f` in C vs float64 division here: allow the 1-ulp difference, same test as main().
    rel = np.abs(scales - vmax) / np.maximum(vmax, 1e-30)
    a_ok = bool((rel <= 1e-6).all())
    if not a_ok:
      bad = np.argmax(rel)
      print(f"  scale mismatch row {bad}: kernel {scales[bad]!r} expected {vmax[bad]!r} rel {rel[bad]:.3g}")
    q = np.clip(np.rint(v / scales[:, None]), -127, 127).astype(np.int8)
    b_ok = bool(np.array_equal(q, codes))
    print(f"group {g}: (a) {a_ok}  (b) {b_ok}")
    ok &= a_ok and b_ok
  print("THREE-GROUP SHARED PAYLOAD:", "PASS" if ok else "FAIL")
  return 0 if ok else 1


def main(argv: list[str]) -> int:
  rows = int(argv[1]) if len(argv) > 1 else 128
  dep = int(argv[2]) if len(argv) > 2 else 4096
  separate = (argv[3] == "sep") if len(argv) > 3 else False
  wf = int(argv[4]) if len(argv) > 4 else 0
  scan = int(argv[5]) if len(argv) > 5 else dep
  tile_rows = int(argv[6]) if len(argv) > 6 else 0
  src, name = build(rows, dep, separate, wf, scan, tile_rows)
  d = pathlib.Path(tempfile.mkdtemp(prefix="packfix-"))
  c, so = d / "k.c", d / "k.so"
  c.write_text(src)
  r = subprocess.run(["clang", "-O3", "-march=armv8.2-a", "-shared", "-fPIC", str(c), "-o", str(so)],
                     capture_output=True, text=True)
  if r.returncode != 0:
    raise SystemExit(r.stderr[-2000:])
  lib = ctypes.CDLL(str(so))
  fn = getattr(lib, name)
  fn.restype = None
  fn.argtypes = [ctypes.POINTER(ctypes.c_void_p)]
  lib.fix_set_dump.argtypes = [ctypes.POINTER(ctypes.c_float)]

  rng = np.random.default_rng(23)
  # Model-like magnitudes: `gs` ~ 1, weight scales ~ 1e-3, raw int32 products up to ~1e4, which is
  # what makes `|z| > 125` reachable.
  ncols = max(PW * 3, scan + (0 if separate else HALF), scan)
  plane = rng.integers(-127, 128, size=(ncols * rows,), dtype=np.int32)
  gw = rng.uniform(4e-4, 5e-3, HALF * 2).astype(np.float32)
  gs = rng.uniform(0.8, 1.6, rows).astype(np.float32)
  header = (rows * 4 + 63) // 64 * 64
  # Tiled layout needs room for one scale block per row tile ahead of that tile's codes.
  n_tiles = (rows + tile_rows - 1) // tile_rows if tile_rows else 1
  payload = np.zeros(header + rows * dep + (n_tiles * (tile_rows * 4 if tile_rows else 0)), dtype=np.uint8)
  vals = np.zeros(rows * scan + rows, dtype=np.float32)   # + dump_scale[rows]
  keep = (plane, gw, gs, payload, vals)

  lib.fix_set_dump(vals.ctypes.data_as(ctypes.POINTER(ctypes.c_float)))
  args = (ctypes.c_void_p * 6)(payload.ctypes.data, plane.ctypes.data, plane.ctypes.data,
                               gw.ctypes.data, gw.ctypes.data, gs.ctypes.data)
  fn(args)

  if tile_rows:
    # reference layout: tile t at codes_base + t*(tile_rows*4 + tile_rows*dep)
    block = tile_rows * 4
    base = header
    scales = np.zeros(rows, dtype=np.float32)
    codes = np.zeros((rows, dep), dtype=np.int8)
    for t in range(n_tiles):
      off = base + t * (block + tile_rows * dep)
      n = min(tile_rows, rows - t * tile_rows)
      scales[t * tile_rows:t * tile_rows + n] = np.frombuffer(payload[off:off + n * 4].tobytes(), dtype=np.float32)
      codes[t * tile_rows:t * tile_rows + n] = np.frombuffer(
          payload[off + block:off + block + n * dep].tobytes(), dtype=np.int8).reshape(n, dep)
  else:
    scales = payload[:header].view(np.float32)[:rows]
    codes = payload[header:].reshape(rows, dep).astype(np.int8)
  v = vals[:rows * scan].reshape(rows, scan)   # the tail is the per-row scale dump
  vmax = np.abs(v).max(axis=1) / 127.0          # over the whole SCAN window
  vwin = v[:, wf:wf + dep]                       # the columns this group wrote
  a_bad = np.where(np.abs(scales - vmax) > 1e-6 * np.maximum(vmax, 1e-30))[0]
  q = np.clip(np.rint(vwin / scales[:, None]), -127, 127).astype(np.int8)
  b_bad = np.argwhere(q != codes)

  print(f"geometry rows={rows} dep={dep} half={HALF} pw={PW} separate={separate} write_from={wf} scan={scan}")
  print(f"(a) scale == max|vals|/127 : {rows - len(a_bad)}/{rows} rows"
        + ("" if not len(a_bad) else f"   first bad row {a_bad[0]}: scale {scales[a_bad[0]]:.6g} max/127 {vmax[a_bad[0]]:.6g}"))
  print(f"(b) codes == rint(vals/scale): {codes.size - len(b_bad)}/{codes.size} elements"
        + ("" if not len(b_bad) else f"   first bad (r,c)={tuple(int(x) for x in b_bad[0])}: "
           f"code {codes[tuple(b_bad[0])]} expected {q[tuple(b_bad[0])]} vals {v[tuple(b_bad[0])]:.6g} scale {scales[b_bad[0][0]]:.6g}"))
  ok = not len(a_bad) and not len(b_bad)
  print("GATE 1:", "PASS - the fixture satisfies both invariants" if ok else "FAIL - fixture/kernel inconsistent")
  return 0 if ok else 1


if __name__ == "__main__":
  raise SystemExit(main(sys.argv))
