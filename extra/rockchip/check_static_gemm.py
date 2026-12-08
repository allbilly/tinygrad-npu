#!/usr/bin/env python3
"""Numerics and wiring gate for the prepared AltUp static GEMM.

Run with the tree's venv:
    .venv/bin/python extra/rockchip/check_static_gemm.py

Checks the ported kernel against an FP64 reference and against the generic `x @ w.T` fallback,
then pins the properties the production row depends on:
  * the 8-row block is bitwise identical to the 4-row block (same depth order per output),
  * pool dispatch is bitwise identical to the C pthread fan-out,
  * the static path survives TinyJit capture; symbolic row counts use the generic fallback,
  * the non-FP32 input fallback is bitwise the generic matmul,
  * `configure` installs 3+3 hooks and leaves the source weights and state dict untouched.
"""
from __future__ import annotations

import os
import pathlib
import sys

ROOT = pathlib.Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "extra/rockchip"))

import numpy as np
import thread_split
thread_split.install()

from tinygrad import Tensor, TinyJit, UOp, dtypes, nn
from tinygrad.helpers import getenv
from kernels.cpu import static_gemm_native as S


def reference(x, weight):
  return (x.astype(np.float64) @ weight.astype(np.float64).T).astype(np.float32)


def set_row_block(rows):
  os.environ["ONPU_STATIC_GEMM_ROWS"] = str(rows)
  getenv.cache_clear()


def report(name, actual, expected, generic=None):
  diff = np.abs(actual - expected)
  scale = max(np.abs(expected).max(), 1e-9)
  line = f"{name}: max_abs {diff.max():.3e} rel {diff.max() / scale:.3e}"
  if generic is not None:
    gdiff = np.abs(actual - generic)
    line += f" | vs generic max_abs {gdiff.max():.3e} rel {gdiff.max() / max(np.abs(generic).max(), 1e-9):.3e}"
  print(line)
  return diff.max()


def case(columns, depth, row_counts, seed, pooled):
  rng = np.random.default_rng(seed)
  weight_np = rng.normal(0, .1, (columns, depth)).astype(np.float16)
  weight = Tensor(weight_np, device="CPU").realize()
  apply = S.prepare(weight, pooled=pooled)
  for rows in row_counts:
    x_np = rng.normal(0, .2, (rows, depth)).astype(np.float32)
    x = Tensor(x_np, device="CPU").realize()
    expected = reference(x_np, weight_np)
    generic = (x @ weight.T).numpy()
    actual = apply(x).numpy()
    worst = report(f"pooled={pooled} cols={columns} depth={depth} rows={rows}", actual, expected, generic)
    assert worst <= 2e-5, (columns, depth, rows, worst)


def row_blocks_are_bitwise(columns, depth, rows, seed):
  rng = np.random.default_rng(seed)
  weight = Tensor(rng.normal(0, .1, (columns, depth)).astype(np.float16), device="CPU").realize()
  x = Tensor(rng.normal(0, .2, (rows, depth)).astype(np.float32), device="CPU").realize()
  apply = S.prepare(weight, pooled=False)
  set_row_block(4)
  four = apply(x).numpy().copy()
  set_row_block(8)
  eight = apply(x).numpy()
  assert four.tobytes() == eight.tobytes(), "8-row block changed the output"
  print(f"row block 4 vs 8 bitwise: cols={columns} depth={depth} rows={rows} OK")


def pool_is_bitwise(columns, depth, rows, seed):
  rng = np.random.default_rng(seed)
  weight = Tensor(rng.normal(0, .1, (columns, depth)).astype(np.float16), device="CPU").realize()
  x = Tensor(rng.normal(0, .2, (rows, depth)).astype(np.float32), device="CPU").realize()
  pthread = S.prepare(weight, pooled=False)(x).numpy().copy()
  calls = thread_split.pool_stats().get("calls", 0)
  pooled = S.prepare(weight, pooled=True)(x).numpy()
  assert thread_split.pool_stats()["calls"] > calls, "pooled path never dispatched"
  assert pthread.tobytes() == pooled.tobytes(), "pool dispatch changed the output"
  print(f"pthread vs pool bitwise: cols={columns} depth={depth} rows={rows} OK")


