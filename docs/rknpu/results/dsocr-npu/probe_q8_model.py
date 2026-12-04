#!/usr/bin/env python3
"""DeepSeekOCR with the packed-Q8 CPU expert bodies: prefill, decode step, tokens.

Installs `extra/rockchip/q8_experts.py` on every MoE block, then runs a short prefill and four decode
steps, printing the step times and the sampled tokens. The point is to get a *valid* number for the row
before any tuning: the current tree takes the f16 gather-matmul fallback (0.61 s/step), and the recorded
packed-Q8 step was ~40 ms.

  python docs/rknpu/results/dsocr-npu/probe_q8_model.py [layers] [--no-replay]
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
from kernels.npu import q8_experts as Q8  # noqa: E402

CK = "/home/orangepi/vlm-bench/baseline-20261021/checkpoints/DeepSeekOCR-3B(A570M)/DeepSeek-OCR-Q8_0.gguf"


def main() -> int:
  layers = next((int(a) for a in sys.argv[1:] if a.isdigit()), 11)
  kv, _ = gguf_parse(CK)
  ids = [1] + [(i * 37 + 11) % (len(kv["tokenizer.ggml.tokens"]) - 1) + 1 for i in range(7)]
  model, _ = Transformer.from_gguf(CK, max_context=64)
  NL.fuse_linears(model); NL.replace_linears(model); NL.prepare_linears(model)
  t0 = time.perf_counter()
  n = Q8.install_q8_experts(model, layers=layers)
  print(f"packed {n} layers of Q8_0 experts in {time.perf_counter()-t0:.0f}s", flush=True)
  tp = Tensor([0.0])
  var = UOp.variable("start_pos", 0, 63)
  t0 = time.perf_counter()
  out = model(Tensor(ids, dtype="int32").reshape(1, -1), (var.bind(0),), tp).realize()
  print(f"prefill({len(ids)}) {time.perf_counter()-t0:.2f} s  tok {int(out.numpy().reshape(-1)[0])}", flush=True)
  steps = []
  for step in range(4):
    t0 = time.perf_counter()
    out = model(out, (var.bind(len(ids) + step),), tp).realize()
    dt = 1000 * (time.perf_counter() - t0); steps.append(dt)
    print(f"decode {step} {dt:.2f} ms  tok {int(out.numpy().reshape(-1)[0])}", flush=True)
  print(f"steady step {sorted(steps[1:])[len(steps[1:])//2]:.2f} ms -> {1000/sorted(steps[1:])[len(steps[1:])//2]:.2f} tok/s", flush=True)
  return 0


if __name__ == "__main__":
  sys.exit(main())
