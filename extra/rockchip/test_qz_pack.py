#!/usr/bin/env python3
"""Bitwise gate for the blocked activation packer (`qz_row_pack`).

The packer writes the SDK's blocked lhs order - element (r, c) at
`((c/16)*rows + r)*16 + c%16` - instead of row-major, and every prefill Linear
goes through it. Its vectorised max scan compares absolute float *bits* as
unsigned integers, with a scalar fallback for NaN/inf rows, and its 16-byte
store replaced four 4-byte `memcpy`s. Both changes are only legal if the codes
and scales stay bit-identical to the row-major `qz_row` twin, which is what this
checks: several depths, a zero-filled ragged tail, and rows holding NaN, sNaN,
+-inf and -0.0.

    .venv/bin/python extra/rockchip/test_qz_pack.py
"""
from __future__ import annotations
import ctypes, pathlib, sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))

import numpy as np
from tinygrad.runtime.support.jit_program import JITProgram

from kernels.npu.npu_linear import _QZ_HELPER

_SHIM = """
void t_pack(const float *x, signed char *o, float *s, int rows, int depth, int k) {
  for (int r = 0; r < rows; r++) qz_row_pack(x + (long)r*depth, depth, k, o, s + r, r, rows);
}
void t_row(const float *x, signed char *o, float *s, int rows, int depth, int k) {
  for (int r = 0; r < rows; r++) qz_row(x + (long)r*depth, depth, k, o + (long)r*k, s + r);
}
"""


def _unblock(blocked: np.ndarray, rows: int, k: int) -> np.ndarray:
  """(k/16, rows, 16) blocked codes -> the (rows, k) row-major view of the same values."""
  return blocked.reshape(k // 16, rows, 16).transpose(1, 0, 2).reshape(rows, k)


def _compare(pack, row, x: np.ndarray, rows: int, depth: int, k: int, tag: str) -> None:
  blocked = np.zeros((k // 16, rows, 16), dtype=np.int8)
  scales = np.zeros(rows, dtype=np.float32)
  pack(x.ctypes.data, blocked.ctypes.data, scales.ctypes.data, rows, depth, k)
  want = np.zeros((rows, k), dtype=np.int8)
  wscales = np.zeros(rows, dtype=np.float32)
  row(x.ctypes.data, want.ctypes.data, wscales.ctypes.data, rows, depth, k)
  got = _unblock(blocked, rows, k)
  if not np.array_equal(got, want):
    raise AssertionError(f"{tag}: codes differ at {np.argwhere(got != want)[:4].tolist()}")
  # Scales compared as bits: -0.0 vs 0.0 is not the failure this gate is about, a NaN scale is.
  if not np.array_equal(scales.view(np.uint32), wscales.view(np.uint32)):
    raise AssertionError(f"{tag}: scales differ at "
                         f"{np.argwhere(scales.view(np.uint32) != wscales.view(np.uint32))[:4].tolist()}")


def main() -> int:
  prog = JITProgram(_QZ_HELPER + _SHIM)
  args = (None, ctypes.c_void_p, ctypes.c_void_p, ctypes.c_void_p, ctypes.c_int, ctypes.c_int, ctypes.c_int)
  pack, row = prog.fn("t_pack", *args), prog.fn("t_row", *args)
  rng = np.random.default_rng(20261208)
  # 896 is the qwen2-0.5B prefill width; 897 and 31 exercise the vector remainder and the ragged
  # zero-filled tail; 1 and 7 are the smallest shapes where the scalar tail does all the work.
  for depth in (1, 7, 16, 31, 896, 897):
    rows, k = 40, (depth + 15) // 16 * 16
    x = rng.standard_normal((rows, depth)).astype(np.float32)
    x[0] = 0.0                                   # all-zero row: scale clamps to the 1e-8 floor
    x[1, depth // 2] = np.nan                    # the scalar max must ignore it
    x[2, :min(3, depth)] = np.array([np.inf, -np.inf, -0.0], np.float32)[:min(3, depth)]
    x[3, 0] = 1e-30                              # underflows the clamp
    x[4, 0] = 8.0
    _compare(pack, row, x, rows, depth, k, f"depth={depth}")
    # Quiet and signalling NaN differ in the payload bit; `a > largest` treats both as absent.
    for special in (0x7fc00000, 0x7f800001, 0x7f800000, 0xff800000):
      x[5, depth // 2] = 0.0
      x.view(np.uint32)[5, depth // 2] = special
      _compare(pack, row, x, rows, depth, k, f"depth={depth} special=0x{special:08x}")
  print("qz_row_pack bitwise matches qz_row: ok")
  return 0


if __name__ == "__main__":
  sys.exit(main())
