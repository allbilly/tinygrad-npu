#!/usr/bin/env python3
"""Does `ffn_tail_native` run, and is it the same arithmetic as dequantise + gated activation?

Synthetic data, no model: the point is to separate a kernel bug from a graph/plumbing bug. The
reference here is numpy doing the same expressions in float32 in the same order, so a mismatch of
one ulp is a finding, not noise.

  .venv/bin/python extra/rockchip/test_ffn_tail.py
"""
from __future__ import annotations

import pathlib, sys, time

import numpy as np

HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import thread_split  # noqa: E402

thread_split.install()
from kernels.cpu import ffn_tail_native as FT  # noqa: E402
from tinygrad import Tensor, dtypes  # noqa: E402


def exp2_ref(x: np.ndarray) -> np.ndarray:
  # numpy's exp2 in float32 is one correctly rounded value; the polynomial is the graph's, so the
  # reference below is only used for a magnitude check, not for the bitwise gate.
  return np.exp2(x.astype(np.float32)).astype(np.float32)


def reference(gate_raw, up_raw, a, gw, uw, separate: bool):
  rows, width = gate_raw.shape
  half = width if separate else width // 2
  g = gate_raw.astype(np.float32)
  if separate:
    u = up_raw.astype(np.float32)
  else:
    g, u = g[:, :half], g[:, half:]
  g = (g * a[:, None].astype(np.float32)) * gw[None, :half].astype(np.float32)
  # the up half's weight scales start at column `half` of the same tile when both halves share
  # one buffer (that is what the hook passes for `separate=False`)
  uw_col = uw[None, :half] if separate else uw[None, half:2 * half]
  u = (u * a[:, None].astype(np.float32)) * uw_col.astype(np.float32)
  z = (g + np.float32(0.044714998453855515) * g * g * g) * np.float32(-2.302208185195923)
  return (u * (g / (np.float32(1.0) + exp2_ref(z)))).astype(np.float32)


def one(rows: int, half: int, separate: bool, seed: int = 0) -> float:
  rng = np.random.default_rng(seed)
  width = half if separate else 2 * half
  gate = (rng.integers(-120, 120, size=(rows, width))).astype(np.int32)
  up = (rng.integers(-120, 120, size=(rows, half)) if separate else gate).astype(np.int32)
  a = (0.002 + 0.001 * rng.random(rows)).astype(np.float32)
  gw = (0.5 + 0.01 * rng.random(2 * half)).astype(np.float32)
  uw = (0.5 + 0.01 * rng.random(2 * half)).astype(np.float32)
  ref = reference(gate, up, a, gw, uw, separate)

  gt = Tensor(gate, device="CPU", dtype=dtypes.i32).contiguous().realize()
  ut = Tensor(up, device="CPU", dtype=dtypes.i32).contiguous().realize()
  gwt = Tensor(gw, device="CPU", dtype=dtypes.float).contiguous().realize()
  uwt = Tensor(uw, device="CPU", dtype=dtypes.float).contiguous().realize()
  # one part (`pw == width`) keeps the synthetic planes row-major; the model's real plans are
  # part-blocked by core at 4096 columns, which `probe_ffn_tail_block.py` checks against the
  # fused Linear's own dequantise (0.0 diff).
  out = FT.activation(gt, ut, a.ctypes.data, a.ctypes.data, gwt, uwt, rows, half, separate, pw=width)
  out.realize()
  t0 = time.perf_counter()
  for _ in range(10):
    out = FT.activation(gt, ut, a.ctypes.data, a.ctypes.data, gwt, uwt, rows, half, separate, pw=width)
    out.realize()
  ms = (time.perf_counter() - t0) * 100
  got = np.asarray(out.numpy(), dtype=np.float32).reshape(rows, half)
  d = np.abs(got - ref)
  rel = d / np.maximum(np.abs(ref), 1e-6)
  print(f"  rows {rows:4d} half {half:6d} separate {separate!s:5s} "
        f"max|diff| {d.max():.3e}  max rel {rel.max():.3e}  finite {np.isfinite(got).all()}  "
        f"{ms:6.3f} ms  {ms * 1e6 / (rows * half):.3f} ns/element")
  return float(rel.max())


def main() -> int:
  worst = 0.0
  for rows, half, separate in ((4, 64, True), (4, 64, False), (128, 1024, True),
                               (128, 1024, False), (128, 6144, False), (128, 12288, True)):
    worst = max(worst, one(rows, half, separate))
  print(f"\nworst relative difference {worst:.3e}")
  return 0 if worst < 2e-7 else 1


if __name__ == "__main__":
  raise SystemExit(main())
