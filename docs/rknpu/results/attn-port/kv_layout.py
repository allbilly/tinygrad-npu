#!/usr/bin/env python3
"""What does the model actually hand `attention()`? shape, strides, and whether a COPY is forced.

Everything else has been inference. This prints the tensor at the call site and the graph a few
candidate bindings produce, so the fix is chosen from strides instead of guessed.

  python docs/rknpu/results/attn-port/kv_layout.py
"""
import sys, pathlib
HERE = pathlib.Path(__file__).resolve().parent
ROOT = HERE.parents[3]
sys.path.insert(0, str(ROOT / "extra/rockchip")); sys.path.insert(0, str(ROOT))
import decode_measure as dm
import thread_split; thread_split.install()
from tinygrad.llm.kernels import replay_c as RC
RC.REPLAY_SOURCE_OUT = None; RC.install()
from tinygrad import Tensor, dtypes
from tinygrad.uop.ops import Ops, UOp
import importlib
AN = importlib.import_module("extra.rockchip.kernels.cpu.attn_native"); sys.modules["attn_native"] = AN
from kernels.npu import npu_linear as NL
from tinygrad.llm.model import Transformer

CKPT = "/home/orangepi/vlm-bench/baseline-20261021/checkpoints/Qwen3.5-4B/Qwen3.5-4B-Q8_0.gguf"
workload = dm.Workload.read(ROOT / "extra/rockchip/oracle-prompt.json")
model, _ = Transformer.from_gguf(CKPT, max_context=dm.CONTEXT)
NL.fuse_linears(model); NL.replace_linears(model); NL.prepare_linears(model)
tp, var = Tensor([0.0]), UOp.variable("start_pos", 0, dm.CONTEXT - 1)

seen = []
shipped = AN.attention
def probe(q, kv, pos):
  if not seen:
    seen.append(1)
    print(f"kv  shape {kv.shape}  strides {kv.uop.strides}  op {kv.uop.op}  dtype {kv.dtype}")
    print(f"q   shape {q.shape}  strides {q.uop.strides}")
    for label, cand in (("reshape(-1)", kv.reshape(-1)),
                        ("reshape(2,KVH,CAP,D)", kv.reshape(2, kv.shape[2], kv.shape[3], kv.shape[4])),
                        ("flatten()", kv.flatten())):
      ops = {u.op for u in cand.uop.toposort()}
      print(f"  {label:<24} shape {tuple(cand.shape)!s:<18} strides {cand.uop.strides}  "
            f"COPY in graph: {Ops.COPY in ops}  RESHAPE: {Ops.RESHAPE in ops}")
  return shipped(q, kv, pos)
AN.attention = probe
import tinygrad.llm.model as M
M.ATTN_KERNEL = True
out = model(Tensor(list(workload.prompt_ids), dtype="int32").reshape(1, -1), (var.bind(0),), tp).realize()
print("probe reached:", bool(seen))
