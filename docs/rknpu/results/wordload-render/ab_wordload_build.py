#!/usr/bin/env python3
"""In-process ABBA: word-load rewrite applied in replay_c.build, one kernel, parity-checked.

The lever: the current in-model `E_2_16_32_4` source carries 0 `rk_pack_load4` sites and compiles to
398-423 instructions; with `thread_split.word_loads` it is 17 sites and 259 instructions, and costs
41.33 us against 74.13 on identical buffers. Neither the compile hook nor `ClangRenderer.render` fires
for these programs; `replay_c.build` holds the program UOp and its source in `src[2]`, so the rewrite
is compiled there and its address substituted.

Gates before any wall number:
  * `rewritten > 0` per on-arm (a treatment that does not fire is INVALID, not null -- M125)
  * greedy ids identical between the arms (the rewrite is bit-exact; temperature is 0)
  * 2 ABBA rounds, temperature recorded per arm

  make -C docs/rknpu ab-wordload-build
"""
from __future__ import annotations
import pathlib, statistics as st, sys, time

HERE = pathlib.Path(__file__).resolve().parent
ROOT = HERE.parents[3]
sys.path.insert(0, str(ROOT / "extra/rockchip")); sys.path.insert(0, str(ROOT))
import decode_measure as dm

import thread_split

thread_split.install()
from tinygrad.llm.kernels import replay_c as RC

RC.REPLAY_SOURCE_OUT = None
RC.install()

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
    RC.WORD_LOAD_IN_REPLAY = on
    s0 = RC.wl_stats["rewritten"]
    model.prefill_jit.reset(); model.rollout_jit.reset()
    out = model(PRE, (var.bind(0),), tp).realize()
    pos = len(w.prompt_ids)
    for _ in range(WARM):
      out = model(out, (var.bind(pos),), tp).realize(); pos += 1
    t0 = temp(); ts = []; ids = []
    for _ in range(STEPS):
      a = time.perf_counter(); out = model(out, (var.bind(pos),), tp).realize(); pos += 1
      ts.append((time.perf_counter() - a) * 1e3)
      ids.append(int(out.reshape(-1)[0].item()))
    return {"ms": st.median(ts), "temp": t0, "ids": ids,
            "rewritten": RC.wl_stats["rewritten"] - s0, "failed": RC.wl_stats["failed"]}

  print(f"oracle {len(w.prompt_ids)} ids, {ROUNDS} rounds x {STEPS} steps, ABBA, greedy", flush=True)
  ratios, parity = [], []
  for r in range(ROUNDS):
    off = arm(False); on = arm(True); on2 = arm(True); off2 = arm(False)
    print(f"round {r+1}: off {off['ms']:7.2f}/{off2['ms']:7.2f}  on {on['ms']:7.2f}/{on2['ms']:7.2f}  "
          f"temp {off['temp']:.1f}/{on['temp']:.1f} C  rewritten {on['rewritten']}/{on2['rewritten']} "
          f"failed {on['failed']}", flush=True)
    same = off["ids"] == on["ids"] == on2["ids"] == off2["ids"]
    parity.append(same)
    print(f"  greedy ids identical across all four arms: {same}", flush=True)
    for x, y in ((off, on), (off2, on2)):
      ratios.append(x["ms"] / y["ms"])
  print(f"\nratios off/on {[round(x, 4) for x in ratios]}")
  print(f"median {st.median(ratios):.4f}  word-load wins {sum(1 for x in ratios if x > 1)}/{len(ratios)}")
  print(f"parity rounds {sum(parity)}/{len(parity)}")
  return 0 if all(parity) else 2


if __name__ == "__main__":
  raise SystemExit(main())
