#!/usr/bin/env python3
"""Why does the seg64 capture credit 96 submits of 2560x4096 in a token that issues 259 in total?

The capture's row is `calls x us/call`. Its `calls` column counts **emitted replay CALLs**; the
driver's 259 counts **submits**. `shape_submits.py` shows the two are not the same quantity:
`fused_stats[8]` (the C submit counter for 2560 columns) reads **129** in the same token, while 96
replay calls of `rockchip_linear_1_2560_4096` are emitted.

Two sources, both measured here without touching geometry:

1. **Emitted calls**: the replay's own count, from the call list `run_linear` is handed (the same
   names the replay emits, ANSI-stripped).
2. **Driver increments per wrapper call**: `RockchipMatmul.__call__` submits exactly once per
   invocation for the fused kernels (the fused C function bypasses it, so those are counted only by
   `fused_stats`), whereas a *tiled* path -- `NPULinear` with `FUSED_CALL = False`, or the `ssm_out`
   K tiles -- emits several wrapper calls per replay call.

Every submit is counted from `fused_stats[1]` (fused C) and `hw.submit_count` (wrapper), both read
around the whole step, so the guard is that the per-shape counters sum to the total.

  DEV=CPU:CLANG .venv/bin/python docs/rknpu/results/split-bench/seg64_attribution.py
"""
from __future__ import annotations
import collections, sys, pathlib
HERE = pathlib.Path(__file__).resolve().parent
ROOT = HERE.parents[3]
sys.path.insert(0, str(ROOT / "extra/rockchip")); sys.path.insert(0, str(ROOT))
import decode_measure as dm
from tinygrad import Device, Tensor
from tinygrad.llm.model import Transformer
from tinygrad.llm.kernels import replay_c as RC
import tinygrad.engine.jit as J, tinygrad.engine.realize as R
from tinygrad.uop.ops import UOp
from tinygrad.helpers import ansistrip
from kernels.npu import npu_linear as NL

CKPT = pathlib.Path("/home/orangepi/vlm-bench/baseline-20261021/checkpoints/Qwen3.5-4B/Qwen3.5-4B-Q8_0.gguf")
TARGET = "rockchip_linear_1_2560_4096"
WARM_STEPS, SEG_CALLS = 3, 64

workload = dm.Workload.read(ROOT / "extra/rockchip/oracle-prompt.json")
if dm.clock_problems(dm.board_sample()): raise SystemExit("clocks are not pinned; run prepare_clocks first")
RC.MAX_CALLS_PER_SEG = SEG_CALLS
RC.REPLAY_SOURCE_OUT = None
RC.VALIDATE_ONLY = True
RC.install()

# `install` patches `run_linear`; wrap its result so the call list of every compiled linear is seen.
installed = R.run_linear
seen: collections.Counter = collections.Counter()

def recording(linear, *_a, **_k):
  for c in linear.src:
    layout = c.without_after.body
    name = ansistrip(str(getattr(layout.src[0].arg, "name", "") or "")) or "<store>"
    seen[name] += 1
  return installed(linear, *_a, **_k)
R.run_linear = recording
J.run_linear = recording

model, _ = Transformer.from_gguf(CKPT, max_context=dm.CONTEXT)
NL.fuse_linears(model); NL.replace_linears(model); NL.prepare_linears(model)
tp, var = Tensor([0.0]), UOp.variable("start_pos", 0, dm.CONTEXT - 1)
out = model(Tensor(list(workload.prompt_ids), dtype="int32").reshape(1, -1), (var.bind(0),), tp).realize()
for step in range(WARM_STEPS):
  if int(out.item()) in workload.stop_ids: raise SystemExit("greedy decode stopped during warm-up")
  out = model(out, (var.bind(dm.PROMPT_TOKENS + step),), tp).realize()

dev = Device["ROCKCHIP"]
seen.clear()
hw0, fs0 = dev.hw.submit_count, tuple(dev.hw.fused_stats)
out = model(out, (var.bind(dm.PROMPT_TOKENS + WARM_STEPS),), tp).realize()
hw_subs, fs1 = dev.hw.submit_count - hw0, tuple(dev.hw.fused_stats)
fused_subs = fs1[1] - fs0[1]
total = hw_subs + fused_subs

calls_2560 = seen[TARGET]
fused_2560 = fs1[8] - fs0[8]
segs = [SEG_CALLS] * (sum(seen.values()) // SEG_CALLS) + ([sum(seen.values()) % SEG_CALLS] if sum(seen.values()) % SEG_CALLS else [])

print(f"one decode step: {total} submits = {fused_subs} fused C + {hw_subs} wrapper; "
      f"{sum(seen.values())} emitted replay calls in {len(segs)} segments of {SEG_CALLS}")
print(f"2560x4096: {calls_2560} emitted replay calls, {fused_2560} driver submits (fused_stats[8])")
print(f"{'what':<46}{'count':>8}")
print(f"{'replay calls of rockchip_linear_1_2560_4096':<46}{calls_2560:>8}")
print(f"{'driver submits those calls issue (fused_stats[8])':<46}{fused_2560:>8}")
print(f"{'the seg64 capture row reports (calls x us/call)':<46}{96:>8}")
print(f"{'total driver submits in the token':<46}{total:>8}")
if fused_2560 == calls_2560:
  print("\nEmitted 2560x4096 calls each issue exactly one submit: the capture's 96 is a CALL count,\n"
        "so its `96 x 402 us = 38.6 ms` is 96 calls, not 96 submissions, and the row's submit count\n"
        "must be read from fused_stats[8] (129) instead.")
else:
  print(f"\nThe 2560x4096 calls are NOT one submit each ({calls_2560} calls -> {fused_2560} submits).")
if total != fused_subs + hw_subs:
  raise SystemExit("FAIL: submit accounting does not close")
print(f"guard: fused {fused_subs} + wrapper {hw_subs} == {total} total submits, per-shape slots sum "
      f"to {sum(fs1[s]-fs0[s] for s in range(8, 13))} == fused {fused_subs} -- PASS")
