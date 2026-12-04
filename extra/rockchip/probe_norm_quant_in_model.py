#!/usr/bin/env python3
"""Size the in-model norm-fusion difference against the cached-context length.

`NORM_IN_QUANT` is off because the fused decode graph reads 1.08 logits away from the explicit-norm
graph at a 140-token context while the same plan is 0 of 1152 at plan level (mistake.md M391). Two
explanations survive: the fused path is arithmetic that is only exposed at long context, or the plan
reads the activation before the kernel that produces it (a dependency problem, which would grow with
the attention work between the two). This walks the prefill length and reports the difference at each.

  python extra/rockchip/probe_norm_quant_in_model.py <ckpt> [lengths...]
"""
import hashlib, sys, pathlib

HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import decode_measure as dm  # noqa: E402
import thread_split  # noqa: E402

thread_split.install()
from tinygrad.llm.kernels import replay_c as RC  # noqa: E402
RC.install()
import tinygrad.codegen as CG  # noqa: E402
import tinygrad.llm.model as M  # noqa: E402
from tinygrad import Tensor  # noqa: E402
from tinygrad.llm.model import Transformer  # noqa: E402
from tinygrad.uop.ops import UOp  # noqa: E402
import numpy as np  # noqa: E402
from kernels.npu import npu_linear as NL  # noqa: E402

CKPT = sys.argv[1]
LENGTHS = [int(x) for x in sys.argv[2:]] or [8, 32, 72, 140]
workload = dm.Workload.read(HERE / "oracle-prompt.json")
ids = list(workload.prompt_ids)

model, _ = Transformer.from_gguf(CKPT, max_context=dm.CONTEXT)
NL.fuse_linears(model); NL.replace_linears(model); NL.prepare_linears(model)
tp, var = Tensor([0.0]), UOp.variable("start_pos", 0, dm.CONTEXT - 1)
M.LOGITS_OUT = True

def step(on: bool, prompt: list[int]) -> tuple[np.ndarray, np.ndarray]:
  M.NORM_IN_QUANT = on
  CG.to_program_cache.clear(); model.prefill_jit.reset(); model.rollout_jit.reset()
  lg = model(Tensor(prompt, dtype="int32").reshape(1, len(prompt)), (var.bind(0),), tp).realize().numpy()
  tok = int(lg.reshape(-1).argmax())
  out = model(Tensor([tok], dtype="int32").reshape(1, 1), (var.bind(len(prompt)),), tp).realize().numpy()
  return lg.astype("float32"), out.astype("float32")

print(f"{CKPT}\nlen  max|dlogits| prefill  max|dlogits| decode  same argmax", flush=True)
for L in LENGTHS:
  prompt = ids[:L]
  a_pre, a_dec = step(False, prompt)
  b_pre, b_dec = step(True, prompt)
  dp, dd = float(np.abs(a_pre - b_pre).max()), float(np.abs(a_dec - b_dec).max())
  same = int(a_dec.reshape(-1).argmax()) == int(b_dec.reshape(-1).argmax())
  print(f"{L:4d}  {dp:12.3e}          {dd:12.3e}           {same}", flush=True)
print("\nA difference that grows with the cached length is a dependency/race; a constant one is "
      "arithmetic.", flush=True)
