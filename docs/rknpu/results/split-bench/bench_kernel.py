#!/usr/bin/env python3
"""Per-kernel split bench: does a 4-way split pay for THIS generated kernel?

The in-model A/B of a 7-kernel decode split lost (+15%), but that ran in the slow state through the
old `cal` gate, and the attention split later measured 2.93x on a 27 us part. So the question is
per kernel, not per policy. This takes the exact captured source of a kernel, compiles it twice
(bare, and through `thread_split.split_source`), and times both on identical buffers in one process,
ABBA, with a bitwise output check so a wrong loop choice is caught rather than measured.

  python docs/rknpu/results/split-bench/bench_kernel.py [name:occurrence ...]

Defaults to the four largest decode elementwise/reduce kernels.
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
BUFSZ = 1 << 20          # these kernels touch well under 256 KB; 1 MB is slack, not a guess
ROUNDS, ITERS = 5, 200

DEFAULTS = [("r_16_32_4", 0), ("E_1024_4", 0), ("E_2_16_32_4", 1), ("E_8_32_4_4", 0)]


def source_for(name: str) -> pathlib.Path:
  """The captured source for this kernel; the largest row when the name appears twice."""
  rows = [l for l in MANIFEST.splitlines() if l.startswith(f"| `{name}`")]
  if not rows: raise SystemExit(f"{name}: not in the capture")
  best = max(rows, key=lambda l: float(l.split("|")[6]))
  rel = best.split("`kernels/")[1].split("`")[0]
  return CAP / "kernels" / rel


def nargs(src: str) -> int:
  """Pointer count = highest slot the body reads. `args_24` reads three (val0..val2), so the
  parameter's number is a struct size, not 16 + 8n: taking it as the count read past the array
  and segfaulted the first call."""
  hits = [int(m.group(1)) for m in re.finditer(r"\(unsigned long\*\)\(args_\d+\)\)\+(\d+)", src)]
  if not hits: raise SystemExit("no pointer slots found")
  return max(hits) + 1


def build(src: str, tag: str, name: str) -> ctypes.CDLL:
  c, so = HERE / f"{name}_{tag}.c", HERE / f"{name}_{tag}.so"
  c.write_text(src)
  r = subprocess.run(CC + ["-o", str(so), str(c), str(ROOT / "extra/rockchip/librkpool.so")],
                     capture_output=True, text=True)
  if r.returncode: raise SystemExit(f"{name}/{tag}: compile failed\n{r.stderr[:1500]}")
  return ctypes.CDLL(str(so))


def buffers(n: int, seed: int, pattern):
  out = []
  for i in range(n):
    a = np.frombuffer(pattern, dtype=np.uint8).copy()
    a[:] = (np.arange(BUFSZ, dtype=np.uint32) * (37 + i) + seed) % 251
    out.append(a)
  return out


def call(lib, name: str, bufs) -> None:
  n = len(bufs)
  args = (ctypes.c_void_p * n)(*[b.ctypes.data for b in bufs])
  getattr(lib, name)(ctypes.c_void_p(ctypes.addressof(args)))


def main() -> int:
  want = [tuple(x.split(":")) for x in sys.argv[1:]] or DEFAULTS
  pattern = np.zeros(BUFSZ, np.uint8)
  print(f"{'kernel':<16}{'split loop':<12}{'bare us':>9}{'split us':>10}{'x':>7}{'bitwise':>9}  rounds")
  for name, occ in want:
    occ = int(occ)
    src = source_for(name).read_text()
    try: split = TS.split_source(src, name, occ, TS.THREAD_SPLIT_THREADS)
    except Exception as e:
      print(f"{name:<16}{occ:<12}{'--':>9}{'--':>10}{'--':>7}  split_source: {e}"); continue
    if split is None:
      print(f"{name:<16}{occ:<12}{'--':>9}{'--':>10}{'--':>7}  not splittable")
      continue
    n = nargs(src)
    bare_lib, split_lib = build(src, "bare", name), build(split, "split", name)

    seed = 12345
    b0 = buffers(n, seed, pattern)
    call(bare_lib, name, b0)
    ref = [b.copy() for b in b0]
    s0 = buffers(n, seed, pattern)
    call(split_lib, name, s0)
    same = all((a == b).all() for a, b in zip(ref, s0))

    bt, stt = [], []
    for r in range(ROUNDS):
      for arm in ("split", "bare", "bare", "split"):
        bufs = buffers(n, seed, pattern)
        t0 = time.perf_counter_ns()
        for _ in range(ITERS):
          if arm == "bare": call(bare_lib, name, bufs)
          else: call(split_lib, name, bufs)
        dt = (time.perf_counter_ns() - t0) / ITERS / 1e3
        (bt if arm == "bare" else stt).append(dt)
    b, s = st.median(bt), st.median(stt)
    spreads = f"bare {100*(max(bt)-min(bt))/b:.1f}% split {100*(max(stt)-min(stt))/s:.1f}%"
    print(f"{name:<16}{occ:<12}{b:>9.1f}{s:>10.1f}{b/s:>7.3f}{str(same):>9}  {spreads}")
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