def concrete_sliced_rows(columns, depth, capacity, seed):
  rng = np.random.default_rng(seed)
  weight_np = rng.normal(0, .12, (columns, depth)).astype(np.float16)
  weight = Tensor(weight_np, device="CPU").realize()
  data = rng.normal(0, .2, (capacity, depth)).astype(np.float32)
  x = Tensor(data, device="CPU").realize()
  apply = S.prepare(weight, pooled=True)
  for count in (capacity, 1, 4, 3, 17, capacity):
    view = x[:count]
    actual = apply(view).numpy()
    np.testing.assert_allclose(actual, reference(data[:count], weight_np), atol=2e-5, rtol=2e-5)
  print(f"concrete sliced rows: cols={columns} depth={depth} capacity={capacity} OK")


def symbolic_rows_fall_back(columns, depth, capacity, seed):
  rng = np.random.default_rng(seed)
  weight_np = rng.normal(0, .12, (columns, depth)).astype(np.float16)
  weight = Tensor(weight_np, device="CPU").realize()
  data = rng.normal(0, .2, (capacity, depth)).astype(np.float32)
  x = Tensor(data, device="CPU").realize()
  apply = S.prepare(weight, pooled=True)
  rows = UOp.variable("static_rows", 1, capacity)
  run = TinyJit(lambda a, n: apply(a[:n]).realize())
  for count in (capacity, 1, 4, 13):
    actual = run(x, rows.bind(count)).pad_to((capacity, columns)).numpy()
    expected = np.zeros((capacity, columns), dtype=np.float32)
    expected[:count] = reference(data[:count], weight_np)
    np.testing.assert_allclose(actual, expected, atol=2e-5, rtol=2e-5)
  # The fallback is the generic matmul, not the static kernel: the reference's scalar count buffer
  # cannot compile through this tree's CPU HCQ path (see `_program`).
  bound = x[:rows.bind(4)]
  actual = apply(bound).pad_to((capacity, columns)).numpy()
  generic = (bound @ weight.T).pad_to((capacity, columns)).numpy()
  assert actual.tobytes() == generic.tobytes()
  print(f"symbolic rows use the generic fallback: cols={columns} depth={depth} capacity={capacity} OK")


def fallback_is_generic(columns, depth, seed):
  rng = np.random.default_rng(seed)
  weight = Tensor(rng.normal(0, .1, (columns, depth)).astype(np.float16), device="CPU").realize()
  x = Tensor(rng.normal(0, .2, (2, depth)).astype(np.float16), device="CPU").realize()
  actual, generic = S.prepare(weight)(x), x @ weight.T
  assert actual.dtype is dtypes.half
  assert actual.numpy().tobytes() == generic.numpy().tobytes(), "fallback is not the generic matmul"
  print(f"non-FP32 fallback bitwise generic: cols={columns} depth={depth} OK")


def jit_static(columns, depth, rows, seed):
  rng = np.random.default_rng(seed)
  weight_np = rng.normal(0, .12, (columns, depth)).astype(np.float16)
  weight = Tensor(weight_np, device="CPU").realize()
  apply = S.prepare(weight, pooled=True)
  run = TinyJit(lambda x: apply(x).realize())
  for step in range(2):
    x_np = rng.normal(0, .2, (rows, depth)).astype(np.float32)
    actual = run(Tensor(x_np, device="CPU").realize()).numpy()
    np.testing.assert_allclose(actual, reference(x_np, weight_np), atol=2e-5, rtol=2e-5)
  print(f"TinyJit static path, two captured calls: cols={columns} depth={depth} rows={rows} OK")


