#!/usr/bin/env python3
"""Short DeepSeekOCR decode reproduction: 8-token prefill, then one decode step.

The full 128-token prefill is 79 s on this tree, which makes a bisect of the decode segfault
impractical. The crash happens on the first decode step and does not depend on the prompt length, so
this probe uses 8 tokens. `--no-replay` skips `replay_c.install()` to separate "the model's decode
kernel writes out of bounds" from "the replay plan's baked addresses are stale".

  python docs/rknpu/results/dsocr-npu/probe_decode_crash.py [--no-replay]
"""
from __future__ import annotations

import pathlib, sys, time

ROOT = pathlib.Path(__file__).resolve().parents[4]
sys.path.insert(0, str(ROOT / "extra/rockchip"))
import decode_measure  # noqa: F401
import thread_split; thread_split.install()
if "--no-replay" not in sys.argv:
  from tinygrad.llm.kernels import replay_c as RC
  RC.install()

from tinygrad import Tensor  # noqa: E402
from tinygrad.llm.gguf import gguf_parse  # noqa: E402
from tinygrad.llm.model import Transformer  # noqa: E402
from tinygrad.uop.ops import UOp  # noqa: E402
from kernels.npu import npu_linear as NL  # noqa: E402

CK = "/home/orangepi/vlm-bench/baseline-20261021/checkpoints/DeepSeekOCR-3B(A570M)/DeepSeek-OCR-Q8_0.gguf"


def main() -> int:
  kv, _ = gguf_parse(CK)
  ids = [1] + [(i * 37 + 11) % (len(kv["tokenizer.ggml.tokens"]) - 1) + 1 for i in range(7)]
  model, _ = Transformer.from_gguf(CK, max_context=64)
  NL.fuse_linears(model); NL.replace_linears(model); NL.prepare_linears(model)
  tp = Tensor([0.0])
  var = UOp.variable("start_pos", 0, 63)
  t0 = time.perf_counter()
  out = model(Tensor(ids, dtype="int32").reshape(1, -1), (var.bind(0),), tp).realize()
  print(f"prefill({len(ids)}) {time.perf_counter()-t0:.2f} s", flush=True)
  print(f"moe_q8 hits: {thread_split.MOE_HITS}", flush=True)
  for step in range(3):
    t0 = time.perf_counter()
    out = model(out, (var.bind(len(ids) + step),), tp).realize()
    print(f"decode {step} {1000*(time.perf_counter()-t0):.2f} ms tok {int(out.numpy().reshape(-1)[0])}", flush=True)
  return 0


if __name__ == "__main__":
  sys.exit(main())
