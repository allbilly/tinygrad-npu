#!/usr/bin/env python3
"""Who builds the decode elementwise kernels?

Five compile-time hooks never see `E_1024_4` / `E_2_16_32_4`, although those kernels execute every
decode step. So the question is no longer *which compile entry*: it is whether the PROGRAM ever
passes through `pm_to_program` at all. This replaces that pattern matcher with wrappers that print a
stack trace the first time a matching program is rewritten, which answers it from the call stack
rather than from another guess.

  DEV=CPU:CLANG python docs/rknpu/results/split-bench/probe_program.py
"""
import sys, traceback, pathlib
HERE = pathlib.Path(__file__).resolve().parent
ROOT = HERE.parents[3]
sys.path.insert(0, str(ROOT / "extra/rockchip")); sys.path.insert(0, str(ROOT))
import decode_measure as dm
import thread_split as TS
TS.install()

import tinygrad.codegen as CG

WANT = ("E_1024_4", "E_2_16_32_4", "r_16_32_4")
seen: set[str] = set()
_gr = CG.graph_rewrite

def gr(prg, pm, **kw):
  # Fire on the codegen rewrite that linearises, renders and compiles a PROGRAM. A hit proves the
  # kernel goes through pm_to_program; a miss proves it arrives already carrying SOURCE+BINARY.
  name = getattr(getattr(prg, "arg", None), "function_name", "") or ""
  if pm is CG.pm_to_program and any(w in name for w in WANT) and name not in seen:
    seen.add(name)
    print(f"\n=== codegen rewrite for {name} (stage {kw.get('name')})", flush=True)
    traceback.print_stack(limit=12)
  return _gr(prg, pm, **kw)

CG.graph_rewrite = gr
print("graph_rewrite hooked", flush=True)

from tinygrad import Tensor
from tinygrad.llm.model import Transformer
from tinygrad.uop.ops import UOp
from kernels.npu import npu_linear as NL

CKPT = "/home/orangepi/vlm-bench/baseline-20261021/checkpoints/Qwen3.5-4B/Qwen3.5-4B-Q8_0.gguf"
workload = dm.Workload.read(ROOT / "extra/rockchip/oracle-prompt.json")
model, _ = Transformer.from_gguf(CKPT, max_context=dm.CONTEXT)
NL.fuse_linears(model); NL.replace_linears(model); NL.prepare_linears(model)
tp, var = Tensor([0.0]), UOp.variable("start_pos", 0, dm.CONTEXT - 1)
out = model(Tensor(list(workload.prompt_ids), dtype="int32").reshape(1, -1), (var.bind(0),), tp).realize()
for i in range(3):
  out = model(out, (var.bind(len(workload.prompt_ids) + i),), tp).realize()
print(f"\nprograms seen through pm_to_program: {sorted(seen) or 'NONE'}")
print(f"transform HITS: {TS.HITS or 'NONE'}")
