#!/usr/bin/env python3
"""Does one decode token invoke 32 Linears of shape (2560,4096) or 96?

The capture says 96 submits of `rockchip_linear_1_2560_4096` per token with 3 tasks each. That is
consistent with 32 Linears x 3 n-parts x 3 cores, but it is also consistent with 96 Linears. The
difference decides whether the biggest row has 3x redundant launches or none.

This counts Python-level `NPULinear.__call__` per weight shape in exactly one decode step, next to
the driver's own submit counter for the same step. No code change to the model; the wrapper only
counts.

  make -C docs/rknpu count-calls     (or DEV=CPU:CLANG .venv/bin/python <this>)
"""
from __future__ import annotations
import collections, sys, pathlib
HERE = pathlib.Path(__file__).resolve().parent
ROOT = HERE.parents[3]
sys.path.insert(0, str(ROOT / "extra/rockchip")); sys.path.insert(0, str(ROOT))
import decode_measure as dm
from tinygrad import Device, Tensor
from tinygrad.llm.model import Transformer
from tinygrad.uop.ops import UOp
from kernels.npu import npu_linear as NL

CKPT = "/home/orangepi/vlm-bench/baseline-20261021/checkpoints/Qwen3.5-4B/Qwen3.5-4B-Q8_0.gguf"
workload = dm.Workload.read(ROOT / "extra/rockchip/oracle-prompt.json")
ids = list(workload.prompt_ids)
model, _ = Transformer.from_gguf(CKPT, max_context=dm.CONTEXT)
NL.fuse_linears(model); NL.replace_linears(model); NL.prepare_linears(model)

calls: collections.Counter = collections.Counter()
_orig = NL.NPULinear.__call__
def counted(self, x):
  # A fused Linear (`_cat_linears`) may carry no single `weight`, so key on what exists rather than
  # assuming a shape: the first run died on `self.weight is None` for `attn_qkv_gate`.
  w = getattr(self, "weight", None)
  key = tuple(w.shape) if hasattr(w, "shape") else ("fused", type(self).__name__)
  calls[key] += 1
  return _orig(self, x)
NL.NPULinear.__call__ = counted

tp, var = Tensor([0.0]), UOp.variable("start_pos", 0, dm.CONTEXT - 1)
out = model(Tensor(ids, dtype="int32").reshape(1, -1), (var.bind(0),), tp).realize()
for i in range(3):
  out = model(out, (var.bind(len(ids) + i),), tp).realize()

dev = Device["ROCKCHIP"]
calls.clear()
s0, t0 = dev.submit_count, dev.task_count
out = model(out, (var.bind(len(ids) + 3),), tp).realize()
subs, tasks = dev.submit_count - s0, dev.task_count - t0

print(f"one decode step: {sum(calls.values())} NPULinear calls, {subs} submits, {tasks} tasks")
print(f"{'weight shape (n,k)':<18}{'calls':>6}{'submits/GEMM':>14}{'tasks/GEMM':>12}")
for shape, n in sorted(calls.items(), key=lambda kv: -kv[1]):
  print(f"{str(shape):<18}{n:>6}{subs and '':>14}{'':>12}")
n2560 = sum(v for k, v in calls.items() if k == (2560, 4096))
print(f"\n(2560,4096) Linears invoked: {n2560}   -> 96 submits would be {96/max(n2560,1):.1f} per Linear")
