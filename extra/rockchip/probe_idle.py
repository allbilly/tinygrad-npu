#!/usr/bin/env python3
"""Does the NPU have idle capacity a speculative token could fill?

A two-token lookahead can only amortise submits if the device sits idle while the host produces the next
activation. This measures that directly: decode normally, then decode while a second thread submits an
independent 1x896x896 GEMM as fast as it can. If the step grows by the device time the intruder takes, the
device was fully occupied and there is no slot to fill; if the step barely moves, there is slack.

  DEV=CPU HALF=1 JIT=1 CAPTURING=1 PARALLEL=0 .venv/bin/python extra/rockchip/probe_idle.py <ckpt>
"""
import statistics as st, sys, threading, time
import pathlib
import numpy as np
HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import decode_measure as dm
ROOT = HERE.parent.parent
sys.path.insert(0, str(ROOT))
import thread_split  # noqa: E402,F401
thread_split.install()
from tinygrad.llm.kernels import replay_c as RC  # noqa: E402
RC.install()
from tinygrad import Tensor  # noqa: E402
from tinygrad.llm.model import Transformer  # noqa: E402
from tinygrad.uop.ops import UOp  # noqa: E402
from kernels.npu import npu_linear as NL  # noqa: E402

CKPT = sys.argv[1]
STEPS = 16
ids = list(dm.Workload.read(HERE / "oracle-prompt.json").prompt_ids)
model, _ = Transformer.from_gguf(CKPT, max_context=dm.CONTEXT)
NL.fuse_linears(model); NL.replace_linears(model); NL.prepare_linears(model)
tp, var = Tensor([0.0]), UOp.variable("start_pos", 0, dm.CONTEXT - 1)
PRE = Tensor(ids, dtype="int32").reshape(1, len(ids))

# the intruder: its own plan on its own buffers, so nothing is shared with the decode graph
rng = np.random.default_rng(0)
w = Tensor((rng.standard_normal((896, 896)) * 0.02).astype(np.float32))
codes, scales = (t.realize() for t in NL.pack_weight_int8(w, "ROCKCHIP"))
intruder = NL._fused_plan(NL._device("ROCKCHIP"), 1, 896, 896, 896, 3, 0, 896, 0, 0, codes, scales)
ix = Tensor((rng.standard_normal((1, 896)) * 0.5).astype(np.float32)).realize()

def decode_steps(n=STEPS):
  pos = len(ids)
  for _ in range(4):
    model(Tensor([100 + pos % 20], dtype="int32").reshape(1, 1), (var.bind(pos),), tp).realize(); pos += 1
  ts = []
  for _ in range(n):
    t0 = time.perf_counter()
    model(Tensor([100 + pos % 20], dtype="int32").reshape(1, 1), (var.bind(pos),), tp).realize()
    ts.append((time.perf_counter() - t0) * 1e3); pos += 1
  return st.median(ts)

model(PRE, (var.bind(0),), tp).realize()
solo = decode_steps()
print(f"solo decode        {solo:7.2f} ms/step", flush=True)

stop = threading.Event()
count = [0]
def hammer():
  while not stop.is_set():
    intruder(ix).realize(); count[0] += 1

t = threading.Thread(target=hammer, daemon=True); t.start()
time.sleep(0.2)
print(f"intruder rate      {count[0]/0.2:7.1f} submits/s before measuring", flush=True)
c0 = count[0]; busy = decode_steps(); c1 = count[0]
stop.set(); t.join(timeout=5)
print(f"contended decode   {busy:7.2f} ms/step   (+{busy-solo:.2f} ms while the intruder ran)", flush=True)
print(f"intruder submits   {(c1-c0)/STEPS:7.1f} per decode step", flush=True)
print(f"device time stolen {(c1-c0)/STEPS*0.046:7.2f} ms/step at 46 us per 1x896x896 task", flush=True)
