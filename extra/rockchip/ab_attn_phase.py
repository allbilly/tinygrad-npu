"""Prefill attention phase attribution: stub QK, SM or PV and read the wall.

Results are garbage (the plans are stubbed), so only wall deltas matter. Each arm is a fresh
process because the phase is baked into the generated source.

  DEV=CPU python /tmp/ab_phase.py <none|qk|sm|pv> [trials]
"""
import pathlib, statistics as st, sys, time
sys.path.insert(0, "/home/orangepi/pr/tinygrad/extra/rockchip"); sys.path.insert(0, "/home/orangepi/pr/tinygrad")
import thread_split as TS; TS.install()
from tinygrad.llm.kernels import replay_c as RC; RC.install()
import importlib
AN = importlib.import_module("extra.rockchip.kernels.cpu.attn_native"); sys.modules["attn_native"] = AN
phase = sys.argv[1]
if phase != "none": AN.ATTN8_PHASE = phase
TRIALS = int(sys.argv[2]) if len(sys.argv) > 2 else 3
from tinygrad import Tensor
from tinygrad.llm.gguf import gguf_parse
from tinygrad.llm.model import Transformer
from tinygrad.uop.ops import UOp
import json, npu_linear as NL
CKPT = "/home/orangepi/vlm-bench/baseline-20261021/checkpoints/Gemma4-E2B/google_gemma-4-E2B-it-Q8_0.gguf"
ids = json.loads(pathlib.Path("/home/orangepi/pr/tinygrad/docs/rknpu/results/ref-gemma4-body/input_ids.json").read_text())
T = pathlib.Path("/sys/class/thermal/thermal_zone0/temp")
model, _ = Transformer.from_gguf(CKPT, max_context=512)
NL.fuse_linears(model); NL.replace_linears(model); NL.prepare_linears(model)
tp = Tensor([0.0]); prompt = Tensor(ids, dtype="int32").reshape(1, 128)
pos = UOp.variable("start_pos", 0, 511).bind(0)
model(prompt, (pos,), tp).realize()
ts = []
for _ in range(TRIALS):
    t0 = float(T.read_text())/1000
    a = time.perf_counter(); model(prompt, (pos,), tp).realize(); ts.append((time.perf_counter()-a)*1e3)
    print(f"  {phase} trial {len(ts)}: {ts[-1]:.1f} ms temp {t0:.1f} C", flush=True)
print(f"PHASE {phase} median {st.median(ts):.1f} ms trials {[round(x,1) for x in ts]}")
