#!/usr/bin/env python3
"""Name the Python call site of one generated kernel during a real prefill.

`E_524288_3` costs 30.4 ms over 20 calls in `prefill_sites.py` and survives the FFN pack, so it is
not the activation; the replay source is address-encoded and cannot name it. `exec_kernel` sees
every call with its kernel name, so bracketing it and printing the Python stack gives the producer.

  TRACE_KERNEL=E_524288_3 DEV=CPU python extra/rockchip/trace_kernel.py
"""
from __future__ import annotations
import json, os, pathlib, sys, traceback

HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import thread_split as TS
TS.install()
from tinygrad.llm.kernels import replay_c as RC
RC.install()
from tinygrad import Tensor
from tinygrad.llm.gguf import gguf_parse
from tinygrad.llm.model import Transformer
from tinygrad.uop.ops import UOp
import tinygrad.engine.realize as RZ
from kernels.npu import npu_linear as NL

WANT = os.environ.get("TRACE_KERNEL", "E_524288_3")
CKPT = "/home/orangepi/vlm-bench/baseline-20261021/checkpoints/Gemma4-E2B/google_gemma-4-E2B-it-Q8_0.gguf"
IDS = pathlib.Path(__file__).resolve().parents[2] / "docs/rknpu/results/ref-gemma4-body/input_ids.json"

orig = RZ.exec_kernel
seen: dict[str, int] = {}

def wrapped(ctx, call, ast, devices=None):
  name = getattr(ast.arg, "name", "") or ""
  if WANT and name.startswith(WANT):
    seen[name] = seen.get(name, 0) + 1
    if seen[name] <= 2:
      print(f"\n=== {name}  call #{seen[name]}  bufs {[b.size if b is not None else None for b in RZ.get_call_arg_uops(call)[0]]}", flush=True)
      for line in traceback.format_stack(limit=14)[:-1]:
        print("   ", line.strip().splitlines()[0], flush=True)
  return orig(ctx, call, ast, devices)

sites: list = []
RZ.exec_kernel = wrapped

ids = json.loads(IDS.read_text())
model, _ = Transformer.from_gguf(CKPT, max_context=512)
NL.fuse_linears(model)
NL.replace_linears(model)
NL.prepare_linears(model)
tp = Tensor([0.0])
prompt = Tensor(ids, dtype="int32").reshape(1, 128)
pos = UOp.variable("start_pos", 0, 150).bind(0)
model(prompt, (pos,), tp).realize()
print("\ncounts", seen, flush=True)
