#!/usr/bin/env python3
"""Per-block wall of ONE DSOCR prefill, segmented at its one attention call per block.

Same rule as the gemma4 tables: an interval starts at one `rockchip_attn` call's start and ends at
the next one's, so interval k holds block k-1's second half plus block k's head. DSOCR has 12 blocks
and therefore 12 markers, giving 13 intervals; interval 0 is the embedding and block 0's QKV, the
last interval is block 11's second half plus the head.

Ours only. The reference's profile JSON for this model carries per-call labels and bindings without
durations, and no ordered call ledger for it exists on disk, so a measured per-layer reference column
would need its stack run with `ONPU_REPLAY_CALLS_OUT`. Its total prefill is 564.2 ms at 79.5-82.2 C.

  DEV=CPU python extra/rockchip/dsocr_prefill_layers.py
"""
from __future__ import annotations

import ctypes, pathlib, statistics as st, sys, time

HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import decode_measure  # noqa: E402,F401  # pins the A76 cluster before thread_split.install()
import thread_split  # noqa: E402
thread_split.install()
from tinygrad.llm.kernels import replay_c as RC  # noqa: E402
RC.REPLAY_SOURCE_OUT = None
RC.SITE_STAMPS = True
RC.install()

from tinygrad import Tensor  # noqa: E402
from tinygrad.llm.model import Transformer  # noqa: E402
from tinygrad.uop.ops import UOp  # noqa: E402
import npu_linear as NL  # noqa: E402
import q8_experts  # noqa: E402

CKPT = ("/home/orangepi/vlm-bench/baseline-20261021/checkpoints/"
        "DeepSeekOCR-3B(A570M)/DeepSeek-OCR-Q8_0.gguf")


def main() -> int:
  trials = int(sys.argv[1]) if len(sys.argv) > 1 else 3
  model, _ = Transformer.from_gguf(CKPT, max_context=512)
  NL.fuse_linears(model); NL.replace_linears(model); NL.prepare_linears(model)
  print(f"q8 experts on {q8_experts.install_q8_experts(model)} blocks", flush=True)
  ids = Tensor([1] + [((i * 37 + 11) % 1000) + 2 for i in range(127)], dtype="int32").reshape(1, 128)
  tp, vs = Tensor([0.0]), UOp.variable("start_pos", 0, 511).bind(0)
  model(ids, (vs,), tp).realize()   # capture: segments are emitted on the replay
  model(ids, (vs,), tp).realize()   # warm replay, and populate the name table
  libs = [ctypes.CDLL(c.lib_path) for c in RC.COMPILED]

  def drain():
    ns = (ctypes.c_uint64 * 4096)(); ids_ = (ctypes.c_int * 4096)(); n = ctypes.c_int(0)
    for lib in libs:
      if hasattr(lib, "replay_stamps"): lib.replay_stamps(ns, ids_, ctypes.byref(n))

  def read() -> list[int]:
    out: list[int] = []
    ns = (ctypes.c_uint64 * 4096)(); ids_ = (ctypes.c_int * 4096)(); n = ctypes.c_int(0)
    for lib in libs:
      if not hasattr(lib, "replay_stamps"): continue
      lib.replay_stamps(ns, ids_, ctypes.byref(n))
      out.extend(int(ns[i]) for i in range(n.value))
    return out

  rows, walls = [], []
  for _ in range(trials):
    drain()
    t0 = time.monotonic_ns()
    model(ids, (vs,), tp).realize()
    t1 = time.monotonic_ns()
    stamps = read()
    if len(stamps) < 10: continue
    edges = [t0] + stamps + [t1]
    rows.append([(b - a) / 1e6 for a, b in zip(edges, edges[1:])])
    walls.append((t1 - t0) / 1e6)
  if not rows: raise SystemExit("no stamps collected")
  width = {len(r) for r in rows}
  if width != {13}: raise SystemExit(f"inconsistent interval counts {width}")
  ours = [st.median(r[i] for r in rows) for i in range(13)]
  spread = [max(r[i] for r in rows) - min(r[i] for r in rows) for i in range(13)]
  print(f"one 128-token prefill, median of {len(rows)}: wall {st.median(walls):.1f} ms")
  print("| Interval | Covers | ours (ms) | spread (ms) |")
  print("| -------: | ------ | --------: | ----------: |")
  for i, o in enumerate(ours):
    covers = ("prologue (embedding + blk 0 head)" if i == 0 else "blk 11 rest + head" if i == 12
              else f"blk {i - 1} rest + blk {i} head")
    print(f"| {i:8d} | {covers:32s} | {o:9.2f} | {spread[i]:11.2f} |")
  print(f"| total | | {sum(ours):9.2f} | {sum(spread):11.2f} |")
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
