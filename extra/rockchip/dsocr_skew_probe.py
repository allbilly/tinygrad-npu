#!/usr/bin/env python3
"""Confirm the DSOCR expert-path stall is routing skew, not the chain.

The expert plan dispatches one task per expert with m = that expert's pair count, but the recipe caps
`m*k <= 65536` (banks <= 4): m <= 51 at k=1280, m <= 73 at k=896. A repetitive prompt routes repeated
tokens to the same experts, so one expert can cross that cap and stall its core for the 6 s job timeout.

Same model, same chain, two prompts: the benchmark's repetitive text and uniform random ids. If the
stall is skew, the random prompt runs with no 6 s timeouts and the phase counters drop to the real
device cost.

  DEV=CPU .venv/bin/python extra/rockchip/dsocr_skew_probe.py [--layers 2]
"""
from __future__ import annotations

import argparse
import pathlib
import sys
import time

HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))

# The bench path installs these; the probe did not, so its "captured" arm was never the replay at all.
# MAX_CALLS_PER_SEG is raised so every emitted call lands in ONE C segment: strictly ordered, no gaps
# between submits, which is the ordering hypothesis for the expert chain's first-use fault.
import thread_split  # noqa: E402
thread_split.install()
from tinygrad.llm.kernels import replay_c as RC  # noqa: E402
RC.MAX_CALLS_PER_SEG = 4096
RC.install()

import numpy as np  # noqa: E402
from tinygrad import Tensor, Device  # noqa: E402
from tinygrad.llm.gguf import gguf_parse  # noqa: E402
from tinygrad.llm.model import Transformer  # noqa: E402
from tinygrad.uop.ops import UOp  # noqa: E402
from kernels.npu import npu_linear as NL  # noqa: E402
from kernels.npu import q8_experts  # noqa: E402
from kernels.npu import npu_experts_prefill as NP  # noqa: E402

CKPT = ("/home/orangepi/vlm-bench/baseline-20261021/checkpoints/"
        "DeepSeekOCR-3B(A570M)/DeepSeek-OCR-Q8_0.gguf")
REPEAT = "The history of the printing press begins with movable type in East Asia. "


def phases(reset: bool = False) -> dict:
  tot = [sum(c.tm[i] for c in NP.CHAINS) for i in range(10)]
  if reset:
    for c in NP.CHAINS:
      for i in range(len(c.tm)):
        c.tm[i] = 0
  return {"calls": tot[8], "submit_ms": tot[5] / 1e6, "npu_ms": tot[9] / 1e6,
          "wait_ms": (tot[5] - tot[9]) / 1e6, "sum_ms": sum(tot[:8]) / 1e6}


def main() -> int:
  ap = argparse.ArgumentParser()
  ap.add_argument("--layers", type=int, default=2)
  args = ap.parse_args()

  model, _ = Transformer.from_gguf(CKPT, max_context=512)
  NL.fuse_linears(model)
  NL.replace_linears(model)
  NL.prepare_linears(model)
  # NPU prefill first: `install_q8_experts` frees the f16 expert weights, and the NPU installer needs them.
  n_npu = NP.install_npu_prefill(model, Device["ROCKCHIP"], 128, layers=args.layers)
  n_q8 = q8_experts.install_q8_experts(model)
  print(f"npu prefill on {n_npu} blocks, q8 experts on {n_q8} blocks", flush=True)

  rng = np.random.default_rng(0)
  cases = {
    "repetitive": (Tensor([1] + [((i * 7) % 500) + 2 for i in range(127)], dtype="int32")),
    "random": (Tensor([1] + [int(v) for v in rng.integers(2, 30000, size=127)], dtype="int32")),
  }
  vs = UOp.variable("start_pos", 0, 511).bind(0)
  tp = Tensor([0.0])
  # One throwaway submit per chain per forward, testing the per-forward reading of the 6 s fault.
  # EVERY plan, not one per chain: each plan owns its own `codes` weight buffer, and the fault follows
  # the buffer's first use rather than the chain's.
  reps: dict = {}
  for b in model.blk:
    for plan in getattr(b, "_npu_prefill", ()):
      reps.setdefault(plan.chain, []).append(plan)
  for name, ids in cases.items():
    t_prime = time.perf_counter()
    settled = 0
    for c, plans in reps.items():
      for plan in plans:
        try:
          settled += c.prime(plan, 128)
        except RuntimeError as exc:
          print(f"  prime {c.n}x{c.k}: FAILED {exc}", flush=True)
    print(f"  primed {sum(len(v) for v in reps.values())} plans, {settled} submits, "
          f"{(time.perf_counter() - t_prime) * 1e3:.0f} ms", flush=True)
    phases(reset=True)
    t0 = time.perf_counter()
    model(ids.reshape(1, 128), (vs,), tp).realize()
    wall = (time.perf_counter() - t0) * 1e3
    p = phases()
    print(f"{name:11} wall {wall:8.1f} ms  calls {p['calls']:3.0f}  submit {p['submit_ms']:9.1f} ms  "
          f"npu {p['npu_ms']:8.1f} ms  wait {p['wait_ms']:9.1f} ms", flush=True)
    for ci, c in enumerate(NP.CHAINS):
      log = [(i, c.tm[10 + 2 * i] / 1e6, c.tm[11 + 2 * i] / 1e6) for i in range(NP.CALL_LOG)
             if c.tm[10 + 2 * i]]
      print(f"  chain{ci} (n={c.n},k={c.k}): " +
            "  ".join(f"#{i} {sub:.1f}/{np_:.2f} ms" for i, sub, np_ in log), flush=True)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
