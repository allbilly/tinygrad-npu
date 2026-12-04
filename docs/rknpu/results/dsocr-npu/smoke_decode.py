#!/usr/bin/env python3
"""First in-model run of the NPU expert path: prefill, then decode step time and ids.

`moe_npu.call_graph` cannot be gated standalone (a known-good fused plan fails the same way there), so
this is the first valid test: install the 11 layers' pre-packed expert plans and run the model. What it
reports:

  * whether the wrapper executes at all (realize succeeds and the step time changes),
  * the decode step time against the 40 ms CPU-path step (projected ~29 ms),
  * the generated ids, for comparison with the CPU path's.

  python docs/rknpu/results/dsocr-npu/smoke_decode.py
"""
from __future__ import annotations

import pathlib, statistics as st, sys, time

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
from tinygrad.uop.ops import UOp  # noqa: E402
from kernels.npu import moe_npu  # noqa: E402
from kernels.npu import npu_linear as NL  # noqa: E402

CK = "/home/orangepi/vlm-bench/baseline-20261021/checkpoints/DeepSeekOCR-3B(A570M)/DeepSeek-OCR-Q8_0.gguf"


def main() -> int:
  layers = int(sys.argv[1]) if len(sys.argv) > 1 else 11
  kv, _ = gguf_parse(CK)
  ids = [1] + [(i * 37 + 11) % (len(kv["tokenizer.ggml.tokens"]) - 1) + 1 for i in range(127)]
  model, _ = Transformer.from_gguf(CK, max_context=512)
  NL.fuse_linears(model); NL.replace_linears(model); NL.prepare_linears(model)

  tp = Tensor([0.0])
  var = UOp.variable("start_pos", 0, 511)
  out0 = model(Tensor(ids, dtype="int32").reshape(1, -1), (var.bind(0),), tp).realize()

  def run(out, n_steps: int):
    toks, steps = [], []
    pos = len(ids)
    for _ in range(n_steps):
      t0 = time.perf_counter()
      out = model(out, (var.bind(pos),), tp).realize()
      steps.append((time.perf_counter() - t0) * 1e3); pos += 1
      toks.append(int(out.numpy().reshape(-1)[0]))
    return toks, steps

  cpu_toks, _ = run(out0, 12)
  t0 = time.perf_counter()
  n = moe_npu.install_npu_experts(model, layers=layers)
  print(f"installed {n} layers of NPU expert plans in {time.perf_counter()-t0:.0f}s", flush=True)
  print(f"attached on blk[1]: {hasattr(model.blk[1], '_npu_experts')}", flush=True)
  npu_toks, steps = run(out0, 12)          # same starting point and positions
  print(f"NPU decode steps {[round(s,2) for s in steps[2:]]} median {st.median(steps[2:]):.2f} ms")
  from tinygrad.llm.tokenizer import SimpleTokenizer
  tok = SimpleTokenizer.from_gguf_kv(kv)
  print(f"CPU text: {tok.decode(cpu_toks)!r}")
  print(f"NPU text: {tok.decode(npu_toks)!r}")
  print(f"same first 4 tokens: {cpu_toks[:4] == npu_toks[:4]}")
  return 0


if __name__ == "__main__":
  sys.exit(main())
