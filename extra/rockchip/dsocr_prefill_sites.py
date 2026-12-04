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

import decode_measure  # noqa: E402,F401  - pins the A76 cluster (4-7) at import. It MUST come before
                          # thread_split.install(): workers inherit the creating thread's affinity, so a
                          # later import leaves the pool unpinned and this script reads ~15% high
                          # (749.1 ms where the pinned bench reads 649.6).
import thread_split  # noqa: E402
thread_split.install()
from tinygrad.llm.kernels import replay_c as RC  # noqa: E402
RC.SITE_TIMING = True          # must precede install: the timers are emitted into the segment source
RC.install()

from tinygrad import Tensor  # noqa: E402
from tinygrad.llm.gguf import gguf_parse  # noqa: E402
from tinygrad.llm.model import Transformer  # noqa: E402
from tinygrad.uop.ops import UOp  # noqa: E402
from kernels.npu import npu_linear as NL  # noqa: E402
from kernels.npu import q8_experts  # noqa: E402

CKPT = ("/home/orangepi/vlm-bench/baseline-20261021/checkpoints/"
        "DeepSeekOCR-3B(A570M)/DeepSeek-OCR-Q8_0.gguf")
ANSI = re.compile(r"\x1b\[[0-9;]*m")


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
  n_q8 = q8_experts.install_q8_experts(model)
  print(f"q8 experts on {n_q8} blocks, shipped segmentation (MAX_CALLS_PER_SEG={RC.MAX_CALLS_PER_SEG})",
        flush=True)

  if "--ref-prompt" in sys.argv:
    # The same 128 tokens run_ref.py gives the reference, so the two totals are on one input.
    from tinygrad.llm.tokenizer import SimpleTokenizer
    _kv, _ = gguf_parse(CKPT)
    _tok = SimpleTokenizer.from_gguf_kv(_kv)
    _TEXT = ("The history of the printing press begins with movable type in East Asia. "
             "By the fifteenth century, metal type and oil-based ink made books cheap enough "
             "for ordinary readers, and the resulting spread of literacy reshaped religion, "
             "science, and politics across Europe. Printers set each page by hand, one letter "
             "at a time, and a single mistake could ruin an entire sheet. ") * 8
    _ids = _tok.encode(_TEXT)[:128]
    print(f"ref prompt: {len(_ids)} ids, first {_ids[:6]}", flush=True)
    ids = Tensor(_ids, dtype="int32").reshape(1, len(_ids))
  else:
    # The input must be a realized contiguous buffer, as `bench_llm` builds it. A lazy view is staged on
    # every forward and the JIT realizes that stage through `Tensor.export`, which substitutes into every
    # in-scope Tensor: measured 12.1 ms per prefill here, and it lands entirely in interval 0 (M619 fixed
    # this in the harness; this probe and its siblings still had the lazy input).
    ids = Tensor([1] + [((i * 37 + 11) % 1000) + 2 for i in range(127)], dtype="int32").reshape(1, 128).contiguous().realize()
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
  # The top-16 print hides the tail: 434 calls here and the first 16 are 91% of the wall, so the
  # remaining 160 ms lives in kernels too small to show. Dump every site with its call count so the
  # tail can be analyzed without re-running the model.
  import json
  out = HERE.parents[1] / "docs/rknpu/results/dsocr-sites.json"
  out.write_text(json.dumps({"wall_ms": round(wall, 2), "band_c": _TEMP(),
                             "sites": [{"kernel": n, "ms": round(ms, 3), "calls": cnt[n]}
                                       for n, ms in per.most_common()]}, indent=1))
  print(f"wrote {out} ({len(per)} sites)", flush=True)
  return 0


def _TEMP() -> float | None:
  try: return float(pathlib.Path("/sys/class/thermal/thermal_zone0/temp").read_text()) / 1000
  except OSError: return None


if __name__ == "__main__":
  raise SystemExit(main())
