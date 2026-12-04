#!/usr/bin/env python3
"""Per-call-site class decomposition of ANY model's prefill, at the shipped segmentation.

Same machinery as `dsocr_prefill_sites.py` (`RC.SITE_TIMING` brackets every call inside the generated
segment), but model-agnostic: the MoE repack is installed only when the model has expert tensors.

  DEV=CPU .venv/bin/python extra/rockchip/prefill_sites.py <gguf>
"""
from __future__ import annotations

import collections
import ctypes
import json
import pathlib
import re
import sys
import time

HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))

import decode_measure  # noqa: E402,F401  - pin the A76 cluster. MUST precede thread_split.install():
                          # workers inherit the creating thread's affinity, and importing it later
                          # leaves the pool unpinned (749.1 vs 649.6 ms, a 15% overstatement).
import thread_split  # noqa: E402
thread_split.install()
from tinygrad.llm.kernels import replay_c as RC  # noqa: E402
RC.SITE_TIMING = True          # must precede install: the timers are emitted into the segment source
RC.install()

from tinygrad import Tensor  # noqa: E402
from tinygrad.llm.model import Transformer  # noqa: E402
from tinygrad.uop.ops import UOp  # noqa: E402
from kernels.npu import npu_linear as NL  # noqa: E402

ANSI = re.compile(r"\x1b\[[0-9;]*m")
CKPT = sys.argv[1]


def _TEMP():
  try: return float(pathlib.Path("/sys/class/thermal/thermal_zone0/temp").read_text()) / 1000
  except OSError: return None


def read_sites() -> tuple[list[int], list[int]]:
  nslots = len(RC.SITE_SLOTS)
  ns, n = (ctypes.c_uint64 * nslots)(), (ctypes.c_uint64 * nslots)()
  for lib in (ctypes.CDLL(c.lib_path) for c in RC.COMPILED):
    lib.replay_times(ns, n, nslots)
  return list(ns), list(n)


def main() -> int:
  model, _ = Transformer.from_gguf(CKPT, max_context=512)
  NL.fuse_linears(model)
  NL.replace_linears(model)
  NL.prepare_linears(model)
  if hasattr(model.blk[0], "ffn_gate_exps"):
    from kernels.npu import q8_experts
    n_q8 = q8_experts.install_q8_experts(model)
  else:
    n_q8 = 0
  print(f"q8 experts on {n_q8} blocks, shipped segmentation (MAX_CALLS_PER_SEG={RC.MAX_CALLS_PER_SEG})",
        flush=True)

  ids = Tensor([1] + [((i * 37 + 11) % 1000) + 2 for i in range(127)], dtype="int32").reshape(1, 128)
  tp = Tensor([0.0])
  vs = UOp.variable("start_pos", 0, 511).bind(0)
  model(ids, (vs,), tp).realize()        # capture + compile
  model(ids, (vs,), tp).realize()        # warm replay: counters are cumulative since lib load
  s0, n0 = read_sites()
  t0 = time.perf_counter()
  model(ids, (vs,), tp).realize()
  wall = (time.perf_counter() - t0) * 1e3
  s1, n1 = read_sites()
  s0 += [0] * (len(s1) - len(s0)); n0 += [0] * (len(n1) - len(n0))
  names = [None] * len(RC.SITE_SLOTS)
  for nm, sl in RC.SITE_SLOTS.items():
    names[sl] = nm

  per, cnt = collections.Counter(), collections.Counter()
  for i in range(len(names)):
    d, c = s1[i] - s0[i], n1[i] - n0[i]
    if d > 0 and names[i]:
      per[ANSI.sub("", names[i])] += d / 1e6
      cnt[ANSI.sub("", names[i])] += c
  total = sum(per.values())
  print(f"wall {wall:.1f} ms | attributed {total:.1f} ms ({100 * total / wall:.0f}%) over "
        f"{sum(cnt.values())} calls")
  print(f"\n{'kernel':44}{'ms':>9}{'calls':>7}{'us/call':>10}{'%':>7}")
  for name, ms in per.most_common(20):
    print(f"{name[:44]:44}{ms:9.2f}{cnt[name]:7}{ms / cnt[name] * 1000:10.1f}"
          f"{100 * ms / max(total, 1e-9):6.1f}%")

  def cls(n: str) -> str:
    l = n.lower()
    if "q8_grouped" in l or "q8_experts" in l or "linear" in l: return "GEMM"
    if "attn" in l: return "attention"
    if l.startswith("r_") or "norm" in l or "softmax" in l: return "reduction/norm"
    if l.startswith("e_") or "swiglu" in l: return "elementwise"
    return "other"
  by, byc = collections.Counter(), collections.Counter()
  for n, ms in per.items():
    by[cls(n)] += ms; byc[cls(n)] += cnt[n]
  print(f"\n{'class':16}{'ms':>9}{'calls':>7}{'%':>7}")
  for name, ms in by.most_common():
    print(f"{name:16}{ms:9.2f}{byc[name]:7}{100 * ms / max(total, 1e-9):6.1f}%")
  out = HERE.parents[1] / "docs/rknpu/results/prefill-sites.json"
  out.write_text(json.dumps({"wall_ms": round(wall, 2), "band_c": _TEMP(), "ckpt": CKPT,
                             "sites": [{"kernel": n, "ms": round(ms, 3), "calls": cnt[n]}
                                       for n, ms in per.most_common()]}, indent=1))
  print(f"wrote {out} ({len(per)} sites)", flush=True)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
