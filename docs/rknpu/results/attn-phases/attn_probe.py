#!/usr/bin/env python3
"""Build and run the prefill attention kernel standalone, at gemma4's own geometry.

Why: the in-model site is 56.98 ms over 35 calls and `noattn8` prices the whole class at 45.30 ms
exposed, but the split *inside* the call is not measured. `attn_native._source(...)` is the shipped
emitter, so what this builds is the code the model runs, minus the pool dispatch; `rockchip_attn_part`
is the pool worker, so timing it per group gives the per-thread body and the parallel floor.

  python docs/rknpu/results/attn-phases/attn_probe.py [pos] [reps]

Prints the max relative error against an fp64 reference, the serial whole-kernel time and GFLOP/s,
and each group's time.
"""
from __future__ import annotations

import pathlib
import re
import subprocess
import sys

HERE = pathlib.Path(__file__).resolve().parent
ROOT = HERE.parents[3]
sys.path.insert(0, str(ROOT / "extra" / "rockchip"))
sys.path.insert(0, str(ROOT))

from kernels.cpu import attn_native as AN  # noqa: E402

HEAD = """#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
"""


def build(out: pathlib.Path, phase: str | None = None, nopv: bool = False, flash: bool = False) -> pathlib.Path:
  # The shipped emitter, at the row's geometry (TOK 128, CAP 512, H 8, KVH 1, D 256).
  prev, AN.ATTN8_PHASE = AN.ATTN8_PHASE, phase
  prev_nopv, AN.NOPV8 = AN.NOPV8, nopv
  prev_fl, AN.PVFLASH = AN.PVFLASH, flash
  try:
    src = AN._source(128, 512, heads=8, kv_heads=1, dim=256)
  finally:
    AN.ATTN8_PHASE, AN.NOPV8, AN.PVFLASH = prev, prev_nopv, prev_fl
  if phase:
    out = out.with_name(f"{out.stem}-{phase}.c")
  if nopv:
    out = out.with_name(f"{out.stem}-nopv.c")
  if flash:
    out = out.with_name(f"{out.stem}-flash.c")
  # `_source` already cut the PROBE section, substituted the defines and baked the pool address.
  # A standalone process has no librkpool, so force the serial fallback: the same four groups, in
  # order, on this thread. `rockchip_attn_part` is timed per group below.
  src, n = re.subn(r"if \(\(\(int \(\*\)\(rk_fn_t \*, void \*\*, int\)\)\d+ULL\)"
                   r"\(rockchip_attn_group, ctx, 4\) != 0\)", ";", src)
  assert n == 1, f"pool dispatch not found ({n})"
  text = HEAD + "#define RK_POOL_ADDR_ULL 0ULL\n" + src + "\n" + (HERE / "probe_main.c").read_text()
  out.write_text(text)
  exe = out.with_suffix("")
  cmd = ["clang", "-O3", "-march=armv8.2-a", "-o", str(exe), str(out), "-lm"]
  r = subprocess.run(cmd, capture_output=True, text=True)
  if r.returncode:
    print(r.stderr[-4000:])
    raise SystemExit("compile failed")
  return exe


def main() -> int:
  exe = build(HERE / "attn_probe.c")
  pos = sys.argv[1] if len(sys.argv) > 1 else "120"
  reps = sys.argv[2] if len(sys.argv) > 2 else "30"
  for p in ("0", pos):
    print(f"\n=== pos {p}")
    r = subprocess.run([str(exe), p, reps], capture_output=True, text=True)
    print(r.stdout.strip())
    if r.returncode:
      print(r.stderr[-2000:])
      return r.returncode

  # True PV ceiling: `RK_SKIPPV8` guards only the non-hoisted block, and `PVHOIST8` bypasses it, so
  # that stub is inert (0.06 ms measured). `NOPV8` removes the hoisted block itself, stores included.
  print("\n=== PV ceiling at pos", pos)
  e = build(HERE / "attn_probe.c", nopv=True)
  r = subprocess.run([str(e), pos, reps], capture_output=True, text=True)
  line = [l for l in r.stdout.splitlines() if l.startswith("serial whole kernel")]
  ms = float(line[0].split()[3])
  print(f"  PV block removed {ms:7.3f} ms  -> PV costs {11.902 - ms:5.3f} ms of 11.902 serial")
  # Per-phase shares: `_source` stubs one phase at a time (attribution only, numbers are garbage).
  print("\n=== phase stubs at pos 120 (serial whole kernel, ms)")
  base = None
  for phase in (None, "qk", "sm", "pv"):
    e = build(HERE / "attn_probe.c", phase)
    r = subprocess.run([str(e), pos, reps], capture_output=True, text=True)
    line = [l for l in r.stdout.splitlines() if l.startswith("serial whole kernel")]
    ms = float(line[0].split()[3]) if line else float("nan")
    if phase is None:
      base = ms
      print(f"  none (full)   {ms:7.3f}")
    else:
      print(f"  skip {phase:3s}      {ms:7.3f}   phase = {base - ms:6.3f} ms of {base:.3f}")
  return 0


if __name__ == "__main__":
  sys.exit(main())
