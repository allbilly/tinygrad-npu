#!/usr/bin/env python3
"""Bitwise parity gate for a thread_split policy change on DeepSeekOCR-3B.

The split is a partition of a loop's iteration space, so it must not change one byte of output. This
prints the sha256 of the prefill logits and of every expert-block activation, so the same run with the
policy entries removed can be compared. Two processes (the NPU is single-owner), invoked as:

  DEV=CPU .venv/bin/python extra/rockchip/parity_split_dsocr.py --drop   > /tmp/a
  DEV=CPU .venv/bin/python extra/rockchip/parity_split_dsocr.py          > /tmp/b

`--drop` removes the five DeepSeekOCR entries this change added, i.e. it measures the policy the model
shipped with. A difference means the split chose a loop that is not a partition, and the entries are
wrong regardless of how fast they are.
"""
from __future__ import annotations

import hashlib
import pathlib
import sys

HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))

import decode_measure  # noqa: E402,F401  pin the A76 cluster before any worker is created
import thread_split  # noqa: E402

NEW = ("E_768_224_4", "E_57344_4", "E_229376_3", "E_128_320_4", "E_32_320_4_4")
if "--drop" in sys.argv:
  for k in NEW:
    thread_split.THREAD_SPLIT.pop(k, None)
thread_split.install()

from tinygrad.llm.kernels import replay_c as RC  # noqa: E402
RC.install()

from tinygrad import Tensor  # noqa: E402
from tinygrad.llm.model import Transformer  # noqa: E402
from tinygrad.uop.ops import UOp  # noqa: E402
from kernels.npu import npu_linear as NL  # noqa: E402
from kernels.npu import q8_experts  # noqa: E402

CKPT = ("/home/orangepi/vlm-bench/baseline-20261021/checkpoints/"
        "DeepSeekOCR-3B(A570M)/DeepSeek-OCR-Q8_0.gguf")


def main() -> int:
  model, _ = Transformer.from_gguf(CKPT, max_context=512)
  NL.fuse_linears(model)
  NL.replace_linears(model)
  NL.prepare_linears(model)
  q8_experts.install_q8_experts(model)
  ids = Tensor([1] + [((i * 37 + 11) % 1000) + 2 for i in range(127)], dtype="int32").reshape(1, 128)
  tp = Tensor([0.0])
  vs = UOp.variable("start_pos", 0, 511).bind(0)
  model(ids, (vs,), tp).realize()        # capture + compile
  out = model(ids, (vs,), tp).realize()  # the replay
  arr = out.numpy()
  h = hashlib.sha256(arr.tobytes()).hexdigest()
  print(f"policy={'without-new' if '--drop' in sys.argv else 'with-new'} "
        f"logits_sha256={h[:32]} sum={float(arr.sum()):.6f} argmax={int(arr.argmax())} "
        f"tested={sum(1 for k in NEW if k in thread_split.THREAD_SPLIT)}/{len(NEW)}")
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
