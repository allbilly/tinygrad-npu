#!/usr/bin/env python3
"""Does the real model actually run the SDK split-row body, and with which dequantise?

`check_sdk_linear.py` says bitwise, but its two arms create their weights in sequence, so the
second arm's buffers can land on the first arm's freed addresses and hit the cached plan - which
makes the comparison vacuous (the plan cache key has no SDK flag). This probe asks the model
itself: build it, run one prefill, then report every fused plan that carries the 6-task SDK chain
and whether its key is marked `sdk` (the flag the dequantise index is emitted from).

  DEV=CPU python extra/rockchip/probe_sdk_state.py
"""
from __future__ import annotations
import hashlib, json, pathlib, sys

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
from kernels.npu import npu_linear as NL
from tinygrad import Device

CKPT = "/home/orangepi/vlm-bench/baseline-20261021/checkpoints/Gemma4-E2B/google_gemma-4-E2B-it-Q8_0.gguf"
IDS = pathlib.Path(__file__).resolve().parents[2] / "docs/rknpu/results/ref-gemma4-body/input_ids.json"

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
print("logits_sha256_16", hashlib.sha256(out.numpy()[-1].tobytes()).hexdigest()[:16], flush=True)

rows = []
for pl in NL._FUSED_PLANS.values():
  k = pl.key
  rows.append((k.tasks, k.sdk, k.m, k.m_rows, k.n, k.k, k.raw_out))
from collections import Counter
print("plan inventory (tasks, sdk, m, m_rows, n, k, raw_out) -> count")
for key, count in sorted(Counter(rows).items(), key=lambda e: (-e[0][0], e[0][4])):
  print(f"  {key} -> {count}")
sdk6 = [r for r in rows if r[0] == 6]
print(f"6-task plans: {len(sdk6)}, of which key.sdk=True: {sum(1 for r in sdk6 if r[1])}")
