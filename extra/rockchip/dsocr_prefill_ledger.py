#!/usr/bin/env python3
"""By-class ledger for the DSOCR **non-expert** prefill.

The expert GEMM is 55% of this model's prefill and structurally floored, so the row's remaining lever is the
non-expert 436 ms (pinned). This measures it the same way `attr_by_name.py` measures Gemma4: one call per
emitted segment, so each `by_seg` sample is one kernel's in-model time - no isolation, no multiplication.

The expert bodies are zeroed (`Q8Plan.grouped`/`__call__` return zeros) exactly as `bench_dsocr_npu.py
--ablate-q8` does, so what remains is attention, norms, the dense path and the copies.

  DEV=CPU .venv/bin/python extra/rockchip/dsocr_prefill_ledger.py
"""
from __future__ import annotations

import collections
import pathlib
import re
import sys
import time

HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))

import thread_split  # noqa: E402
thread_split.install()
from tinygrad.llm.kernels import replay_c as RC  # noqa: E402
RC.install()
RC.COLLECT_STATS = True
RC.MAX_CALLS_PER_SEG = 1        # one kernel per C segment, so by_seg names a single call

import numpy as np  # noqa: E402
from tinygrad import Tensor, dtypes  # noqa: E402
from tinygrad.llm.gguf import gguf_parse  # noqa: E402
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
  n_q8 = q8_experts.install_q8_experts(model)

  # NOTE: the ablate arm is NOT used here. Replacing the expert GEMM with `Tensor.zeros` leaves the
  # gather/scatter and activation ops on full-size tensors, so the ablate arm carries overhead the base
  # arm does not (measured: 1541.6 ms of the 1717 ms wall fell outside the emitted calls). The shipped
  # graph is measured instead and the expert kernels are attributed by name.
  print(f"q8 installed on {n_q8} blocks, shipped expert bodies (no ablation)", flush=True)

  seen: list = []
  _orig = RC.Compiled.run
  def run(self, ctx, opaque_runner):
    if not seen or seen[-1] is not self:
      seen.append(self)
    return _orig(self, ctx, opaque_runner)
  RC.Compiled.run = run

  # The input must be a realized contiguous buffer, as `bench_llm` builds it. A lazy view is staged on
  # every forward and the JIT realizes that stage through `Tensor.export`, which substitutes into every
  # in-scope Tensor: measured 12.1 ms per prefill here, and it lands entirely in interval 0 (M619 fixed
  # this in the harness; this probe and its siblings still had the lazy input).
  ids = Tensor([1] + [((i * 37 + 11) % 1000) + 2 for i in range(127)], dtype="int32").reshape(1, 128).contiguous().realize()
  tp = Tensor([0.0])
  vs = UOp.variable("start_pos", 0, 511).bind(0)
  model(ids, (vs,), tp).realize()          # capture
  RC.stats["by_seg"].clear(); RC.stats["c_ms"] = 0.0; RC.stats["segs"] = 0
  t0 = time.perf_counter()
  model(ids, (vs,), tp).realize()
  wall = (time.perf_counter() - t0) * 1e3

  comp = seen[-1]
  mapping, i = {}, 0
  for kind, payload in comp.plan:
    if kind == "c":
      mapping[payload] = comp.names[i] if i < len(comp.names) else f"call{i}"
      i += 1
  per, cnt = collections.Counter(), collections.Counter()
  for (cid, seg), ms in RC.stats["by_seg"].items():
    if cid != id(comp):
      continue
    name = re.sub(r"\x1b\[[0-9;]*m", "", mapping.get(seg, seg))
    per[name] += ms
    cnt[name] += 1

  total = sum(per.values())
  print(f"wall {wall:.1f} ms | sum by name {total:.1f} ms over {sum(cnt.values())} calls | "
        f"outside {wall - total:.1f} ms")
  print(f"\n{'kernel':34}{'ms':>9}{'calls':>7}{'us/call':>9}{'%':>7}")
  for name, ms in per.most_common(16):
    print(f"{name[:34]:34}{ms:9.2f}{cnt[name]:7}{ms / cnt[name] * 1000:9.1f}{100 * ms / total:6.1f}%")

  def cls(n: str) -> str:
    l = n.lower()
    if "attn" in l or "softmax" in l: return "attention"
    if "linear" in l or "matmul" in l or "int8" in l: return "GEMM"
    if l.startswith("r_") or "norm" in l: return "reduction/norm"
    if l.startswith("e_"): return "elementwise"
    return "other/embed"
  by, byc = collections.Counter(), collections.Counter()
  for n, ms in per.items():
    by[cls(n)] += ms
    byc[cls(n)] += cnt[n]
  print(f"\n{'class':16}{'ms':>9}{'calls':>7}{'%':>7}")
  for name, ms in by.most_common():
    print(f"{name:16}{ms:9.2f}{byc[name]:7}{100 * ms / total:6.1f}%")
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
