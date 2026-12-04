#!/usr/bin/env python3
"""Bitwise parity gate for a thread_split policy change, on any model.

A split is a partition of a loop's iteration space, so it must not change one byte of output. Run twice:
once with the entries removed (the shipped policy) and once with them, and compare the printed hash.

  DEV=CPU .venv/bin/python extra/rockchip/parity_split.py <gguf> --drop E_128_48_32_4_4,r_8_128_64_4,r_8_128_128_4
  DEV=CPU .venv/bin/python extra/rockchip/parity_split.py <gguf>

`--drop` removes exactly the named entries before install, i.e. it reproduces the policy the model
shipped with. A differing hash means the split chose a loop that is not a partition, and the entries are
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

args = [a for a in sys.argv[1:] if not a.startswith("--")]
DROP: list[str] = []
if "--drop" in sys.argv:
  DROP = [x for x in sys.argv[sys.argv.index("--drop") + 1].split(",") if x]
for k in DROP:
  thread_split.THREAD_SPLIT.pop(k, None)
thread_split.install()

from tinygrad.llm.kernels import replay_c as RC  # noqa: E402
RC.install()

from tinygrad import Tensor  # noqa: E402
from tinygrad.llm.model import Transformer  # noqa: E402
from tinygrad.uop.ops import UOp  # noqa: E402
from kernels.npu import npu_linear as NL  # noqa: E402

CKPT = args[0]


def main() -> int:
  model, kv = Transformer.from_gguf(CKPT, max_context=512)
  NL.fuse_linears(model)
  NL.replace_linears(model)
  NL.prepare_linears(model)
  has_moe = hasattr(model.blk[0], "ffn_gate_exps")
  if has_moe:
    from kernels.npu import q8_experts
    q8_experts.install_q8_experts(model)
  ids = Tensor([1] + [((i * 37 + 11) % 1000) + 2 for i in range(127)], dtype="int32").reshape(1, 128)
  tp = Tensor([0.0])
  vs = UOp.variable("start_pos", 0, 511).bind(0)
  model(ids, (vs,), tp).realize()        # capture + compile
  model(ids, (vs,), tp).realize()        # warm replay
  # The forward returns the SAMPLED ID (shape (1,1) i32), so hashing it is a one-token gate. Every decoder
  # here also exposes `.logits(tokens, pos)`; hashing that is the gate that can actually see a corrupted
  # intermediate, which is what a wrong split produces.
  logits = model.logits(ids, 0).realize() if hasattr(model, "logits") else model(ids, (vs,), tp).realize()
  arr = logits.numpy() if hasattr(logits, "numpy") else logits
  h = hashlib.sha256(arr.tobytes()).hexdigest()
  print(f"policy={'without-new' if DROP else 'with-new'} arch={kv.get('general.architecture')} moe={has_moe} "
        f"logits_sha256={h[:32]} sum={float(arr.sum()):.6f} nbytes={arr.nbytes}")
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
