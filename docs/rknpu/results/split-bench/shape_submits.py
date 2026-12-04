#!/usr/bin/env python3
"""How many submits does each weight shape actually issue in one decode step?

The per-kernel capture attributes 96 submits to the 32 Linears of 2560x4096 (3 per GEMM), which is
what `delta-rows.md` uses for the largest row (+5.72 ms). A driver-level count of the same step is
about one submit per Linear, which would make the row +1.7 ms and leave the capture's number as an
artifact of segmenting. A capture `calls` count cannot settle this: it is what the replay emitted,
not what the driver accepted.

So count in the generated C, next to the existing `stats[1] += 1`. `_fused_source` picks a slot from
the plan's host Linear width (fused_stats[8]=2560, [9]=9216, [10]=24576, [11]=10240, [12]=other), so
the per-shape counters are accumulated by the same instruction stream that submits. This runs the
plain (uncaptured) eager-forward path, one measured step, 3 warm-ups, and prints the deltas beside
`dev.submit_count` and `dev.task_count`.

  make -C docs/rknpu shape-submits
"""
from __future__ import annotations
import sys, pathlib
HERE = pathlib.Path(__file__).resolve().parent
ROOT = HERE.parents[3]
sys.path.insert(0, str(ROOT / "extra/rockchip")); sys.path.insert(0, str(ROOT))
import decode_measure as dm
from tinygrad import Device, Tensor
from tinygrad.llm.model import Transformer
from tinygrad.uop.ops import UOp
from kernels.npu import npu_linear as NL

CKPT = pathlib.Path("/home/orangepi/vlm-bench/baseline-20261021/checkpoints/Qwen3.5-4B/Qwen3.5-4B-Q8_0.gguf")
# Slot -> host Linear output width. `other` is everything else: 64, 1024, 4096, and the 2048-wide
# gate/up pieces of a 24576-column tile, which are pieces of a fuse rather than Linears of their own.
SHAPES = ((8, 2560), (9, 9216), (10, 24576), (11, 10240), (12, "other (64/1024/4096/gate-up pieces)"))
SHAPE_SLOTS = tuple(slot for slot, _ in SHAPES)
WARM_STEPS = 3

workload = dm.Workload.read(ROOT / "extra/rockchip/oracle-prompt.json")
if dm.clock_problems(dm.board_sample()): raise SystemExit("clocks are not pinned; run prepare_clocks first")
model, _ = Transformer.from_gguf(CKPT, max_context=dm.CONTEXT)
NL.fuse_linears(model); NL.replace_linears(model); NL.prepare_linears(model)

tp, var = Tensor([0.0]), UOp.variable("start_pos", 0, dm.CONTEXT - 1)
out = model(Tensor(list(workload.prompt_ids), dtype="int32").reshape(1, -1), (var.bind(0),), tp).realize()
for step in range(WARM_STEPS):
  if int(out.item()) in workload.stop_ids: raise SystemExit("greedy decode stopped during warm-up")
  out = model(out, (var.bind(dm.PROMPT_TOKENS + step),), tp).realize()

dev = Device["ROCKCHIP"]
fs0 = tuple(dev.hw.fused_stats)
subs0, tasks0 = dev.submit_count, dev.task_count
out = model(out, (var.bind(dm.PROMPT_TOKENS + WARM_STEPS),), tp).realize()
fs1 = tuple(dev.hw.fused_stats)
subs, tasks = dev.submit_count - subs0, dev.task_count - tasks0

per_shape = {slot: fs1[slot] - fs0[slot] for slot in SHAPE_SLOTS}
fused_subs, fused_tasks = fs1[1] - fs0[1], fs1[2] - fs0[2]
fused_ms, fused_hw_ms = (fs1[0] - fs0[0]) * 1e-6, (fs1[7] - fs0[7]) * 1e-6

print(f"one decode step, {WARM_STEPS} warm-ups, prompt {dm.PROMPT_TOKENS} tokens: "
      f"{subs} submits, {tasks} tasks (dev counters)")
print(f"{'weight shape (columns)':<42}{'fused submits':>15}")
for slot, name in SHAPES:
  print(f"{str(name):<42}{per_shape[slot]:>15}")
print(f"{'sum of shape slots':<42}{sum(per_shape.values()):>15}")
print(f"{'fused total (slot 1)':<42}{fused_subs:>15}")
print(f"{'fused tasks (slot 2)':<42}{fused_tasks:>15}")
print(f"{'non-fused submits':<42}{subs - fused_subs:>15}")
print(f"{'non-fused tasks':<42}{tasks - fused_tasks:>15}")
# Device time only, never the fused wall: the fused call also holds quantise, two cache syncs and
# the dequantise, which `npu_linear._fused_source` times separately in slots 4, 5 and 6.
if fused_subs:
  print(f"device time: {fused_ms / fused_subs * 1e3:.1f} us/submit (stats[0]/submits), "
        f"{fused_hw_ms / fused_subs * 1e3:.1f} us/submit NPU-busy (stats[7]), "
        f"{fused_ms:.3f} ms total over all shapes")

if sum(per_shape.values()) != fused_subs:
  raise SystemExit(f"FAIL: shape slots sum to {sum(per_shape.values())}, fused total is {fused_subs}")
if fused_subs > subs:
  raise SystemExit(f"FAIL: fused submits {fused_subs} exceed total submits {subs}")
if fused_tasks > tasks:
  raise SystemExit(f"FAIL: fused tasks {fused_tasks} exceed total tasks {tasks}")
print("guard: shape slots == fused total <= total submits, fused tasks <= total tasks -- PASS")
