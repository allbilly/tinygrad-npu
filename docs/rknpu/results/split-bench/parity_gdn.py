#!/usr/bin/env python3
"""Greedy token parity for the fused GDN norm+gate: one process, 16 tokens, on vs off."""
import sys, pathlib
HERE = pathlib.Path(__file__).resolve().parent
ROOT = HERE.parents[3]
sys.path.insert(0, str(ROOT / "extra/rockchip")); sys.path.insert(0, str(ROOT))
import decode_measure as dm
import tinygrad.llm.model as M
from tinygrad import Tensor
from tinygrad.llm.model import Transformer
from tinygrad.uop.ops import UOp
from kernels.npu import npu_linear as NL
CKPT = "/home/orangepi/vlm-bench/baseline-20261021/checkpoints/Qwen3.5-4B/Qwen3.5-4B-Q8_0.gguf"
w = dm.Workload.read(ROOT / "extra/rockchip/oracle-prompt.json")
model, _ = Transformer.from_gguf(CKPT, max_context=dm.CONTEXT)
NL.fuse_linears(model); NL.replace_linears(model); NL.prepare_linears(model)
tp, var = Tensor([0.0]), UOp.variable("start_pos", 0, dm.CONTEXT - 1)
PRE = Tensor(list(w.prompt_ids), dtype="int32").reshape(1, -1)

def run(fused: bool) -> list[int]:
  M.GDN_FUSED = fused
  model.prefill_jit.reset(); model.rollout_jit.reset()
  out = model(PRE, (var.bind(0),), tp).realize()
  ids = [int(out.item())]
  for i in range(15):
    out = model(out, (var.bind(len(w.prompt_ids) + i),), tp).realize()
    ids.append(int(out.item()))
  return ids

a = run(True); b = run(False)
same = a == b
print(f"fused  {a}")
print(f"stock  {b}")
print(f"GATE {'PASS' if same else 'FAIL'}: {sum(x==y for x,y in zip(a,b))}/16 tokens identical")
sys.exit(0 if same else 1)
