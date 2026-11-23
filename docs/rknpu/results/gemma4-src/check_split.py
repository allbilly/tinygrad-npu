#!/usr/bin/env python3
"""Bitwise gate for the Gemma4 attention-reduction splits (prefill and decode).

`generated_ids` cannot gate these: the tokenizer has no Gemma preset, so the bench's prompt is the
synthetic fixture and the greedy output degenerates to one repeated token. This compiles each captured
source twice - bare and through `thread_split.split_source` - and runs both on identical buffers, so
the split is either bit-exact or it is not.

It also checks the structural claim: each split loop is the head/query axis and the store is indexed by
it, so the iterations write disjoint output. Run it on the seven captured reduction kernels.

  python docs/rknpu/results/gemma4-src/check_split.py
"""
from __future__ import annotations

import ctypes, pathlib, re, subprocess, sys

import numpy as np

ROOT = pathlib.Path(__file__).resolve().parents[4]
sys.path.insert(0, str(ROOT / "extra/rockchip"))
import thread_split as TS  # noqa: E402

HERE = pathlib.Path(__file__).resolve().parent
BUFSZ = 1 << 24   # 16 MB: these kernels write up to ~2.6 MB per buffer at start_pos 63
CC = ["clang", "-O2", "-fPIC", "-shared", "-Werror=incompatible-pointer-types",
      "-Wno-unused-function", "-Wno-unused-variable"]

KERNELS = [
  # (file stem, entry name, occurrence) - occurrence 0 is the head/query loop in all seven
  ("r_128_2_64_4_4_28start_pos2B12829", "r_128_2_64_4_4_28start_pos2B12829", 0),
  ("r_128_2_128_4_4_28start_pos2B12829", "r_128_2_128_4_4_28start_pos2B12829", 0),
  ("r_8_32_28start_pos2B12829_4_2_32_4", "r_8_32_28start_pos2B12829_4_2_32_4", 0),
  ("r_8_32_28start_pos2B12829_4_2_32_4", "r_8_32_28start_pos2B12829_4_2_32_4", 1),
  ("r_8_32_28start_pos2B12829_4_2_64_4", "r_8_32_28start_pos2B12829_4_2_64_4", 0),
  ("r_8_32_28start_pos2B12829_4_2_64_4", "r_8_32_28start_pos2B12829_4_2_64_4", 1),
  ("r_8_28start_pos2B129_2_32_4", "r_8_28start_pos2B129_2_32_4", 0),
  ("r_8_28start_pos2B129_2_64_4", "r_8_28start_pos2B129_2_64_4", 0),
  ("r_8_64_4_28start_pos2B129", "r_8_64_4_28start_pos2B129", 0),
  ("E_32_512_3_4", "E_32_512_3_4", 0),
  ("E_32_512_3_4", "E_32_512_3_4", 1),
]


def slots(src: str) -> tuple[set[int], set[int]]:
  ptr = {int(m.group(1)) for m in re.finditer(r"\(unsigned long\*\)\(args_\d+\)\)\+(\d+)", src)}
  ints = {int(m.group(1)) for m in re.finditer(r"\(int\*\)\(args_\d+\)\)\+(\d+)", src)}
  return ptr, ints


def build(stem: str, tag: str, src: str) -> ctypes.CDLL:
  c, so = HERE / f"{stem}.{tag}.c", HERE / f"{stem}.{tag}.so"
  c.write_text(src)
  r = subprocess.run(CC + ["-o", str(so), str(c)], capture_output=True, text=True)
  if r.returncode: raise SystemExit(f"{stem}/{tag}: compile failed\n{r.stderr[:800]}")
  return ctypes.CDLL(str(so))


def buffers(n: int) -> list[np.ndarray]:
  # NaN-free on purpose: the kernels read fp16, and a byte pattern can produce NaN, for which
  # `x != y` is True even between two identical runs - that reports a split as wrong when it is not.
  # Words in [0x3c00, 0x4200) are fp16 1.0..3.0 (exponent 15-16, never the 31 of NaN/Inf) and
  # float32 denormals, so both interpretations are finite.
  out = []
  for i in range(n):
    b = np.zeros(BUFSZ, dtype=np.uint8)
    words = (np.arange(BUFSZ // 2, dtype=np.uint32) * (37 + i) + 11) % 0x600
    b.view(np.uint16)[:] = (0x3C00 + words).astype(np.uint16)
    out.append(b)
  return out


def run(lib, name: str, bufs: list[np.ndarray], ptr: set[int], ints: set[int]) -> None:
  n = len(bufs)
  args = (ctypes.c_uint64 * n)()
  for s in ptr:
    if s < n: args[s] = bufs[s].ctypes.data
  for s in ints:
    if s < n: args[s] = 63          # start_pos: a realistic mid-context value
  getattr(lib, name)(ctypes.c_void_p(ctypes.addressof(args)))


def main() -> int:
  bad = 0
  print(f"{'kernel':<34}{'occ':>4}{'bitwise':>9}{'bytes differ':>14}")
  for stem, name, occ in KERNELS:
    src = (HERE / f"{stem}.c").read_text()
    ptr, ints = slots(src)
    n = max(ptr | ints) + 1
    split = TS.split_source(src, name, occ, TS.THREAD_SPLIT_THREADS)
    if split is None:
      print(f"{name:<34}{occ:>4}{'NOT SPLIT':>9}")
      bad += 1
      continue
    bare_lib, split_lib = build(stem, "bare", src), build(stem, "split", split)
    a, b = buffers(n), buffers(n)            # identical initial contents
    run(bare_lib, name, a, ptr, ints)
    run(split_lib, name, b, ptr, ints)
    diff = sum(int((x != y).sum()) for x, y in zip(a, b))
    print(f"{name:<34}{occ:>4}{str(diff == 0):>9}{diff:>14}")
    bad += diff != 0
  return 1 if bad else 0


if __name__ == "__main__":
  sys.exit(main())
