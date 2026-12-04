#!/usr/bin/env python3
"""Dump the 128-token fixture's logits with the SDK body on or off, in separate processes.

The plan cache key carries no SDK flag, and `check_sdk_linear.py`'s two arms can land on the same
freed weight address, so its "bitwise" verdict proves nothing. This compares the two
configurations the only way that cannot alias: one process each, logits saved to disk.

  DEV=CPU python extra/rockchip/probe_sdk_logits.py 0 sdk0.npy
  DEV=CPU python extra/rockchip/probe_sdk_logits.py 1 sdk1.npy
"""
from __future__ import annotations
import json, pathlib, sys

HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import thread_split as TS
TS.install()
from tinygrad.llm.kernels import replay_c as RC
RC.install()
import numpy as np
from tinygrad import Tensor
from tinygrad.llm.gguf import gguf_parse
import tinygrad.llm.model as LM
from tinygrad.llm.model import Transformer
from tinygrad.uop.ops import UOp
from kernels.npu import npu_linear as NL

CKPT = "/home/orangepi/vlm-bench/baseline-20261021/checkpoints/Gemma4-E2B/google_gemma-4-E2B-it-Q8_0.gguf"
IDS = pathlib.Path(__file__).resolve().parents[2] / "docs/rknpu/results/ref-gemma4-body/input_ids.json"

on = sys.argv[1] == "1"
out_path = sys.argv[2]
NL.SDK_PREFILL = on
LM.LOGITS_OUT = True
ids = json.loads(IDS.read_text())
assert len(ids) == 128, len(ids)
model, _ = Transformer.from_gguf(CKPT, max_context=512)
NL.fuse_linears(model)
NL.replace_linears(model)
NL.prepare_linears(model)
tp = Tensor([0.0])
prompt = Tensor(ids, dtype="int32").reshape(1, 128)
pos = UOp.variable("start_pos", 0, 150).bind(0)
out = model(prompt, (pos,), tp).realize()
np.save(out_path, out.numpy()[-1])
sdk = sum(1 for pl in NL._FUSED_PLANS.values() if pl.key.tasks == 6 and pl.key.sdk)
big = sum(1 for pl in NL._FUSED_PLANS.values() if pl.key.tasks == 6 and pl.key.n == 12288)
print(f"SDK_PREFILL={on} sdk_marked={sdk} sdk_chain_12288={big} saved={out_path}", flush=True)
