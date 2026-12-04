#!/usr/bin/env python3
"""Name the kernel that faults in deepseekocr-3b's decode, by printing each segment name as it runs.

dump_decode_kernels.py refuses this checkpoint and census_model dies before printing its table, so the name has to
survive the crash: one kernel per segment (MAX_CALLS_PER_SEG=1) and a flush before each segment runs means the last
printed line is the faulting one.

  DEV=CPU HALF=1 JIT=1 CAPTURING=1 PARALLEL=0 .venv/bin/python extra/rockchip/probe_dsocr_crash.py <ckpt>
"""
import sys, pathlib
HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import decode_measure as dm  # noqa: E402
import thread_split  # noqa: E402
thread_split.install()
from tinygrad.llm.kernels import replay_c as RC  # noqa: E402
RC.install()
RC.MAX_CALLS_PER_SEG = 1          # one kernel per compiled segment, so its name is the kernel
_orig = RC.Compiled.run
def _run(self, ctx, opaque):
  for kind, payload in self.plan:
    if kind == "c": print(f"SEG {payload}", flush=True)
  return _orig(self, ctx, opaque)
RC.Compiled.run = _run
from tinygrad import Tensor  # noqa: E402
from tinygrad.llm.model import Transformer  # noqa: E402
from tinygrad.uop.ops import UOp  # noqa: E402
from kernels.npu import npu_linear as NL  # noqa: E402

ids = list(dm.Workload.read(HERE / "oracle-prompt.json").prompt_ids)[:2]
model, _ = Transformer.from_gguf(sys.argv[1], max_context=dm.CONTEXT)
NL.fuse_linears(model); NL.replace_linears(model); NL.prepare_linears(model)
tp, var = Tensor([0.0]), UOp.variable("start_pos", 0, dm.CONTEXT - 1)
model(Tensor(ids, dtype="int32").reshape(1, len(ids)), (var.bind(0),), tp).realize()
print("=== prefill done, decode next ===", flush=True)
for k in range(4):
  print(f"=== decode step {k} ===", flush=True)
  out = model(Tensor([ids[-1]], dtype="int32").reshape(1, 1), (var.bind(len(ids) + k),), tp).realize()
  _ = out.item()
print("=== decode done ===", flush=True)
