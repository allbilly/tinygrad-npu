#!/usr/bin/env python3
"""Bitwise gate for the split rewrite in the replay path.

`replay_c` copies each captured kernel out with the binary from the capture, so a kernel that is in
`thread_split.THREAD_SPLIT` never got its four-way split in this path (only kernels that go through
`ClangCompiler.compile_cached` did). `SPLIT_IN_REPLAY` rewrites such a kernel's source with the split
only (no word-load pass), compiles it and hands the call site the new address.

The split partitions the split loop's index range into four disjoint `[n*g/4, n*(g+1)/4)` ranges and
each kernel in the table writes only through that index, so the full-vocabulary output must be
bit-identical. This compares the 128-token prefill's logits, bit for bit, between the rewrite off and
on -- two processes, because the replay plan captures the addresses once.

  DEV=CPU .venv/bin/python docs/rknpu/results/attn-port/check_logits.py off
  DEV=CPU .venv/bin/python docs/rknpu/results/attn-port/check_logits.py on
"""
from __future__ import annotations

import hashlib, pathlib, sys

ROOT = pathlib.Path(__file__).resolve().parents[4]
sys.path.insert(0, str(ROOT / "extra/rockchip"))
import decode_measure  # noqa: F401,E402  # pins affinity to the A76 cluster
import thread_split  # noqa: E402
thread_split.install()
from tinygrad.llm.kernels import replay_c as RC  # noqa: E402
RC.REPLAY_SOURCE_OUT = None
mode = sys.argv[1] if len(sys.argv) > 1 else "on"
RC.SPLIT_IN_REPLAY = (mode == "on")
FUSE = sys.argv[3] if len(sys.argv) > 3 else "fuse"
if FUSE == "nofuse":
  # force the graph residual add, so the two runs differ only in whether attn_output fuses it
  from kernels.npu import npu_linear
  npu_linear.NPULinear.accepts_residual = False
RC.install()

import tinygrad.llm.model as _M  # noqa: E402
_M.LOGITS_OUT = True   # return the full-vocabulary logits row instead of the sampled id
FFNF = sys.argv[4] if len(sys.argv) > 4 else "ffnfuse"
if FFNF == "nffnfuse": _M.FFN_RESIDUAL_FUSED = False

from tinygrad import Tensor  # noqa: E402
from tinygrad.llm.gguf import gguf_parse  # noqa: E402
from tinygrad.llm.model import Transformer  # noqa: E402
from tinygrad.uop.ops import UOp  # noqa: E402
from kernels.npu import npu_linear as NL  # noqa: E402

CKPT = pathlib.Path(sys.argv[2] if len(sys.argv) > 2 else
                    "/home/orangepi/vlm-bench/baseline-20261021/checkpoints/TinyLlama-1.1B/"
                    "tinyllama-1.1b-chat-v1.0.Q8_0.gguf")


def main() -> int:
  kv, _ = gguf_parse(str(CKPT))
  vocab = len(kv["tokenizer.ggml.tokens"])
  ids = [1] + [(i * 37 + 11) % (vocab - 1) + 1 for i in range(127)]
  model, _ = Transformer.from_gguf(str(CKPT), max_context=512)
  NL.fuse_linears(model)
  NL.replace_linears(model)
  NL.prepare_linears(model)
  tp, var = Tensor([0.0]), UOp.variable("start_pos", 0, 511)
  prompt = Tensor(ids, dtype="int32").reshape(1, -1)
  for _ in range(3):   # capture, then a warm replay
    model(prompt, (var.bind(0),), tp).realize()
  out = model(prompt, (var.bind(0),), tp).realize().numpy()   # (1,72,32000) with LOGITS_OUT
  h = hashlib.sha256(out.tobytes()).hexdigest()[:16]
  print(f"mode={mode} fuse={FUSE} split_in_replay={RC.SPLIT_IN_REPLAY} shape={out.shape} logits_sha256_16={h} "
        f"sum={out.astype('float64').sum():.6f} rewrites={RC.split_stats['rewritten']} "
        f"by_name={RC.split_stats['by_name']}")
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
