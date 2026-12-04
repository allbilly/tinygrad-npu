#!/usr/bin/env python3
"""Prefill logits gate: stock `nn.Linear` vs the fused INT8 path, from the model's own forward.

Two defects this replaces (mistake.md M98, M99):

1. The old gate built its own copy of `forward`'s body and hashed the result; the copy returned
   zeros, and the session treated the constant digest as "parity held". Here the gate sets
   `Transformer.LOGITS_OUT`, so `model(...)` itself returns the pre-sampling logits.
2. It had no stock arm: `--no-replay` printed `ARM stock` while still replacing every Linear with the
   fused path, so no number it printed was ever a comparison. Here `--stock` skips `npu_linear`
   entirely, and running both arms with the same `--dir` prints their difference.

  python extra/rockchip/logits_gate.py --dir docs/rknpu/results/gate --tokens 128
  python extra/rockchip/logits_gate.py --stock --dir docs/rknpu/results/gate --tokens 128
"""
import argparse, pathlib, sys
import numpy as np

HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(HERE.parent))

ap = argparse.ArgumentParser()
ap.add_argument("--stock", action="store_true", help="stock nn.Linear, no npu_linear at all")
ap.add_argument("--embd", action="store_true", help="pass the embedding row from the caller")
ap.add_argument("--no-replay", action="store_true")
ap.add_argument("--tokens", type=int, default=128)
ap.add_argument("--dir", default="docs/rknpu/results/gate", help="where the logits are saved")
ap.add_argument("--tol", type=float, default=0.02, help="max|diff| as a fraction of |max|")
args = ap.parse_args()

import thread_split; thread_split.install()
mod = None
if not args.no_replay:
    from tinygrad.llm.kernels import replay_c as mod
    mod.install()

import gate_util as G
from tinygrad import Tensor
import tinygrad.llm.model as M
from tinygrad.llm.gguf import gguf_parse
from tinygrad.llm.model import Transformer
from tinygrad.llm.tokenizer import SimpleTokenizer
from tinygrad.uop.ops import UOp
from kernels.npu import npu_linear as NL

CKPT = "/home/orangepi/vlm-bench/baseline-20261021/checkpoints/Qwen3.5-4B/Qwen3.5-4B-Q8_0.gguf"
PROMPT = ("The history of the printing press begins with movable type in East Asia. " * 12)
OTHER = ("A compiler translates source text into machine instructions. " * 12)
tok = SimpleTokenizer.from_gguf_kv(gguf_parse(CKPT)[0])
ids, other_ids = tok.encode(PROMPT)[:args.tokens], tok.encode(OTHER)[:args.tokens]

model, _ = Transformer.from_gguf(CKPT, max_context=160)
if not args.stock:
    NL.fuse_linears(model); NL.replace_linears(model); NL.prepare_linears(model)
M.LOGITS_OUT = True

_rows = None
if args.embd:
    import ctypes
    u = model.token_embd.weight.realize().uop
    n = u.max_numel()
    _rows = np.ctypeslib.as_array((ctypes.c_uint16 * n).from_address(u.buffer._buf)) \
        .view(np.float16).reshape(model.token_embd.weight.shape)
tp = Tensor([0.0])
arm = "stock" if args.stock else "fused"
if args.embd: arm += "+embd"


def run(token_ids: list[int], pos: int = 0) -> np.ndarray:
    t = Tensor(token_ids, dtype="int32").reshape(1, len(token_ids))
    embd = Tensor(_rows[token_ids].astype(np.float32)) if _rows is not None else None
    return model(t, (UOp.variable("start_pos", 0, 150).bind(pos),), tp, embd=embd) \
        .realize().numpy().astype(np.float32)


first = run(ids)          # capture + warm
first = run(ids)
again = run(ids)          # determinism
different = run(other_ids)  # sensitivity: a different prompt must change the digest
saved = G.save(args.dir, arm, "prefill", first)

problems = [f"logits: {p}" for p in G.health(first, (1, 248320))]
print(f"ARM {arm}  prefill {args.tokens} tokens")
print("   " + G.describe("logits", first))
print(f"   repeat {G.digest(again)}  other-prompt {G.digest(different)}")
if G.digest(first) != G.digest(again):
    problems.append("the same prompt gave two digests: not deterministic")
if G.digest(first) == G.digest(different):
    problems.append("a different prompt gave the same digest: the gate is insensitive")
if not args.stock:
    print(f"   fused input dtypes: {dict(sorted(NL.FUSED_INPUT_DTYPES.items()))}")
if mod is not None:
    s = mod.stats
    print(f"   replay built={s['built']} segs={s['segments']} c_calls={s.get("calls_c",0)} py_calls={s.get("calls_py",0)}")

other = G.load_other(args.dir, arm, "prefill")
if other is not None:
    failures, summary = G.compare(other, first, args.tol)
    print("   " + summary)
    problems += failures
else:
    print("   no comparison yet: run the other arm with the same --dir to get one")

if saved is not None:
    print(f"   saved {saved}")
if problems:
    print("GATE INVALID: " + "; ".join(problems))
    raise SystemExit(2)
print("GATE OK")
