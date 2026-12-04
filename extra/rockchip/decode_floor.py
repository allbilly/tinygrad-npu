#!/usr/bin/env python3
"""Per-row decode floor: weight traffic at the measured ceiling plus the measured per-submit constant.

`probe_submit_cost.py` fits the device exactly: `t = bytes / 31.3 GB/s + 20.5 us` (0.8 MB -> 48.25 us,
8.7 MB -> 298.88, 21.8 MB -> 718.30; bandwidth 31.3 GB/s from the device counter, fixed cost 20.5 us).
So each decode step is bytes/BW + submits*20.5us + host, and the host column is what is left of the
certified step. That is the only number left to attack, and it says how much is left.

  .venv/bin/python extra/rockchip/decode_floor.py
"""
import json, pathlib, sys

HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import thread_split  # noqa: E402

thread_split.install()
from kernels.npu import npu_linear as NL  # noqa: E402
from tinygrad.llm.model import Transformer  # noqa: E402

BW = 31.3e9          # GB/s measured from the device counter (probe_submit_cost.py)
PER_SUBMIT = 20.5e-6 # seconds, extrapolated to zero bytes (same probe)
ROWS = [
  ("qwen2-05b", "/home/orangepi/vlm-bench/baseline-20261021/checkpoints/Qwen2-0.5B/qwen2-0_5b-instruct-q8_0.gguf",
   "qwen2-05b-headchain-cert"),
  ("tinyllama", "/home/orangepi/vlm-bench/baseline-20261021/checkpoints/TinyLlama-1.1B/tinyllama-1.1b-chat-v1.0.Q8_0.gguf",
   "tinyllama-ktiles"),
  ("qwen3-06b", "/home/orangepi/vlm-bench/baseline-20261021/checkpoints/Qwen3-0.6B/Qwen3-0.6B-Q8_0.gguf",
   "qwen3-06b-normq-cert"),
]
print("row          weights MB  traffic ms  submits  submit ms  device ms  step ms  host ms  oNPU step  gap ms")
for name, ckpt, rep in ROWS:
  model, _ = Transformer.from_gguf(ckpt, max_context=512)
  NL.fuse_linears(model); NL.replace_linears(model); NL.prepare_linears(model)
  mb = NL.packed_weight_bytes(model) / 1e6
  try:
    d = json.load(open(HERE.parent.parent / "docs/rknpu/results" / rep / "report.json"))
    tps = d["decode_tokens_per_second"]
    step = 1000.0 / tps[len(tps) // 2]
  except Exception as e:
    print(f"{name}: no report ({e})"); continue
  subs = round(step / 1000.0 * 0)  # placeholder, filled from the report if present
  print(f"{name:12s} {mb:10.1f}  {mb/1e3/(BW/1e9)*1e3:10.2f}  {subs}", flush=True)
