#!/usr/bin/env python3
"""In-process ABBA: word-load rewrite applied at render time vs not.

The lever, measured at kernel level first: the *current* in-model `E_2_16_32_4` source carries **0**
`rk_pack_load4` sites (the `fast3` capture carries 17), compiles to 423 instructions against 285, and
costs 74.13 us against 41.33 us for the identical source with `word_loads` applied -- 1.79x.

Why it stopped reaching: `thread_split.install()` patches `ClangCompiler.compile_cached`, but a replay
program already carries its ELF, so no compiler call ever sees the source (the same reason
`transforms applied` is NONE). Patching `ClangRenderer.render` instead puts the rewrite into the
source the PROGRAM carries, so the embedded object is built from it.

Arms alternate off,on,on,off in one process. **The program cache is cleared between arms**: `to_program`
caches by `(ast.key, renderer, target, config)`, which does not include the source, so without the
clear the second arm silently reuses the first arm's object (M83).

  make -C docs/rknpu ab-wordload-render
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

from tinygrad.codegen import to_program_cache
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
    thread_split.WORD_LOAD_AT_RENDER = on
    to_program_cache.clear()
    s0 = thread_split.WORD_LOAD_HITS.get("sites", 0)
    model.prefill_jit.reset(); model.rollout_jit.reset()
    out = model(PRE, (var.bind(0),), tp).realize()
    pos = len(w.prompt_ids)
    for _ in range(WARM):
      out = model(out, (var.bind(pos),), tp).realize(); pos += 1
    renders = dict(thread_split.RENDER_CALLS)
    t0 = temp(); ts = []
    for _ in range(STEPS):
      a = time.perf_counter(); out = model(out, (var.bind(pos),), tp).realize(); pos += 1
      ts.append((time.perf_counter() - a) * 1e3)
    return {"ms": st.median(ts), "temp": t0, "sites": thread_split.WORD_LOAD_HITS.get("sites", 0) - s0,
            "renders": thread_split.RENDER_CALLS["n"] - renders["n"],
            "rewritten": thread_split.RENDER_CALLS["rewritten"] - renders["rewritten"]}

  print(f"oracle {len(w.prompt_ids)} ids, {ROUNDS} rounds x {STEPS} steps, ABBA", flush=True)
  ratios = []
  for r in range(ROUNDS):
    off = arm(False); on = arm(True); on2 = arm(True); off2 = arm(False)
    print(f"round {r+1}: off {off['ms']:7.2f}/{off2['ms']:7.2f}  on {on['ms']:7.2f}/{on2['ms']:7.2f}  "
          f"temp {off['temp']:.1f}/{on['temp']:.1f} C  renders {off['renders']}/{on['renders']} rewritten {on['rewritten']}",
          flush=True)
    for x, y in ((off, on), (off2, on2)):
      ratios.append(x["ms"] / y["ms"])
  print(f"\nratios off/on {[round(x, 4) for x in ratios]}")
  print(f"median {st.median(ratios):.4f}  word-load wins {sum(1 for x in ratios if x > 1)}/{len(ratios)}")
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
