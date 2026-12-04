#!/usr/bin/env python3
"""Attribute qwen3-06b's attention time to QK vs PV *in model*, by ablation.

The isolated probe (`probe_attn_split.py`) reads 2.18 ms/call where the model's census reads 62 us/call,
so its absolute times and its ratio are both unusable - an isolated kernel does not carry the model's
cache state. This removes each half inside the real decode graph instead, which is the only comparison
that decides anything here.

Arms replace `attn_native.QK_NEW` / `PV_NEW` with no-walk stubs (probe-local: the module's constants are
patched in memory, the file is untouched). They produce wrong numbers by construction; this is
attribution only, never a candidate, and parity is deliberately not asserted.

  .venv/bin/python extra/rockchip/probe_attn_ablate.py <ckpt> [rounds] [steps]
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
import tinygrad.llm.model as M  # noqa: E402  (imported for symmetry with the other harnesses)
from tinygrad import Tensor  # noqa: E402
from tinygrad.llm.model import Transformer  # noqa: E402
from tinygrad.uop.ops import UOp  # noqa: E402
from kernels.npu import npu_linear as NL  # noqa: E402
from kernels.cpu import attn_native as AN  # noqa: E402

CKPT = sys.argv[1]
ROUNDS = int(sys.argv[2]) if len(sys.argv) > 2 else 3
STEPS = int(sys.argv[3]) if len(sys.argv) > 3 else 16

QK_FULL, PV_FULL = AN.QK_NEW, AN.PV_NEW
QK_SKIP = """    for (int j = 0; j <= last; j++) { sc[0][j] = 0.0f; sc[1][j] = 0.0f; }"""
PV_SKIP = """      H8 b0 = (H8){0, 0, 0, 0, 0, 0, 0, 0}, b1 = (H8){0, 0, 0, 0, 0, 0, 0, 0};
      F4 a0 = (F4){b0[0], b0[1], b0[2], b0[3]}, a1 = (F4){b0[4], b0[5], b0[6], b0[7]};
      F4 a2 = (F4){b1[0], b1[1], b1[2], b1[3]}, a3 = (F4){b1[4], b1[5], b1[6], b1[7]};
"""

workload = dm.Workload.read(HERE / "oracle-prompt.json")
ids = list(workload.prompt_ids)
model, _ = Transformer.from_gguf(CKPT, max_context=dm.CONTEXT)
NL.fuse_linears(model); NL.replace_linears(model); NL.prepare_linears(model)
tp, var = Tensor([0.0]), UOp.variable("start_pos", 0, dm.CONTEXT - 1)
PRE = Tensor(ids, dtype="int32").reshape(1, len(ids))

def apply(arm: str) -> None:
  AN.QK_NEW = QK_SKIP if arm == "no-QK" else QK_FULL
  AN.PV_NEW = PV_SKIP if arm == "no-PV" else PV_FULL
  AN._PROGRAM.clear()
  CG.to_program_cache.clear()
  model.prefill_jit.reset(); model.rollout_jit.reset()

def one_step(tok: int, pos: int) -> Tensor:
  return model(Tensor([tok], dtype="int32").reshape(1, 1), (var.bind(pos),), tp)

def arm(name: str) -> float:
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

print(f"{CKPT}\narms ablate the kernel: results wrong by construction, timing only", flush=True)
res = {a: [] for a in ("full", "no-QK", "no-PV")}
for r in range(ROUNDS):
  for name in ("full", "no-QK", "no-PV"):
    if dm.wait_for_band((58.0, 74.0), margin=4.0) is None:
      print("settle failed", flush=True); sys.exit(2)
    res[name].append(arm(name))
  print(f"round {r+1} " + "  ".join(f"{k} {v[-1]:6.2f}" for k, v in res.items()), flush=True)

med = {k: st.median(v) for k, v in res.items()}
print("\nmedian ms/step:", "  ".join(f"{k} {v:6.2f}" for k, v in med.items()), flush=True)
print(f"PV = full - noPV = {med['full'] - med['no-PV']:5.2f} ms/token "
      f"({(med['full'] - med['no-PV']) / med['full'] * 100:4.1f}%)", flush=True)
print(f"QK = full - noQK = {med['full'] - med['no-QK']:5.2f} ms/token "
      f"({(med['full'] - med['no-QK']) / med['full'] * 100:4.1f}%)", flush=True)
