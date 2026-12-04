#!/usr/bin/env python3
"""Which experts does DeepSeekOCR's router actually select? Host-side, no device reads in a capture.

The NPU expert path degrades the text even when only the gate projection runs on the NPU, so the defect
is the index path. Reading `route_scores` inside the forward is forbidden ("usage of device CPU
disallowed"), but the router's input is the same tensor the expert GEMM receives, and the kernel's
argument block exposes both. So:

  1. snap one real `r_896_6_40_32` call: its activation `args[1]` (1280 floats) and its 64-int
     permutation `args[2]`;
  2. recompute the router on the host (`ffn_gate_inp.weight @ x`), apply the block's gating exactly
     (`expert_gating_func`, the bias if present, the group mask if `expert_group_count > 1`), and build
     the pairwise rank-scatter buffer;
  3. diff that against the captured permutation and report the six experts each implies.

  python docs/rknpu/results/dsocr-npu/check_router_host.py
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
from tinygrad.llm.model import Transformer, ExpertGating  # noqa: E402
from tinygrad.runtime.ops_cpu import CPUProgram  # noqa: E402
from tinygrad.uop.ops import UOp  # noqa: E402
from kernels.npu import npu_linear as NL  # noqa: E402

CK = "/home/orangepi/vlm-bench/baseline-20261021/checkpoints/DeepSeekOCR-3B(A570M)/DeepSeek-OCR-Q8_0.gguf"
SNAP: dict[str, np.ndarray] = {}
_orig_call = CPUProgram.__call__


def hook(self, *args, **kwargs):
  if self.name == "r_896_6_40_32" and "perm" not in SNAP:
    p = [int(a) for a in args]
    SNAP["perm"] = np.frombuffer(bytes((ctypes.c_int * 64).from_address(p[2])), dtype=np.int32).copy()
    SNAP["act"] = np.frombuffer(bytes((ctypes.c_float * 1280).from_address(p[1])), dtype=np.float32).copy()
  return _orig_call(self, *args, **kwargs)


def rank_scatter(scores: np.ndarray) -> np.ndarray:
  """pairwise_topk's buffer: buf[rank[j]] = j, ties broken by lower index first."""
  ne, ar = scores.shape[0], np.arange(scores.shape[0])
  cmp_ = (scores[:, None] > scores[None, :]) | ((scores[:, None] == scores[None, :]) & (ar[None, :] < ar[:, None]))
  buf = np.zeros(ne, dtype=np.int64)
  buf[cmp_.sum(axis=1)] = ar
  return buf


def main() -> int:
  kv, entries = gguf_parse(CK)
  ids = [1] + [(i * 37 + 11) % (len(kv["tokenizer.ggml.tokens"]) - 1) + 1 for i in range(127)]
  model, _ = Transformer.from_gguf(CK, max_context=512)
  NL.fuse_linears(model); NL.replace_linears(model); NL.prepare_linears(model)
  blk_idx = next(i for i, b in enumerate(model.blk) if hasattr(b, "ffn_gate_exps"))
  blk = model.blk[blk_idx]
  print(f"first MoE block: blk.{blk_idx}")
  cfg = blk.config
  print(f"gating={cfg.expert_gating_func} groups={cfg.expert_group_count} used={cfg.expert_group_used} "
        f"bias={hasattr(blk, 'exp_probs_b')} norm_topk={cfg.norm_topk_prob} k={cfg.num_experts_per_tok}")

  CPUProgram.__call__ = hook
  tp = Tensor([0.0]); var = UOp.variable("start_pos", 0, 511)
  out = model(Tensor(ids, dtype="int32").reshape(1, -1), (var.bind(0),), tp).realize()
  for i in range(3):
    if "perm" in SNAP: break
    out = model(out, (var.bind(len(ids) + i),), tp).realize()
  CPUProgram.__call__ = _orig_call
  if "perm" not in SNAP: return print("no kernel call captured") or 1

  x = SNAP["act"].astype(np.float64)
  # the router is packed into the NPULinear by prepare(), so its weight comes from the GGUF (f32)
  rw = entries[f"blk.{blk_idx}.ffn_gate_inp.weight"]
  W = rw[0].numpy().view(np.float32).reshape(rw[1]).astype(np.float64)   # (64, 1280)
  logits = W @ x
  if cfg.expert_gating_func == ExpertGating.SOFTMAX_WEIGHT: scores = logits
  elif cfg.expert_gating_func == ExpertGating.SOFTMAX:
    e = np.exp(logits - logits.max()); scores = e / e.sum()
  elif cfg.expert_gating_func == ExpertGating.SIGMOID: scores = 1 / (1 + np.exp(-logits))
  else: scores = np.sqrt(np.log1p(np.exp(logits)))
  route = scores + (blk.exp_probs_b["bias"].numpy().astype(np.float64) if hasattr(blk, "exp_probs_b") else 0.0)
  if cfg.expert_group_count > 1:
    g = route.reshape(cfg.expert_group_count, -1)
    keep = np.zeros(cfg.expert_group_count, dtype=bool)
    keep[np.argsort(-g.max(axis=1))[:cfg.expert_group_used]] = True
    route = np.where(np.repeat(keep, g.shape[1]), route, -np.inf)

  captured = SNAP["perm"]
  built = rank_scatter(route)
  print(f"captured perm : {captured.tolist()}")
  print(f"rebuilt  perm : {built.tolist()}")
  print(f"equal: {np.array_equal(captured, built)}")
  print(f"captured top-6 (buf[58:64]) : {captured[58:].tolist()}")
  print(f"rebuilt  top-6 (buf[58:64]) : {built[58:].tolist()}")
  print(f"captured positions-of-58..63: {[int(np.where(captured == 58+k)[0][0]) for k in range(6)]}")
  print(f"rebuilt  positions-of-58..63: {[int(np.where(built == 58+k)[0][0]) for k in range(6)]}")
  print(f"top-6 by route score        : {np.argsort(-route)[:6].tolist()}")
  return 0


if __name__ == "__main__":
  sys.exit(main())