class StandIn:
  def __init__(self, inputs, columns, depth, seed):
    rng = np.random.default_rng(seed)
    self.altup_proj = {"weight": Tensor(rng.normal(0, .1, (inputs - 1, columns, depth)).astype(np.float16),
                                        device="CPU").realize()}
    self.altup_unembd_proj = {"weight": Tensor(rng.normal(0, .1, (inputs - 1, columns, depth)).astype(np.float16),
                                                device="CPU").realize()}


def configure_contract(inputs, columns, depth, seed):
  model = StandIn(inputs, columns, depth, seed)
  before = {name: id(getattr(model, name)["weight"]) for name in ("altup_proj", "altup_unembd_proj")}
  state_before = {key: id(value) for key, value in nn.state.get_state_dict(model).items()}
  assert S.configure(model) == 2 * (inputs - 1)
  assert all(hasattr(model, name) for name in ("altup_input_projections", "altup_output_projections"))
  assert len(model.altup_input_projections) == len(model.altup_output_projections) == inputs - 1
  assert {name: id(getattr(model, name)["weight"]) for name in before} == before
  assert {key: id(value) for key, value in nn.state.get_state_dict(model).items()} == state_before
  x_np = np.random.default_rng(seed + 1).normal(0, .2, (3, depth)).astype(np.float32)
  x = Tensor(x_np, device="CPU").realize()
  for hook, table in ((model.altup_input_projections, model.altup_proj),
                      (model.altup_output_projections, model.altup_unembd_proj)):
    for index, apply in enumerate(hook):
      expected = reference(x_np, table["weight"][index].numpy())
      worst = report(f"configured hook cols={columns} depth={depth} branch={index}", apply(x).numpy(), expected)
      assert worst <= 2e-5, (index, worst)
  # Unsupported table: no hooks, no error, generic path stays.
  model.altup_unembd_proj["weight"] = model.altup_unembd_proj["weight"].float()
  assert S.configure(model) == 0
  assert not hasattr(model, "altup_input_projections") and not hasattr(model, "altup_output_projections")
  print(f"configure {inputs - 1}+{inputs - 1} hooks, state dict preserved, unsupported leaves generic: OK")


def invalid_row_block(columns, depth, seed):
  rng = np.random.default_rng(seed)
  weight = Tensor(rng.normal(0, .1, (columns, depth)).astype(np.float16), device="CPU").realize()
  prepared = S.prepare(weight, pooled=False)
  set_row_block(3)
  try:
    prepared(Tensor.ones(8, depth, device="CPU").realize())
  except ValueError as error:
    assert "Invalid static GEMM row block" in str(error), error
  else:
    raise AssertionError("row block 3 was accepted")
  finally:
    set_row_block(8)
  print(f"invalid row block rejected: cols={columns} depth={depth} OK")


def main() -> int:
  set_row_block(8)
  case(5, 7, (1, 3, 4, 7, 8, 17), 57, pooled=False)
  case(11, 3, (1, 4, 8, 13), 113, pooled=False)
  case(131, 7, (1, 3, 4, 7, 8, 17), 713, pooled=False)
  case(136, 16, (1, 8, 128), 808, pooled=True)
  case(2048, 2048, (1, 8, 17), 2048, pooled=True)
  row_blocks_are_bitwise(129, 17, 17, 2081)
  row_blocks_are_bitwise(2048, 2048, 8, 2082)

  pool_is_bitwise(129, 17, 17, 129257)
  pool_is_bitwise(2048, 2048, 8, 129258)
  concrete_sliced_rows(19, 13, 17, 177)
  concrete_sliced_rows(257, 32, 33, 178)
  jit_static(136, 32, 8, 180)
  symbolic_rows_fall_back(19, 13, 17, 179)
  fallback_is_generic(5, 7, 219)
  fallback_is_generic(257, 64, 220)
  configure_contract(4, 32, 16, 221)
  invalid_row_block(129, 17, 222)
  print("static GEMM numerics OK")
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
