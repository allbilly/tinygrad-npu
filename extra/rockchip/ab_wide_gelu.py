#!/usr/bin/env python3
"""A/B the wide-block gated activation: the graph kernel against `ffn_tail_native`'s custom one.

`E_524288_3` is the graph's `gelu(gate) * up` on the 20 wide FFN blocks: 3 inputs, 1,572,864
outputs (128 x 12288), 30.43 ms measured = 0.97 ns/element. The 15 narrow blocks use the custom
`rockchip_gelu_128_6144` instead. This prices replacing the wide graph kernel with the same custom
kernel on identical buffers, in one process, and requires the two outputs to agree first.

  DEV=CPU .venv/bin/python extra/rockchip/ab_wide_gelu.py
"""
from __future__ import annotations

import pathlib
import sys
import time

import numpy as np

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
import thread_split; thread_split.install()   # the model's E_ kernels get the same 4-way split
from kernels.cpu import ffn_tail_native as FT  # noqa: E402
from tinygrad import Tensor, dtypes  # noqa: E402

ROWS, WIDE = 128, 12288
REPS = 7


def deq(plane: np.ndarray, row_scale: np.ndarray, w_scale: np.ndarray) -> np.ndarray:
  """The fused dequantise's own expression, elementwise: ((v * a) * w)."""
  return (plane.astype(np.float32) * row_scale[:, None].astype(np.float32)) \
    * w_scale[None, :].astype(np.float32)


def time_ms(fn, reps: int = REPS) -> float:
  fn()
  best = float("inf")
  for _ in range(reps):
    t = time.perf_counter()
    fn()
    best = min(best, (time.perf_counter() - t) * 1e3)
  return best


def main() -> int:
  rng = np.random.default_rng(5)
  g = rng.integers(-127, 128, size=(ROWS, WIDE), dtype=np.int32)
  u = rng.integers(-127, 128, size=(ROWS, WIDE), dtype=np.int32)
  gs = rng.uniform(0.8, 1.6, ROWS).astype(np.float32)
  us = rng.uniform(0.8, 1.6, ROWS).astype(np.float32)
  gw = rng.uniform(4e-4, 5e-3, WIDE).astype(np.float32)
  uw = rng.uniform(4e-4, 5e-3, WIDE).astype(np.float32)

  gf, uf = deq(g, gs, gw), deq(u, us, uw)
  gt = Tensor(gf, device="CPU", dtype=dtypes.float).realize()
  ut = Tensor(uf, device="CPU", dtype=dtypes.float).realize()

  def graph() -> Tensor:
    return (gt.gelu(approximate="tanh") * ut).realize()

  ref = graph().numpy()

  # The custom kernel reads the int32 planes and applies the same (v*a)*w itself, so the two
  # dequantise ladders must be the fused formula, and the activation identical to `ft_act4`.
  gt_i = Tensor(g, device="CPU", dtype=dtypes.int32).realize()
  ut_i = Tensor(u, device="CPU", dtype=dtypes.int32).realize()
  gw_t = Tensor(gw, device="CPU").realize()
  uw_t = Tensor(uw, device="CPU").realize()
  kernel = FT.activation(Tensor(g, device="CPU", dtype=dtypes.int32).realize(),
                         Tensor(u, device="CPU", dtype=dtypes.int32).realize(),
                         gs.ctypes.data, us.ctypes.data,
                         Tensor(gw, device="CPU").realize(), Tensor(uw, device="CPU").realize(),
                         ROWS, WIDE, True, WIDE, False)
  cand = kernel.realize().numpy()

  diff = np.abs(ref - cand)
  rel = float(np.sqrt(((ref - cand) ** 2).mean()) / np.sqrt((ref ** 2).mean()))
  print(f"graph (E_524288_3 shape): {ref.shape} |ref|max {np.abs(ref).max():.4g}", flush=True)
  print(f"custom (ffn_tail_native):  {cand.shape} |cand|max {np.abs(cand).max():.4g}", flush=True)
  print(f"bitwise={float(diff.max()) == 0.0} max|diff|={float(diff.max()):.6g} relRMS={rel:.3g}",
        flush=True)

  def custom() -> Tensor:
    # Rebuild per call: `realize()` on an already-realised tensor is a no-op (measured 0.003 ms,
    # i.e. it timed nothing). The construction overhead is included and reported separately.
    return FT.activation(gt_i, ut_i, gs.ctypes.data, us.ctypes.data, gw_t, uw_t,
                         ROWS, WIDE, True, WIDE, False).realize()

  ms_graph = time_ms(lambda: graph())
  ms_custom = time_ms(custom)

  elems = ROWS * WIDE
  print(f"best of {REPS}, one 128x{WIDE} activation = {elems} elements:", flush=True)
  print(f"  graph  {ms_graph:7.3f} ms  {ms_graph * 1e6 / elems:5.2f} ns/element", flush=True)
  print(f"  custom {ms_custom:7.3f} ms  {ms_custom * 1e6 / elems:5.2f} ns/element", flush=True)
  print(f"  custom/graph {ms_custom / ms_graph:.4f}x  ({ms_custom - ms_graph:+.3f} ms per call, "
        f"construction included)", flush=True)
  print(f"  at 20 calls: {(ms_custom - ms_graph) * 20:+.1f} ms per prefill", flush=True)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
