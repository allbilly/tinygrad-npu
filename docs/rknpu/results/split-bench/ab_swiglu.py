#!/usr/bin/env python3
"""In-process ABBA: route `gated_activation` through the float4 silu(gate)*up kernel.

Target row: `E_3072_3`, 32 calls at 33.4 us = 1.07 ms/token in `results/steady-census.log` -- the
MLP gated activation, emitted by tinygrad as a **scalar** flat 3072x3 loop. `extra/rockchip/swiglu.c`
does the same expression in float4 and was verified bit-identical on uniform and NaN/inf data.

The kernel returns None for any geometry it was not verified on, so a silent fallback is possible;
`swiglu_native.HITS` is printed per arm and a null only counts if `native` grew.

  make -C docs/rknpu ab-swiglu
"""
from __future__ import annotations
import pathlib, statistics as st, sys, time

HERE = pathlib.Path(__file__).resolve().parent
ROOT = HERE.parents[3]
sys.path.insert(0, str(ROOT / "extra/rockchip")); sys.path.insert(0, str(ROOT))
import decode_measure as dm

import thread_split

thread_split.install()
from kernels.cpu import swiglu_native as SW

from tinygrad.llm.kernels import replay_c as RC

RC.install()
SW.install()

from tinygrad import Tensor
from tinygrad.llm.model import Transformer
from tinygrad.uop.ops import UOp
from kernels.npu import npu_linear as NL

CKPT = "/home/orangepi/vlm-bench/baseline-20261021/checkpoints/Qwen3.5-4B/Qwen3.5-4B-Q8_0.gguf"
STEPS, WARM, ROUNDS = 10, 4, 2


def temp() -> float:
  return float(pathlib.Path("/sys/class/thermal/thermal_zone0/temp").read_text()) / 1000


def main() -> int:
  w = dm.Workload.read(ROOT / "extra/rockchip/oracle-prompt.json")
  model, _ = Transformer.from_gguf(CKPT, max_context=dm.CONTEXT)
  NL.fuse_linears(model); NL.replace_linears(model); NL.prepare_linears(model)
  tp, var = Tensor([0.0]), UOp.variable("start_pos", 0, dm.CONTEXT - 1)
  PRE = Tensor(list(w.prompt_ids), dtype="int32").reshape(1, -1)

  def arm(on: bool) -> dict:
    SW.ENABLED = on
    n0, f0 = SW.HITS["native"], SW.HITS["fallback"]
    model.prefill_jit.reset(); model.rollout_jit.reset()
    out = model(PRE, (var.bind(0),), tp).realize()
    pos = len(w.prompt_ids)
    for _ in range(WARM):
      out = model(out, (var.bind(pos),), tp).realize(); pos += 1
    t0 = temp(); ts = []
    for _ in range(STEPS):
      a = time.perf_counter(); out = model(out, (var.bind(pos),), tp).realize(); pos += 1
      ts.append((time.perf_counter() - a) * 1e3)
    return {"ms": st.median(ts), "min": min(ts), "max": max(ts), "temp": t0,
            "native": SW.HITS["native"] - n0, "fallback": SW.HITS["fallback"] - f0}

  print(f"oracle {len(w.prompt_ids)} ids, {ROUNDS} rounds x {STEPS} steps, ABBA", flush=True)
  ratios = []
  for r in range(ROUNDS):
    off = arm(False); on = arm(True); on2 = arm(True); off2 = arm(False)
    print(f"round {r+1}: off {off['ms']:7.2f}/{off2['ms']:7.2f}  on {on['ms']:7.2f}/{on2['ms']:7.2f}  "
          f"temp {off['temp']:.1f}/{on['temp']:.1f} C  native {on['native']}/{on2['native']} "
          f"fallback {on['fallback']}/{on2['fallback']}", flush=True)
    for x, y in ((off, on), (off2, on2)):
      ratios.append(x["ms"] / y["ms"])
  print(f"\nratios off/on {[round(x, 4) for x in ratios]}")
  print(f"median {st.median(ratios):.4f}  native wins {sum(1 for x in ratios if x > 1)}/{len(ratios)}")
  print(f"HITS {SW.HITS}")
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
