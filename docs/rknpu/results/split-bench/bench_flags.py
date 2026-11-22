#!/usr/bin/env python3
"""Does the optimisation level explain the per-call gap? Same captured source, -O2 vs -O3.

`per-call.md` measures ours slower per call on kernels whose arithmetic is identical to the
reference's and whose call counts match: `r_16_32_4` 3.45x, `E_2_16_32_4` 2.27x, `E_1024_4` 2.29x.
Our tree compiles every kernel in process with `clang -O2 -mcpu=native` (which resolves to
`cortex-a76` on this board -- checked); the reference ships prebuilt objects. This tests the one
remaining mechanical difference.

Reuses `bench_kernel.py`'s helpers (arg-slot parsing, identical buffers, direct call) so the harness
is the same instrument that produced the split numbers. Both arms get identical input bytes; outputs
are compared **byte for byte**, because a reduction that is reassociated would be a silent numeric
change, not an optimisation.

  .venv/bin/python docs/rknpu/results/split-bench/bench_flags.py
"""
from __future__ import annotations
import ctypes, statistics as st, subprocess, sys, time

import bench_kernel as BK

VARIANTS = [("-O2", ["-O2"]), ("-O3", ["-O3"])]
KERNELS = ["r_16_32_4", "E_2_16_32_4", "E_1024_4", "E_8_32_4_4"]
ROUNDS, ITERS = 5, 200


def build_flags(src: str, name: str, tag: str, flags: list[str]) -> ctypes.CDLL:
  c, so = BK.HERE / f"{name}_{tag}.c", BK.HERE / f"{name}_{tag}.so"
  c.write_text(src)
  cc = ["clang", *flags, "-fPIC", "-shared", "-Werror=incompatible-pointer-types"]
  r = subprocess.run(cc + ["-o", str(so), str(c), str(BK.ROOT / "extra/rockchip/librkpool.so")],
                     capture_output=True, text=True)
  if r.returncode: raise SystemExit(f"{name}/{tag}: {r.stderr[:800]}")
  return ctypes.CDLL(str(so))


def insns(so, flags: list[str]) -> tuple[int, int, int]:
  text = subprocess.run(["objdump", "-d", str(so)], capture_output=True, text=True).stdout
  vec = len([l for l in text.splitlines() if "\t" in l and (".4s" in l or ".8h" in l or ".2d" in l)])
  fp = len([l for l in text.splitlines() if any(m in l for m in (" fmul ", " fadd ", " fmla ", " fmadd ", " fdiv ", " fsub "))])
  total = len([l for l in text.splitlines() if l.strip()[:1].isdigit() and ":" in l])
  return total, vec, fp


def main() -> int:
  print(f"{'kernel':14s}{'variant':8s}{'B':>8}{'insns':>7}{'vec':>5}{'fp':>5}{'us/call':>9}{'vs -O2':>8}  bitwise")
  for name in KERNELS:
    src = BK.source_for(name).read_text()
    n = BK.nargs(src)
    libs = {}
    for tag, flags in VARIANTS:
      libs[tag] = (build_flags(src, name, tag.strip("-").lower(), flags), flags)
    base = None
    for tag, flags in VARIANTS:
      lib, _ = libs[tag]
      # identical inputs per arm; outputs compared after one call
      bufs = BK.buffers(n, 1234, bytearray(BK.BUFSZ))
      BK.call(lib, name, bufs)
      snap = [b.tobytes() for b in bufs]
      same = None if base is None else (snap == base)
      if base is None: base = snap
      ts = []
      for _ in range(ROUNDS):
        b = BK.buffers(n, 1234, bytearray(BK.BUFSZ))   # fresh, identical input each round
        t0 = time.perf_counter()
        for _ in range(ITERS): BK.call(lib, name, b)
        ts.append((time.perf_counter() - t0) * 1e6 / ITERS)
      total, vec, fp = insns(BK.HERE / f"{name}_{tag.strip('-').lower()}.so", flags)
      med = st.median(ts)
      if tag == "-O2": o2 = med
      print(f"{name:14s}{tag:8s}{BK.BUFSZ:>8}{total:>7}{vec:>5}{fp:>5}{med:>9.2f}"
            f"{(o2/med if tag != '-O2' else 1.0):>8.3f}  {same}")
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
