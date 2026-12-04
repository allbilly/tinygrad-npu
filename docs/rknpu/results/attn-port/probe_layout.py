#!/usr/bin/env python3
"""Which binding of the KV cache schedules no 1M-element copy?

`attention()` receives `assigned_kv` = transpose(0,1) of the (2,1,KVH,CAP,D) cache buffer, so the
flat binding materialises an fp16 copy of the whole cache (E_262144_4, 436-char source, 8 per
token). Transposing it back is a no-op on B=1 memory, so the binding may become a pure view.

Runs one traced decode step per candidate in one process and prints every kernel name that contains
the cache's element count. Model load dominates; ~90 s.

  python docs/rknpu/results/attn-port/probe_layout.py
"""
import collections, re, sys, pathlib
HERE = pathlib.Path(__file__).resolve().parent
ROOT = HERE.parents[3]
sys.path.insert(0, str(ROOT / "extra/rockchip")); sys.path.insert(0, str(ROOT))
import decode_measure as dm
ANSI = re.compile(r"\x1b\[[0-9;]*m")
import thread_split; thread_split.install()
from tinygrad.llm.kernels import replay_c as RC
RC.REPLAY_SOURCE_OUT = None; RC.MAX_CALLS_PER_SEG = 1; RC.install()
from tinygrad import Tensor, dtypes
from tinygrad.uop.ops import UOp
import importlib
AN = importlib.import_module("extra.rockchip.kernels.cpu.attn_native"); sys.modules["attn_native"] = AN
from kernels.npu import npu_linear as NL
from tinygrad.llm.model import Transformer

CKPT = "/home/orangepi/vlm-bench/baseline-20261021/checkpoints/Qwen3.5-4B/Qwen3.5-4B-Q8_0.gguf"
workload = dm.Workload.read(ROOT / "extra/rockchip/oracle-prompt.json")
ids = list(workload.prompt_ids)
model, _ = Transformer.from_gguf(CKPT, max_context=dm.CONTEXT)
NL.fuse_linears(model); NL.replace_linears(model); NL.prepare_linears(model)
tp, var = Tensor([0.0]), UOp.variable("start_pos", 0, dm.CONTEXT - 1)
PRE = Tensor(ids, dtype="int32").reshape(1, len(ids))
SHIPPED = AN.attention
CACHE_ELEMS4 = (2 * 4 * dm.CONTEXT * 256) // 4   # 262144 float4 groups

def step(tok, pos): return model(Tensor([tok], dtype="int32").reshape(1, 1), (var.bind(pos),), tp)

def census() -> collections.Counter:
  trace = []
  RC.CALL_TRACE = (trace, lambda: (0.0, 0, 0))
  try: step(107, len(ids) + 5).realize()
  finally: RC.CALL_TRACE = None
  return collections.Counter(ANSI.sub("", c.name) for c in trace)

for label, wrap in (("A  as-is (kv as passed)", lambda q, kv, pos: SHIPPED(q, kv, pos)),
                    ("B  kv.transpose(0,1) first", lambda q, kv, pos: SHIPPED(q, kv.transpose(0, 1), pos))):
  AN.attention = wrap
  model.prefill_jit.reset(); model.rollout_jit.reset()
  model(PRE, (var.bind(0),), tp).realize()
  for i in range(3): step(100 + i, len(ids) + i).realize()
  c = census()
  hits = {k: v for k, v in c.items() if str(CACHE_ELEMS4) in k}
  print(f"{label}: calls {sum(c.values())}  kernels {len(c)}  cache-element kernels: {hits}", flush=True)
  print(f"   attention row: {[(k, v) for k, v in c.items() if 'attn' in k]}", flush=True)
