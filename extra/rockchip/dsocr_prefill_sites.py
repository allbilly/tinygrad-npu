#!/usr/bin/env python3
"""Per-call-site class decomposition of the DSOCR prefill, at the SHIPPED segmentation.

`RC.CALL_TRACE` requires one operation per segment (`replay_c.py:150`), so it cannot measure the shipped
64-call segments - and the one-call-per-segment variant put 75% of this model's wall outside the emitted
calls. `RC.SITE_TIMING` instead brackets every call *inside* the generated segment with `clock_gettime`
and accumulates into `rt_ns[]`/`rt_n[]`, readable through `lib.replay_times`. Nothing is split, ablated or
stubbed, so the table is the shipped graph.

  DEV=CPU .venv/bin/python extra/rockchip/dsocr_prefill_sites.py
"""
from __future__ import annotations

import collections
import ctypes
import pathlib
import re
import sys
import time

HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))

import thread_split  # noqa: E402
thread_split.install()
from tinygrad.llm.kernels import replay_c as RC  # noqa: E402
RC.SITE_TIMING = True          # must precede install: the timers are emitted into the segment source
RC.install()

from tinygrad import Tensor  # noqa: E402
from tinygrad.llm.gguf import gguf_parse  # noqa: E402
from tinygrad.llm.model import Transformer  # noqa: E402
from tinygrad.uop.ops import UOp  # noqa: E402
import npu_linear as NL  # noqa: E402
import q8_experts  # noqa: E402

CKPT = ("/home/orangepi/vlm-bench/baseline-20261021/checkpoints/"
        "DeepSeekOCR-3B(A570M)/DeepSeek-OCR-Q8_0.gguf")
ANSI = re.compile(r"\x1b\[[0-9;]*m")


def read_sites() -> tuple[list[int], list[int]]:
  nslots = len(RC.SITE_SLOTS)
  ns, n = (ctypes.c_uint64 * nslots)(), (ctypes.c_uint64 * nslots)()
  for lib in (ctypes.CDLL(c.lib_path) for c in RC.COMPILED):
    lib.replay_times(ns, n)
  return list(ns), list(n)


def main() -> int:
  model, _ = Transformer.from_gguf(CKPT, max_context=512)
  NL.fuse_linears(model)
  NL.replace_linears(model)
  NL.prepare_linears(model)
  n_q8 = q8_experts.install_q8_experts(model)
  print(f"q8 experts on {n_q8} blocks, shipped segmentation (MAX_CALLS_PER_SEG={RC.MAX_CALLS_PER_SEG})",
        flush=True)

  ids = Tensor([1] + [((i * 37 + 11) % 1000) + 2 for i in range(127)], dtype="int32").reshape(1, 128)
  tp = Tensor([0.0])
  vs = UOp.variable("start_pos", 0, 511).bind(0)
  model(ids, (vs,), tp).realize()        # capture + compile; the segments are emitted on the NEXT call
  model(ids, (vs,), tp).realize()        # WARM replay: the counters are cumulative since lib load, so the
                                         # baseline must be taken after a replay has actually happened
  s0, n0 = read_sites()
  t0 = time.perf_counter()
  model(ids, (vs,), tp).realize()
  wall = (time.perf_counter() - t0) * 1e3
  s1, n1 = read_sites()
  # The slot table is empty until the replay emits its segments, so the baseline read can be shorter.
  s0 += [0] * (len(s1) - len(s0)); n0 += [0] * (len(n1) - len(n0))
  # SITE_SLOTS is populated when the segments are emitted, which happens on the replay call - so the
  # name table must be built AFTER it, not after the capture.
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
  print(f"\n{'kernel':40}{'ms':>9}{'calls':>7}{'us/call':>10}{'%':>7}")
  for name, ms in per.most_common(16):
    print(f"{name[:40]:40}{ms:9.2f}{cnt[name]:7}{ms / cnt[name] * 1000:10.1f}"
          f"{100 * ms / max(total, 1e-9):6.1f}%")


  def cls(n: str) -> str:
    l = n.lower()
    if "q8_grouped" in l or "q8_experts" in l or "linear" in l: return "GEMM"
    if "attn" in l: return "attention"
    if l.startswith("r_") or "norm" in l: return "reduction/norm"
    if l.startswith("e_") or "swiglu" in l: return "elementwise"
    return "other"
  # Why did the replay attach or not? `install()` only wraps run_linear(jit=True, Ops.LINEAR); every
  # other case records a reason here.
  print(f"\nreplay stats: compiled {len(RC.COMPILED)} | calls_c {RC.stats.get('calls_c', 0)} | "
        f"calls_py {RC.stats.get('calls_py', 0)} | fell_back {RC.stats.get('fell_back', 0)}", flush=True)
  print(f"  envelope c_ms {RC.stats.get('c_ms', 0):.1f} | sites {total:.1f} | "
        f"arr_ms {RC.stats.get('arr_ms', 0):.1f} | py_ms {RC.stats.get('py_ms', 0):.1f} | "
        f"segs {RC.stats.get('segs', 0)} | wall {wall:.1f}", flush=True)
  reasons = RC.stats.get("reasons") or {}
  for tag, n in sorted(reasons.items(), key=lambda kv: -kv[1])[:8]:
    print(f"  reason x{n}: {tag}", flush=True)
  by, byc = collections.Counter(), collections.Counter()
  for n, ms in per.items():
    by[cls(n)] += ms
    byc[cls(n)] += cnt[n]
  print(f"\n{'class':16}{'ms':>9}{'calls':>7}{'%':>7}")
  for name, ms in by.most_common():
    print(f"{name:16}{ms:9.2f}{byc[name]:7}{100 * ms / max(total, 1e-9):6.1f}%")
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
