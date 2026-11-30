#!/usr/bin/env python3
"""One gemma4 prefill, with the fused Linear's per-geometry device time read from fused_stats.

Why: the row's 277.7 ms of prefill device time is a total. Which projection family spends it,
and how many tasks each submit carries, is what decides whether a geometry port can close the
60.4 ms gap, and it cannot be read from the fused call *wall* (that includes quantise, syncs and
dequantise).

`npu_linear._SHAPE_IDS` maps gemma4's (n,k) families to stats slots: [16+i] driver NPU-busy ns,
[56+i] call count (see `_fused_source`, `shape_slot`). The prompt is the row's own 128-token
fixture so the geometry is the row's; that check is asserted (M519).

  DEV=CPU python extra/rockchip/prefill_gemma.py [trials]
"""
from __future__ import annotations
import pathlib, statistics as st, sys, time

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
import npu_linear as NL
from tinygrad import Device

CKPT = "/home/orangepi/vlm-bench/baseline-20261021/checkpoints/Gemma4-E2B/google_gemma-4-E2B-it-Q8_0.gguf"
PROMPT = pathlib.Path(__file__).resolve().parents[2] / "docs/rknpu/results/ref-gemma4-body/prompt128.txt"
TEMP = pathlib.Path("/sys/class/thermal/thermal_zone0/temp")
TRIALS = int(sys.argv[1]) if len(sys.argv) > 1 else 3

import json
# The row's own 128 input ids (the fixture the reference cell used). Re-tokenising text is
# not needed and this tree's GGUF lacks tokenizer.ggml.pre, so ids come from the fixture (M519).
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
import hashlib
_out = model(prompt, (pos,), tp).realize()   # capture + first run
# Logits digest: the only gate that can tell a correct tail layout from a plausible one.
print("logits_sha256_16", hashlib.sha256(_out.numpy()[-1].tobytes()).hexdigest()[:16], flush=True)

hw = Device["ROCKCHIP:0"].hw
names = {slot: f"n={n},k={k}" for (n, k), slot in NL._SHAPE_IDS.items() if slot >= 15}
ts = []
for _ in range(TRIALS):
    t0 = float(TEMP.read_text()) / 1000
    base = ([int(hw.fused_stats[7]), int(hw.fused_stats[4]), int(hw.fused_stats[6])]
            + [int(hw.fused_stats[16 + s]) for s in names]
            + [int(hw.fused_stats[56 + s]) for s in names])
    a = time.perf_counter()
    model(prompt, (pos,), tp).realize()
    wall = (time.perf_counter() - a) * 1e3
    after = ([int(hw.fused_stats[7]), int(hw.fused_stats[4]), int(hw.fused_stats[6])]
             + [int(hw.fused_stats[16 + s]) for s in names]
             + [int(hw.fused_stats[56 + s]) for s in names])
    ts.append(wall)
    print(f"    pool hits qz {int(hw.fused_stats[3])} dq {int(hw.fused_stats[13])} "
          f"(PARALLEL_DEQUANT={NL.PARALLEL_DEQUANT}, pool={hex(NL._pool_addr() or 0)})", flush=True)
    print(f"  trial {len(ts)}: prefill {wall:.1f} ms  temp {t0:.1f} C", flush=True)
    print(f"    total device {(after[0] - base[0]) / 1e6:.2f} ms, quantise {(after[1] - base[1]) / 1e6:.2f} ms, "
          f"dequantise {(after[2] - base[2]) / 1e6:.2f} ms", flush=True)
    for i, s in enumerate(sorted(names)):
        d_hw = (after[3 + i] - base[3 + i]) / 1e6
        d_calls = after[3 + len(names) + i] - base[3 + len(names) + i]
        if d_calls:
            print(f"    {names[s]:14} calls {d_calls:4}  hw {d_hw:8.2f} ms  {d_hw / d_calls:6.3f} ms/call", flush=True)
print(f"median prefill {st.median(ts):.1f} ms  trials {[round(x, 1) for x in ts]}")
