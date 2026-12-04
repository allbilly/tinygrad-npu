#!/usr/bin/env python3
"""Why is DeepSeekOCR's prefill 79 s again? Print which transforms actually fired on the expert bodies.

The recorded row rests on `moe_q8.rewrite` (scalar Q8_0 -> int8 dot) and the four-way token split. Both
are keyed by the *source text*: a kernel whose shape literals moved silently stops matching, and the run
then measures the scalar path. This probe runs one 128-token prefill and prints the hit counters, then
exits before decode (the CPU decode segment currently segfaults on this tree).

  python docs/rknpu/results/dsocr-npu/probe_moe_hits.py
"""
from __future__ import annotations

import pathlib, sys, time

ROOT = pathlib.Path(__file__).resolve().parents[4]
sys.path.insert(0, str(ROOT / "extra/rockchip"))
import decode_measure  # noqa: F401
import thread_split; thread_split.install()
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
  ids = [1] + [(i * 37 + 11) % (len(kv["tokenizer.ggml.tokens"]) - 1) + 1 for i in range(127)]
  model, _ = Transformer.from_gguf(CK, max_context=512)
  NL.fuse_linears(model); NL.replace_linears(model); NL.prepare_linears(model)
  tp = Tensor([0.0])
  var = UOp.variable("start_pos", 0, 511)
  t0 = time.perf_counter()
  out = model(Tensor(ids, dtype="int32").reshape(1, -1), (var.bind(0),), tp).realize()
  print(f"prefill {time.perf_counter()-t0:.2f} s", flush=True)
  print(f"moe_q8 hits: {thread_split.MOE_HITS}", flush=True)
  print(f"transform calls by name: {dict(sorted(thread_split.CALLS.items(), key=lambda kv: -kv[1])[:12])}", flush=True)
  print(f"replay: {RC.stats}", flush=True)
  return 0


if __name__ == "__main__":
  sys.exit(main())
