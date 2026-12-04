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
from kernels.npu import npu_linear as NL
from tinygrad import Device

CKPT = "/home/orangepi/vlm-bench/baseline-20261021/checkpoints/Gemma4-E2B/google_gemma-4-E2B-it-Q8_0.gguf"
PROMPT = pathlib.Path(__file__).resolve().parents[2] / "docs/rknpu/results/ref-gemma4-body/prompt128.txt"
TEMP = pathlib.Path("/sys/class/thermal/thermal_zone0/temp")
TRIALS = int(sys.argv[1]) if len(sys.argv) > 1 else 3
#: `--pack=<mode>`: the FFN pack arm. `off` is the shipped path; `onepass` is the in-C pack with the
#: serial shipped loop; `batch4` adds the four-row loop and the four-way pool. These are module
#: switches that change the emitted source, so they must be set before the model's capture.
#: `shipped` leaves the module constants alone.
PACK = (sys.argv[2] if len(sys.argv) > 2 else "shipped").removeprefix("--pack=")

import json
# The row's own 128 input ids (the fixture the reference cell used). Re-tokenising text is
# not needed and this tree's GGUF lacks tokenizer.ggml.pre, so ids come from the fixture (M519).
IDS = pathlib.Path(__file__).resolve().parents[2] / "docs/rknpu/results/ref-gemma4-body/input_ids.json"
ids = json.loads(IDS.read_text())
assert len(ids) == 128, len(ids)
if PACK == "shipped":
    pass
elif PACK == "off":
    # Explicit: `FFN_PACK_NATIVE` now ships True, so "off" must say so rather than inherit it.
    NL.FFN_PACK_NATIVE = False
else:
    NL.FFN_PACK_NATIVE = True
    NL.PACK_ONEPASS = True
    NL.PACK_POOL = PACK == "batch4"
    NL.PACK_BATCH4 = PACK == "batch4"
print(f"[pack] mode={PACK} FFN_PACK_NATIVE={NL.FFN_PACK_NATIVE} batch4={NL.PACK_BATCH4} "
      f"pool={NL.PACK_POOL}", flush=True)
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
names = {slot: (n, k) for (n, k), slot in NL._SHAPE_IDS.items() if slot >= 15}
# The output row count m is not in the slot key, so it comes from the same graph's kernel names in
# the site log rather than from an assumption: `rockchip_linear_{m}_{n}_{k}` for the same (n,k).
_site = pathlib.Path(__file__).resolve().parents[2] / "docs/rknpu/results/gemma4-prefill-sites/run-sdk.log"
ROWS = {}
if _site.exists():
    import re
    for mm in re.finditer(r"^rockchip_linear_(\d+)_(\d+)_(\d+)\s+[\d.]+\s+(\d+)", _site.read_text(), re.M):
        ROWS[(int(mm[2]), int(mm[3]))] = (int(mm[1]), int(mm[4]))
SLOTS = (16, 32, 40, 48, 56)   # device, quantise, sync, dequantise, calls

def snap():
    return [[int(hw.fused_stats[base + s]) for s in surface] for base in SLOTS]

surface = sorted(names)
ts = []
for _ in range(TRIALS):
    t0 = float(TEMP.read_text()) / 1000
    g0 = [int(hw.fused_stats[i]) for i in (7, 4, 6)]
    base = snap()
    a = time.perf_counter()
    model(prompt, (pos,), tp).realize()
    wall = (time.perf_counter() - a) * 1e3
    after = snap()
    g1 = [int(hw.fused_stats[i]) for i in (7, 4, 6)]
    ts.append(wall)
    d = [{s: (after[i][j] - base[i][j]) for j, s in enumerate(surface)} for i in range(5)]
    print(f"    pool hits qz {int(hw.fused_stats[3])} dq {int(hw.fused_stats[13])} "
          f"(PARALLEL_DEQUANT={NL.PARALLEL_DEQUANT}, pool={hex(NL._pool_addr() or 0)})", flush=True)
    print(f"  trial {len(ts)}: prefill {wall:.1f} ms  temp {t0:.1f} C", flush=True)
    print(f"    global: device {(g1[0] - g0[0]) / 1e6:.2f}  quantise {(g1[1] - g0[1]) / 1e6:.2f}  "
          f"dequantise {(g1[2] - g0[2]) / 1e6:.2f} ms", flush=True)
    print(f"    {'family':16s} {'calls':>5s} {'elems':>10s} {'device':>7s} {'qz':>6s} {'sync':>6s} "
          f"{'dq':>7s} {'dq ns/el':>8s} {'dq %':>5s}", flush=True)
    tq = td = tdev = 0.0
    for s in sorted(names):
        n, k = names[s]
        calls = ROWS.get((n, k), (None, 0))[0]
        elems = (calls or 0) * n * d[4][s]
        dd, qq, ss, dqq = (d[i][s] / 1e6 for i in range(4))
        tq += qq
        td += dqq
        tdev += dd
        if not d[4][s]:
            continue
        rate = 1e6 * dqq / elems if elems else 0.0
        print(f"    n={n:<6d} k={k:<5d} {d[4][s]:5d} {elems:10d} {dd:7.2f} {qq:6.2f} {ss:6.2f} "
              f"{dqq:7.2f} {rate:8.3f} {100 * dqq / 63.63:5.1f}", flush=True)
    print(f"    per-family sums: device {tdev:.2f}  quantise {tq:.2f}  "
          f"dequantise {td:.2f} ms   (wall {wall:.1f})", flush=True)
print(f"median prefill {st.median(ts):.1f} ms  trials {[round(x, 1) for x in ts]}")
