#!/usr/bin/env python3
"""Host gate for the replay input-address cache: reuse on the same input tuple, rebuild on change.

  .venv/bin/python extra/rockchip/test_replay_cache.py
"""
from __future__ import annotations
from types import SimpleNamespace

from tinygrad.llm.kernels import replay_c


def _input(addr: int):
  return SimpleNamespace(buffer=SimpleNamespace(device="CPU", offset=0, get_buf=lambda device, addr=addr: addr))


def _compiled(n_inputs: int):
  c = replay_c.Compiled.__new__(replay_c.Compiled)
  # Only the fields `run` touches before it reaches the (empty) shipped plan.
  c.lib, c.seg_names, c.plan, c.n_inputs = None, [], [("py", 0)], n_inputs
  c.var_order, c.ids, c.per_call, c.bound, c.names, c.call_sites = [], {}, (), {}, (), {}
  c._fast, c._fns, c._in_key, c._in_arr = None, {}, None, None
  return c


def _run(c, *uops):
  ctx = SimpleNamespace(input_uops=uops, var_vals={})
  assert c.run(ctx, lambda payload: None)
  return ctx


def main() -> int:
  a, b = _input(0x1000), _input(0x2000)
  c = _compiled(2)

  _run(c, a, b)
  arr = c._in_arr
  assert [arr[0], arr[1]] == [0x1000, 0x2000]

  _run(c, a, b)
  assert c._in_arr is arr, "an unchanged input tuple must not rebuild the address array"

  # A new tuple with the same UOps compares equal and also reuses the array.
  _run(c, a, b)
  assert c._in_arr is arr

  # Replacing an input changes the tuple and must rebuild with the new address.
  _call = _input(0x3000)
  ctx = _run(c, a, _call)
  assert c._in_key is ctx.input_uops
  assert c._in_arr is not arr and c._in_arr[1] == 0x3000, "a changed input must rebuild the address array"
  print("PASS replay input-address cache")
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
