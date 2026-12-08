#!/usr/bin/env python3
"""pack plane index: every part has its own row stride.

`int8_task_plan` splits a prefill tile into equal parts except the last. Qwen2.5-1.5B's 8960-wide
gate/up plane (`PREFILL_WIDE_PARTS = 6`) is five 1504-wide parts and a 1440-wide tail starting at
column 7520, and each part stores its rows at its own width. The index used `row*pw`, so row r of
the tail read 64 columns late: layer 0's first wrong code was activation column 7520, while row 0
was exact and the greedy-id gate only flipped after five packed layers - which is why the defect
survived a layer-count bisect and was found by diffing the down payload instead.

This compiles the live `plane_helpers` and resolves every (row, column) of a plane laid out by the
producer's own rule, for the uniform and the short-tail geometries, in both plane orders.

    .venv/bin/python extra/rockchip/test_ffn_pack_plane.py
"""
from __future__ import annotations
import ctypes, pathlib, sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))

import numpy as np
from tinygrad.runtime.support.jit_program import JITProgram

from kernels.cpu.ffn_pack_native import plane_helpers

_SHIM = """
/* Resolve every plane position through the helper the pack actually calls. */
void t_resolve(const int *base, int *out, int rows, int cols) {
  for (int r = 0; r < rows; r++)
    for (int c = 0; c < cols; c++) out[(long)r*cols + c] = *pk_plane(base, r, c);
}
"""


def _plane(rows: int, width: int, pw: int, blocked: bool) -> tuple[np.ndarray, np.ndarray]:
  """A plane laid out by the producer: part base at `start*rows`, row stride is this part's width."""
  idx = np.empty((rows, width), dtype=np.int64)
  r = np.arange(rows, dtype=np.int64)[:, None]
  for start in range(0, width, pw):
    w = min(pw, width - start)
    c = np.arange(w, dtype=np.int64)[None, :]
    if blocked:
      # [colgroup][row][4] inside the part, the SDK body's dst order.
      idx[:, start:start + w] = start * rows + (c // 4) * rows * 4 + r * 4 + (c % 4)
    else:
      idx[:, start:start + w] = start * rows + r * w + c
  # A unique payload per (row, column): the resolved value names where the index landed.
  want = (r * width + np.arange(width, dtype=np.int64)[None, :]).astype(np.int32)
  buf = np.zeros(rows * width, dtype=np.int32)
  buf[idx.ravel()] = want.ravel()
  return buf, want


def _check(rows: int, half: int, pw: int, blocked: bool, separate: bool) -> None:
  width = half if separate else 2 * half
  prog = JITProgram(plane_helpers(rows, pw, blocked, separate, half) + _SHIM)
  fn = prog.fn("t_resolve", None, ctypes.c_void_p, ctypes.c_void_p, ctypes.c_int, ctypes.c_int)
  buf, want = _plane(rows, width, pw, blocked)
  got = np.zeros_like(want)
  fn(buf.ctypes.data, got.ctypes.data, rows, width)
  tag = (f"rows={rows} half={half} pw={pw} {'blocked' if blocked else 'row-major'} "
         f"{'separate' if separate else 'one plane'}")
  if not np.array_equal(got, want):
    bad = np.argwhere(got != want)[:4].tolist()
    raise AssertionError(f"{tag}: {int((got != want).sum())} positions resolve to another "
                         f"(row, column), first {bad}")


def main() -> int:
  # Qwen2.5-1.5B: 8960 = 5 x 1504 + 1440, the tail the pack index misread.
  _check(128, 8960, 1504, False, True)
  _check(128, 8960, 1504, True, True)
  _check(7, 8960, 1504, False, True)
  # The same tile at three parts: 8960 = 2 x 3008 + the 2944 tail.
  _check(128, 8960, 3008, False, True)
  _check(128, 8960, 3008, True, True)
  # Uniform parts, and the one-plane geometry where gate and up share a 2*half buffer.
  _check(128, 8192, 4096, False, True)
  _check(128, 6144, 2048, False, False)
  print("plane index: every position resolves to its own (row, column)")
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
