#!/usr/bin/env python3
"""Prefill ABBA for the two-key QK unroll (attn_native.QK2), in one process.

The unroll changes only the loop trip count and the q reloads; every accumulator still sums over d
ascending, so ids must be identical. It is measured on prefill because that is the only path that runs
`attn_headgroup8`.

  DEV=CPU HALF=1 JIT=1 CAPTURING=1 PARALLEL=0 .venv/bin/python extra/rockchip/ab_qk2.py <ckpt> [rounds]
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
from tinygrad import Tensor  # noqa: E402
from tinygrad.llm.model import Transformer  # noqa: E402
from tinygrad.uop.ops import UOp  # noqa: E402
from kernels.npu import npu_linear as NL  # noqa: E402
from kernels.cpu import attn_native as AN  # noqa: E402
FLAG = sys.argv[3] if len(sys.argv) > 3 else 'QK2'

CKPT = sys.argv[1]
ROUNDS = int(sys.argv[2]) if len(sys.argv) > 2 else 3
ids = list(dm.Workload.read(HERE / "oracle-prompt.json").prompt_ids)
model, _ = Transformer.from_gguf(CKPT, max_context=dm.CONTEXT)
NL.fuse_linears(model); NL.replace_linears(model); NL.prepare_linears(model)
tp, var = Tensor([0.0]), UOp.variable("start_pos", 0, dm.CONTEXT - 1)
PRE = Tensor(ids, dtype="int32").reshape(1, len(ids))

def apply(on: bool) -> None:
  # Only the attention program: clearing CG.to_program_cache recompiles all ~380 prefill kernels and
  # made every arm measure compilation (9.5 s against a 574 ms prefill, all arms within 0.05%).
  setattr(AN, FLAG, on)
  AN._PROGRAM.clear()
  model.prefill_jit.reset(); model.rollout_jit.reset()

def prefill_ms() -> float:
  t0 = time.perf_counter()
  model(PRE, (var.bind(0),), tp).realize()
  return (time.perf_counter() - t0) * 1e3

for on in (False, True, False, True):
  apply(on); prefill_ms(); prefill_ms()   # build + one measured-shape prefill per arm
print("warm-up done", flush=True)
ratios = []
for r in range(ROUNDS):
  row = {}
  for name, on in (("A", True), ("B", False), ("B", False), ("A", True)):
    if dm.wait_for_band((58.0, 74.0), margin=4.0) is None:
      print("settle failed", flush=True); sys.exit(2)
    apply(on); ms = prefill_ms()
    row.setdefault(name, []).append(ms)
    print(f"round {r+1} {name} {FLAG + ' ' if on else 'base '} {ms:8.2f} ms", flush=True)
  for a, b in zip(row["A"], row["B"]):
    ratios.append(b / a)
print(f"\nvalid pairs {len(ratios)}/{2*ROUNDS}; ratios base/{FLAG} {[round(x,4) for x in ratios]}", flush=True)
print(f"median {st.median(ratios):.4f}  {FLAG} faster {sum(x>1 for x in ratios)}/{len(ratios)}", flush=True)
