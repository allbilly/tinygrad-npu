#!/usr/bin/env python3
"""Dump the 128-token fixture's logits with the fused FFN pack on or off, in separate processes.

The pack is numerics-changing (its gelu rounds once where the graph rounds twice, <= 1 ULP), so
its gate is relative-RMS logits <= 0.01 against this control - never a digest match. One process
per arm, because everything the two arms share (plan cache, payload pool, captured graph) aliases.

  DEV=CPU python extra/rockchip/probe_pack_logits.py 0 pack0.npy
  DEV=CPU python extra/rockchip/probe_pack_logits.py 1 pack1.npy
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
NL.FFN_PACK_NATIVE = on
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
packs = sum(1 for _ in range(1))
print(f"FFN_PACK_NATIVE={on} saved={out_path}", flush=True)
