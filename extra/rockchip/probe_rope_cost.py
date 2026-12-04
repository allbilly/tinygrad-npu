#!/usr/bin/env python3
"""What do the rope kernels actually cost per decode token, in model?

The instrumented site table says `E_16_64_2` + `E_8_64_2_2` are 0.363 ms/token on Qwen3-0.6B (7.9 and
5.1 us per call). The norm fusion looked the same on that table - 0.252 for `E_256_4` - and measured
0.002 once wired, so this prices rope the same way: patch `apply_rope` to identity and time the token.
The output is wrong on purpose; only the wall tells us anything, and the two arms run interleaved so a
thermal ramp cannot be read as a saving.

  DEV=CPU HALF=1 .venv/bin/python extra/rockchip/probe_rope_cost.py <gguf> [steps]
"""
from __future__ import annotations

import pathlib
import statistics as st
import sys
import time

HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))

import decode_measure  # noqa: E402,F401  pin the A76 cluster
import thread_split  # noqa: E402
thread_split.install()
from tinygrad.llm.kernels import replay_c as RC  # noqa: E402
RC.install()

from tinygrad import Tensor  # noqa: E402
import tinygrad.llm.model as M  # noqa: E402
from tinygrad.uop.ops import UOp  # noqa: E402
from kernels.npu import npu_linear as NL  # noqa: E402

CKPT = sys.argv[1]
STEPS = int(sys.argv[2]) if len(sys.argv) > 2 else 20
_ORIG = M.apply_rope


def main() -> int:
  model, _ = M.Transformer.from_gguf(CKPT, max_context=512)
  NL.fuse_linears(model); NL.replace_linears(model); NL.prepare_linears(model)
  ids = Tensor([1] + [((i * 37 + 11) % 1000) + 2 for i in range(127)], dtype="int32").reshape(1, 128)
  tp = Tensor([0.0])
  vs0 = UOp.variable("start_pos", 0, 511).bind(0)
  model(ids, (vs0,), tp).realize()
  vs = UOp.variable("start_pos", 0, 511).bind(128)
  tok = Tensor([128], dtype="int32").reshape(1, 1)
  for _ in range(3):
    model(tok, (vs,), tp).realize()

  def steps(rope: bool) -> float:
    M.apply_rope = _ORIG if rope else (lambda x, *a, **k: x)
    ts = []
    for _ in range(STEPS):
      t0 = time.perf_counter()
      model(tok, (vs,), tp).realize()
      ts.append((time.perf_counter() - t0) * 1e3)
    M.apply_rope = _ORIG
    return st.median(ts)

  # ABBA: the rope-on arm first and last, so the pair brackets any drift
  a1 = steps(True); b1 = steps(False); b2 = steps(False); a2 = steps(True)
  on, off = (a1 + a2) / 2, (b1 + b2) / 2
  print(f"rope on {on:7.2f} ms/token   rope stubbed {off:7.2f}   difference {on-off:+.2f} ms  "
        f"({100*(on-off)/on:.2f}% of the step)")
  print(f"instrumented site table predicted 0.363 ms for these two kernels")
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
