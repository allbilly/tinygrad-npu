#!/usr/bin/env python3
"""REFUSED BY DEFAULT: running this reset the board.

On 2026-11-21 this harness was run as written -- interleaved 3-task, 2-task and 1-task arms -- and
the host rebooted during the round, almost certainly on the 2-task arm (1280+1280), the only submit
shape with no precedent in this tree. The designer's own note said to run 3 and 1 first and treat
1280 last, on its own, with a recovery path. That advice was ignored.

Do not re-enable this by editing the check. If the sweep is ever wanted, the order is: 3-task arm
alone (precedented, ~413 us), then 1-task arm alone (precedented geometry, one core), and only then
a single 2-task submission with `dmesg` open and a reboot expected.

  ALLOW_TASK_WIDTH=1 python docs/rknpu/results/split-bench/task_width.py
"""
import os, sys
if os.getenv("ALLOW_TASK_WIDTH") != "1":
  sys.exit("task_width.py is disabled: running it reset the board (see the docstring). "
           "Set ALLOW_TASK_WIDTH=1 only after reading the ordering note.")


import pathlib
import statistics as st
import sys
import time

HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parents[3] / "extra" / "rockchip"))   # npu_linear lives there

import numpy as np  # noqa: E402

from tinygrad import Device, Tensor  # noqa: E402
from tinygrad.engine.jit import TinyJit  # noqa: E402
from tinygrad.runtime import ops_rockchip as RK  # noqa: E402
from kernels.npu import npu_linear as NL  # noqa: E402

M, N, K = 1, 2560, 4096                 # the ffn_down K tile at decode
BYTES = N * K                           # weight bytes touched per call, identical in every arm
CEIL = 33.79                            # GB/s, 64-bit LPDDR at 2112 MHz: 2112e6 * 8 bytes * 2 (DDR)
BASELINE_US = (400.0, 420.0)            # the shipped 3-task submit, measured 413 us
REPS = int(sys.argv[1]) if len(sys.argv) > 1 else 10
ARMS = (None, 1280, 2560)               # TASK_PARTS value per arm; None is the shipped split


def plan_for(dev, parts_width, weight, w_scale):
  """Build a plan with TASK_PARTS set for exactly the duration of the build (it is read at build)."""
  saved, RK.ROCKCHIP_TASK_PARTS, NL.TASK_PARTS = RK.ROCKCHIP_TASK_PARTS, parts_width, parts_width
  try:
    return NL._FusedInt8Plan(dev, m=M, n=N, k=K, depth_in=K, cores=3, column_offset=0,
                             row_stride=K, row_offset=0, k_offset=0,
                             weight_dma=weight.dma, w_scale_addr=w_scale.addr)
  finally:
    RK.ROCKCHIP_TASK_PARTS = saved


def main() -> int:
  dev = Device["ROCKCHIP:0"]
  rng = np.random.default_rng(0)
  codes = rng.integers(-127, 128, size=BYTES, dtype=np.int16).astype(np.int8)
  weight = dev.allocate(BYTES)
  dev.allocator._copyin(weight, memoryview(bytearray(codes.tobytes())))
  scales = (np.abs(rng.standard_normal(N)).astype(np.float32) / 127.0)
  w_scale = dev.allocate(N * 4)
  dev.allocator._copyin(w_scale, memoryview(bytearray(scales.tobytes())))
  x = Tensor((np.arange(K, dtype=np.float32) % 97 / 97.0 - 0.5).reshape(1, K),
             device="CPU").contiguous().realize()

  # Build every plan and capture every JIT BEFORE any timed trial: the first call of a plan pays
  # quantise, a cache sync and a compile, and that must not land in a measured step. A TinyJit takes
  # exactly one argument here: `_prepare_jit_inputs` treats every argument as a JIT input and a plan is
  # not a `Tensor` (AttributeError on `.uop.is_realized`), so `(lambda p: lambda xx: p(xx))(plan)`
  # binds the plan instead of leaving it to a default argument.
  jits, plans = {}, {}
  for arm in ARMS:
    plan = plans[arm] = plan_for(dev, arm, weight, w_scale)
    jits[arm] = TinyJit((lambda p: lambda xx: p(xx))(plan))
    jits[arm](x).realize()
    got = plan.key.parts
    want = RK.round_up_parts(N, arm) if arm else None
    print(f"arm {str(arm):>5}: tasks={plan.key.tasks} mask={plan.key.core_mask} parts={got}", flush=True)
    if want is not None and got != want:
      raise SystemExit(f"arm {arm} emitted {got}, expected {want}: the knob did not take")

  # ABBA over the arms: A,B,C,C,B,A per round, so a warm-up or cool-down ramp is shared.
  samples: dict[int | None, list[float]] = {arm: [] for arm in ARMS}
  submits: dict[int | None, list[float]] = {arm: [] for arm in ARMS}
  for _ in range(REPS):
    for arm in (*ARMS, *reversed(ARMS)):
      s0, w0 = dev.submit_count, dev.submit_seconds
      jits[arm](x).realize()
      samples[arm].append((dev.submit_seconds - w0) * 1e6)
      submits[arm].append(dev.submit_count - s0)

  print(f"\nm={M} n={N} k={K}  {BYTES/1e6:.2f} MB of weights per call  "
        f"ceiling {BYTES/CEIL/1e3:.1f} us at {CEIL} GB/s")
  print(f"{'arm (TASK_PARTS)':>17}{'tasks':>7}{'submits/call':>14}{'us/call':>9}{'min':>8}{'max':>8}"
        f"{'spread':>8}{'GB/s':>7}{'% ceiling':>11}")
  med = {}
  for arm in ARMS:
    us = st.median(samples[arm])
    med[arm] = us
    lo, hi = min(samples[arm]), max(samples[arm])
    print(f"{str(arm):>17}{plans[arm].key.tasks:>7}{st.median(submits[arm]):>14.0f}{us:>9.1f}{lo:>8.1f}"
          f"{hi:>8.1f}{100*(hi-lo)/us:>7.0f}%{BYTES/us/1e3:>7.1f}{100*BYTES/us/1e3/CEIL:>10.1f}%",
          flush=True)

  lo, hi = BASELINE_US
  base = med[None]
  if not lo <= base <= hi:
    print(f"\nGATE FAILED: the shipped 3-task arm is {base:.1f} us, outside {lo:.0f}-{hi:.0f} us.")
    print("This process is not measuring the configuration 413 us came from (clocks, contention, or a")
    print("different part table). The other arms are NOT comparable and must not be quoted.")
    return 1
  print(f"\nGATE PASSED: shipped 3-task arm {base:.1f} us is inside {lo:.0f}-{hi:.0f} us.")
  # Same-round pairs only: index i of both arms was measured in the same ABBA round.
  for arm in (1280, 2560):
    pairs = list(zip(samples[arm], samples[None]))
    d = med[arm] - base
    print(f"  {arm:>4}-wide vs shipped: {med[arm]:.1f} us ({d:+.1f} us, {100*d/base:+.1f}%)"
          f"  pair wins {sum(a < b for a, b in pairs)}/{len(pairs)}")
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
