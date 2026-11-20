#!/usr/bin/env python3
"""Timing decomposition of a generated kernel, by ablation of its own captured source.

There is no sampler on this host (`perf_event_paranoid=2`, no root), so the phases of a `E_*`/`r_*`
kernel are measured the way the project requires: stub one component, diff the total. Every variant
is a source rewrite of the exact captured kernel, compiled and timed on identical buffers in one
process. The variants are *not* correctness-preserving -- they exist to attribute time, never to run
in the model.

Variants:
  full      the captured source, unchanged
  no_q8     every `unsigned char v = *(buf + off)` load replaced by 1  (the Q8 dequant feed)
  no_gate   every `(1.0f + aluN)` denominator replaced by 1.0f         (sigmoid/exp2 path; the
            polynomial becomes dead and clang removes it)
  no_split  the 4-way split from thread_split, for the kernels where that wins

  python docs/rknpu/results/split-bench/ablate.py [name ...]
"""
import ctypes, pathlib, re, statistics as st, subprocess, sys, time

HERE = pathlib.Path(__file__).resolve().parent
ROOT = HERE.parents[3]
sys.path.insert(0, str(ROOT / "extra/rockchip"))
import numpy as np
import thread_split as TS

CAP = ROOT / "docs/rknpu/results/decode-kernels-fast3"
MANIFEST = (CAP / "MANIFEST.md").read_text()
CC = ["clang", "-O2", "-fPIC", "-shared", "-Werror=incompatible-pointer-types"]
BUFSZ, ROUNDS, ITERS = 1 << 20, 5, 200

DEFAULTS = ["E_2_16_32_4", "E_1024_4", "E_8_32_4_4", "r_16_32_4", "E_3072_3", "E_8192_4", "E_16_64_4"]

_BYTE_LOAD = re.compile(r"unsigned char (\w+) = \(\*\(\(\(unsigned char\*\)\((\w+)\)\)\+[^;]+?\)\);")
_GATE = re.compile(r"\(1\.0f\+alu(\d+)\)")


def source_for(name: str) -> str:
  rows = [l for l in MANIFEST.splitlines() if l.startswith(f"| `{name}`")]
  if not rows: raise SystemExit(f"{name}: not in the capture")
  best = max(rows, key=lambda l: float(l.split("|")[6]))
  return (CAP / "kernels" / best.split("`kernels/")[1].split("`")[0]).read_text()


def nargs(src: str) -> int:
  return max(int(m.group(1)) for m in re.finditer(r"\(unsigned long\*\)\(args_\d+\)\)\+(\d+)", src)) + 1


def build(src: str, tag: str, name: str) -> ctypes.CDLL:
  c, so = HERE / f"abl_{name}_{tag}.c", HERE / f"abl_{name}_{tag}.so"
  c.write_text(src)
  r = subprocess.run(CC + ["-o", str(so), str(c), str(ROOT / "extra/rockchip/librkpool.so")],
                     capture_output=True, text=True)
  if r.returncode: raise SystemExit(f"{name}/{tag}: {r.stderr[:800]}")
  return ctypes.CDLL(str(so))


def fill(n: int):
  return [((np.arange(BUFSZ, dtype=np.uint32) * (37 + i) + 12345) % 251).astype(np.uint8) for i in range(n)]


def call(lib, name: str, bufs) -> None:
  args = (ctypes.c_void_p * len(bufs))(*[b.ctypes.data for b in bufs])
  getattr(lib, name)(ctypes.c_void_p(ctypes.addressof(args)))


def main() -> int:
  names = sys.argv[1:] or DEFAULTS
  print(f"{'kernel':<15}{'variant':<9}{'us':>8}{'of full':>9}   edit")
  for name in names:
    src = source_for(name)
    n = nargs(src)
    variants = [("full", src, "")]
    no_q8, nq = _BYTE_LOAD.subn(r"unsigned char \1 = 1;", src)
    if nq: variants.append(("no_q8", no_q8, f"{nq} byte loads -> 1"))
    no_gate, ng = _GATE.subn("1.0f", src)
    if ng: variants.append(("no_gate", no_gate, f"{ng} sigmoid denominators -> 1"))
    split = TS.split_source(src, name, TS.THREAD_SPLIT.get(name, 0), TS.THREAD_SPLIT_THREADS)
    if split is not None: variants.append(("no_split" if False else "split", split, "4-way thread_split"))

    times = {}
    for tag, body, note in variants:
      lib = build(body, tag, name)
      ts = []
      for _ in range(ROUNDS):
        bufs = fill(n)
        t0 = time.perf_counter_ns()
        for _ in range(ITERS):
          call(lib, name, bufs)   # the split wrapper keeps the entry name, so one call form serves all
        ts.append((time.perf_counter_ns() - t0) / ITERS / 1e3)
      times[tag] = st.median(ts)
    full = times["full"]
    for tag, _, note in variants:
      print(f"{name:<15}{tag:<9}{times[tag]:>8.1f}{100*times[tag]/full:>8.0f}%   {note}")
    if "no_q8" in times and "no_gate" in times:
      rest = full - (full - times["no_q8"]) - (full - times["no_gate"])
      print(f"{'':<15}{'residual':<9}{max(rest, 0):>8.1f}{100*max(rest,0)/full:>8.0f}%   loops, stores, call")
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
