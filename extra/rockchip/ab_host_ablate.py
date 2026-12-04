#!/usr/bin/env python3
"""Which host class inside the fused call is exposed: quantise, dequantise or the cache syncs?

qwen2-05b's decode step is 20.96 ms with 18.05 ms of device, and `prefill_split` attributes 1.27 ms of the
rest to quantise (0.39) + dequantise (0.58) + syncs (0.30). This removes each in turn from the emitted C
(ablation-only knobs, results are garbage by construction) and compares against the same-step baseline in
ABBA order inside one thermal window, so the answer is a paired ratio rather than an inference.

  DEV=CPU HALF=1 JIT=1 CAPTURING=1 PARALLEL=0 .venv/bin/python extra/rockchip/ab_host_ablate.py <ckpt> [rounds] [steps]
"""
import statistics as st, sys, time
import pathlib
HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import decode_measure as dm
ROOT = HERE.parent.parent
sys.path.insert(0, str(ROOT))
import thread_split  # noqa: E402,F401
thread_split.install()
from tinygrad.llm.kernels import replay_c as RC  # noqa: E402
RC.install()
import tinygrad.codegen as CG  # noqa: E402
import tinygrad.llm.model as M  # noqa: E402,F401
from tinygrad import Tensor  # noqa: E402
from tinygrad.llm.model import Transformer  # noqa: E402
from tinygrad.uop.ops import UOp  # noqa: E402
from kernels.npu import npu_linear as NL  # noqa: E402

CKPT = sys.argv[1]
ROUNDS = int(sys.argv[2]) if len(sys.argv) > 2 else 3
STEPS = int(sys.argv[3]) if len(sys.argv) > 3 else 16
ids = list(dm.Workload.read(HERE / "oracle-prompt.json").prompt_ids)
model, _ = Transformer.from_gguf(CKPT, max_context=dm.CONTEXT)
NL.fuse_linears(model); NL.replace_linears(model); NL.prepare_linears(model)
tp, var = Tensor([0.0]), UOp.variable("start_pos", 0, dm.CONTEXT - 1)
PRE = Tensor(ids, dtype="int32").reshape(1, len(ids))

def apply(arm: str) -> None:
  NL.SKIP_SYNCS = arm == "sync"
  NL.SKIP_QZ = arm == "qz"
  NL.SKIP_DQ = arm == "dq"
  NL._FUSED_PROGRAMS.clear(); NL._FUSED_PLANS.clear()
  CG.to_program_cache.clear()
  model.prefill_jit.reset(); model.rollout_jit.reset()

def one_step(tok: int, pos: int) -> Tensor:
  return model(Tensor([tok], dtype="int32").reshape(1, 1), (var.bind(pos),), tp)

def arm_ms(name: str) -> float:
  apply(name)
  model(PRE, (var.bind(0),), tp).realize()
  pos = len(ids)
  for _ in range(4):
    one_step(100 + (pos % 20), pos).realize(); pos += 1
  ts = []
  for _ in range(STEPS):
    t0 = time.perf_counter(); one_step(100 + (pos % 20), pos).realize(); pos += 1
    ts.append((time.perf_counter() - t0) * 1e3)
  return st.median(ts)

print(f"{CKPT}\nablation arms: results wrong by construction, timing only", flush=True)
base0 = arm_ms("base")
print(f"baseline decode {base0:.2f} ms/step", flush=True)
for arm in ("sync", "qz", "dq"):
  ratios = []
  for r in range(ROUNDS):
    if dm.wait_for_band((58.0, 74.0), margin=4.0) is None:
      print("settle failed", flush=True); sys.exit(2)
    b1 = arm_ms("base"); a1 = arm_ms(arm); a2 = arm_ms(arm); b2 = arm_ms("base")
    for a, b in ((a1, b1), (a2, b2)):
      ratios.append(b / a)
    print(f"  {arm}: round {r+1}  base {b1:.2f}/{b2:.2f}  {arm} {a1:.2f}/{a2:.2f}", flush=True)
  print(f"{arm:5s} removed: ratio base/{arm} = {[round(x,4) for x in ratios]}  median {st.median(ratios):.4f} "
        f"(>1 means the work removed was exposed)", flush=True)
