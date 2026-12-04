#!/usr/bin/env python3
"""Bitwise and timing gate for the three pack loops, through the real emitted source.

The earlier pack benchmarks were standalone C files that read ~10x slower per element than the same
kernel costs in the model, so their ratios were quoted and their absolutes were not. This compiles
the *same source the model compiles* (`_body`, the kernel `npu_linear` inlines) and runs all three
loops on the real geometry and the real SDK plane layout, so a win here is a win in the same code.

Gate: `band` and `batch4` must be **bitwise identical** to `onepass` in both codes and scales. They
change only the order the same values are computed in. Then report per-loop time, and the ratio
against `onepass`, which is what the model pays today.

  .venv/bin/python extra/rockchip/check_ffn_pack_batch4.py [rows] [dep] [k0]
"""
from __future__ import annotations

import ctypes
import os
import pathlib
import subprocess
import sys
import tempfile
import time

import numpy as np

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
from kernels.cpu import ffn_pack_native as FP  # noqa: E402

ROWS, DEP, HALF, PW = 128, 4096, 12288, 4096
#: `BLOCKED=0` lays the planes out row-major instead of the SDK `[colgroup][row][4]`. The pack must
#: read the SDK layout, so this is a diagnostic only: it prices the gather by removing it, which is
#: what decides whether the arithmetic or the addressing is the cost.
BLOCKED = os.environ.get("BLOCKED", "1") != "0"
K0 = 4096
REPS = 40


def blocked(x: np.ndarray, dep: int) -> np.ndarray:
  if not BLOCKED:
    return x.reshape(-1).copy()
  """SDK int32 plane: `[colgroup][row][4]`, which is what the NPU writes."""
  flat = np.zeros(dep * x.shape[0], dtype=np.int32)
  for c in range(0, dep, 4):
    flat[(c // 4) * x.shape[0] * 4:(c // 4) * x.shape[0] * 4 + x.shape[0] * 4] = x[:, c:c + 4].reshape(-1)
  return flat


def build(kind: str, rows: int, dep: int, k0: int, a_gate: int, a_up: int) -> ctypes.CDLL:
  name = FP._name(rows, dep, k0, HALF, PW, BLOCKED, True)
  src = FP._body(rows, dep, k0, HALF, PW, BLOCKED, True, a_gate, a_up, loop_kind=kind)
  d = pathlib.Path(tempfile.mkdtemp(prefix=f"pack-{kind}-"))
  c = d / "k.c"
  c.write_text(src)
  so = d / "k.so"
  r = subprocess.run(["clang", "-O3", "-march=armv8.2-a", "-shared", "-fPIC", str(c), "-o", str(so)],
                     capture_output=True, text=True)
  if r.returncode != 0:
    raise SystemExit(f"{kind}: clang failed\n{r.stderr[-2000:]}")
  lib = ctypes.CDLL(str(so))
  fn = getattr(lib, name)
  fn.restype = None
  fn.argtypes = [ctypes.POINTER(ctypes.c_void_p)]
  return fn


def main() -> int:
  rows = int(sys.argv[1]) if len(sys.argv) > 1 else ROWS
  dep = int(sys.argv[2]) if len(sys.argv) > 2 else DEP
  k0 = int(sys.argv[3]) if len(sys.argv) > 3 else K0
  rng = np.random.default_rng(7)
  half = max(HALF, k0 + dep)
  g = rng.integers(-127, 128, size=(rows, half)).astype(np.int32)
  u = rng.integers(-127, 128, size=(rows, half)).astype(np.int32)
  gw = rng.uniform(0.5, 1.5, half).astype(np.float32)
  uw = rng.uniform(0.5, 1.5, half).astype(np.float32)
  gs = rng.uniform(0.0005, 0.02, rows).astype(np.float32)
  us = rng.uniform(0.0005, 0.02, rows).astype(np.float32)

  # The pack reads the planes at the SDK positions, so the buffer is the whole `half` plane.
  gate = blocked(g, half)
  up = blocked(u, half)
  header = (rows * 4 + 63) // 64 * 64
  outs = {k: np.zeros(header + rows * dep, dtype=np.uint8) for k in ("onepass", "band", "batch4")}
  keep = (gate, up, gw, uw, gs, us, outs)  # ctypes args must outlive the call

  fns = {k: build(k, rows, dep, k0, gs.ctypes.data, us.ctypes.data) for k in outs}

  def run(kind: str) -> None:
    args = (ctypes.c_void_p * 5)(outs[kind].ctypes.data, gate.ctypes.data, up.ctypes.data,
                                 gw.ctypes.data, uw.ctypes.data)
    fns[kind](args)

  for kind in outs:
    run(kind)

  def hdr_of(kind: str) -> np.ndarray:
    return outs[kind][:header].view(np.float32)[:rows]

  def codes_of(kind: str) -> np.ndarray:
    return outs[kind][header:].reshape(rows, dep)

  base_codes, base_hdr = codes_of("onepass"), hdr_of("onepass")
  ok = True
  for kind in ("band", "batch4"):
    differ = int((codes_of(kind) != base_codes).sum())
    scale_delta = float(np.abs(hdr_of(kind) - base_hdr).max())
    print(f"{kind:8s} vs onepass: codes differ {differ}/{rows * dep}, worst scale delta {scale_delta:g}")
    ok &= differ == 0 and scale_delta == 0.0

  print(f"\n{'loop':8s} {'ms/call':>9} {'ns/element':>11} {'vs onepass':>11}")
  times = {}
  for kind in outs:
    best = 1e9
    for _ in range(REPS):
      t0 = time.perf_counter(); run(kind); best = min(best, time.perf_counter() - t0)
    times[kind] = best * 1e3
    print(f"{kind:8s} {times[kind]:9.3f} {times[kind] * 1e6 / (rows * dep):11.3f} "
          f"{times[kind] / times['onepass']:10.3f}x")
  print(f"\ngeometry rows={rows} dep={dep} k0={k0} half={half} pw={PW} SDK layout, {REPS} reps, best of each")
  print("VERDICT:", "PASS bitwise" if ok else "FAIL not bitwise")
  return 0 if ok else 1


if __name__ == "__main__":
  raise SystemExit(main())
