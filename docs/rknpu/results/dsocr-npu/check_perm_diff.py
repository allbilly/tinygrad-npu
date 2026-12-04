#!/usr/bin/env python3
"""Is the hook's rebuilt permutation the one the CPU kernel reads?

Two successive index hypotheses left DeepSeekOCR's text degraded, so the index path has to be *measured*
rather than inferred. This captures, for one decode call:

  A: the 64 ints in the CPU kernel's argument block (`pairwise_topk`'s scatter buffer, which the kernel
     reads and whose positions 58..63 the control showed are the experts), and
  B: the buffer the hook rebuilds from `route_scores` with the same expression.

and compares them element by element. Also reports whether B is a permutation, whether A is, and whether
one is the inverse of the other - any of those turns the fix into an equality rather than a guess.

  python docs/rknpu/results/dsocr-npu/check_perm_diff.py
"""
from __future__ import annotations

import ctypes, pathlib, sys

import numpy as np

ROOT = pathlib.Path(__file__).resolve().parents[4]
sys.path.insert(0, str(ROOT / "extra/rockchip"))
import decode_measure  # noqa: F401
import thread_split; thread_split.install()
from tinygrad.llm.kernels import replay_c as RC
RC.install()

from tinygrad import Tensor  # noqa: E402
from tinygrad.llm.gguf import gguf_parse  # noqa: E402
from tinygrad.llm.model import Transformer  # noqa: E402
import tinygrad.llm.model as M  # noqa: E402
from tinygrad.runtime.ops_cpu import CPUProgram  # noqa: E402
from tinygrad.uop.ops import UOp  # noqa: E402
from kernels.npu import npu_linear as NL  # noqa: E402

CK = "/home/orangepi/vlm-bench/baseline-20261021/checkpoints/DeepSeekOCR-3B(A570M)/DeepSeek-OCR-Q8_0.gguf"
SNAP: dict[str, np.ndarray] = {}
SCORES: list[np.ndarray] = []
_orig_topk = M.pairwise_topk
_orig_call = CPUProgram.__call__


def topk(x, k):
  vals, sel = _orig_topk(x, k)
  if "scores" not in SNAP and x.shape[-1] == 64:
    try:
      SCORES.append(x.numpy().reshape(-1).copy())
    except Exception as e:
      print(f"[topk] could not read route_scores: {type(e).__name__}: {e}", flush=True)
  return vals, sel


def hook(self, *args, **kwargs):
  if self.name == "r_896_6_40_32" and "perm" not in SNAP:
    p = [int(a) for a in args]
    SNAP["perm"] = np.frombuffer(bytes((ctypes.c_int * 64).from_address(p[2])), dtype=np.int32).copy()
  return _orig_call(self, *args, **kwargs)


def main() -> int:
  kv, _ = gguf_parse(CK)
  ids = [1] + [(i * 37 + 11) % (len(kv["tokenizer.ggml.tokens"]) - 1) + 1 for i in range(127)]
  model, _ = Transformer.from_gguf(CK, max_context=512)
  NL.fuse_linears(model); NL.replace_linears(model); NL.prepare_linears(model)
  M.pairwise_topk = topk
  CPUProgram.__call__ = hook
  tp = Tensor([0.0]); var = UOp.variable("start_pos", 0, 511)
  out = model(Tensor(ids, dtype="int32").reshape(1, -1), (var.bind(0),), tp).realize()
  for i in range(2):
    if "perm" in SNAP and SCORES: break
    out = model(out, (var.bind(len(ids) + i),), tp).realize()
  M.pairwise_topk = _orig_topk
  CPUProgram.__call__ = _orig_call
  if "perm" not in SNAP: return print("no kernel call captured") or 1
  if not SCORES: return print("no route_scores captured") or 1

  kernel_perm = SNAP["perm"]
  scores = SCORES[0].astype(np.float64)
  ne = scores.shape[0]
  ar = np.arange(ne)
  cmp_ = (scores[:, None] > scores[None, :]) | ((scores[:, None] == scores[None, :]) & (ar[None, :] < ar[:, None]))
  rank = cmp_.sum(axis=1)
  built = np.zeros(ne, dtype=np.int64)
  built[rank] = ar                                       # buf[rank] = id

  print(f"kernel perm (A) : {kernel_perm.tolist()}")
  print(f"rebuilt    (B)  : {built.tolist()}")
  print(f"A is a permutation of 0..63: {sorted(kernel_perm.tolist()) == list(range(64))}")
  print(f"B is a permutation of 0..63: {sorted(built.tolist()) == list(range(64))}")
  print(f"equal: {np.array_equal(kernel_perm, built)}")
  print(f"B is A's inverse: {np.array_equal(np.argsort(kernel_perm), built)}")
  print(f"experts A (positions of 58..63): {[int(np.where(kernel_perm == 58+k)[0][0]) for k in range(6)]}")
  print(f"experts B (positions of 58..63): {[int(np.where(built == 58+k)[0][0]) for k in range(6)]}")
  return 0


if __name__ == "__main__":
  sys.exit(main())
