#!/usr/bin/env python3
"""Per-interval wall of ONE decode step, ours against the reference's own decode ledger.

The decode step has one `rockchip_attn` call per block, so the same segmentation the prefill table
uses works here: an interval starts at one attention call's start and ends at the next one's.
Interval 0 is everything before block 0's attention (embedding and the start of block 0), interval
k holds block k-1's second half plus block k's head, and the last interval holds block 34's second
half plus the output head.

Ours comes from `replay_c.SITE_STAMPS`, one clock read per marker, bracketed by a clock read before
and after the step. The reference column is its ordered call ledger, median of its decode replays,
with the same marker and the same edge rule - so both columns are wall, neither is a device busy
time, and neither is a sum of per-call timers.

  DEV=CPU python extra/rockchip/probe_decode_layers.py <gguf> [steps]
"""
from __future__ import annotations

import ctypes, json, pathlib, statistics as st, sys, time

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
import decode_measure  # noqa: F401  # import pins affinity to the A76 cluster
import thread_split; thread_split.install()
from tinygrad.llm.kernels import replay_c as RC
RC.REPLAY_SOURCE_OUT = None
RC.SITE_STAMPS = True
RC.install()

from tinygrad import Device, Tensor
from tinygrad.llm.gguf import gguf_parse
from tinygrad.llm.model import Transformer
from tinygrad.uop.ops import UOp
from kernels.npu import npu_linear as NL

REF = pathlib.Path(__file__).resolve().parents[2] / "docs/rknpu/results/ref-gemma4-schedule/run3/calls.jsonl"


def ref_intervals() -> list[float]:
  reps = []
  for line in REF.open():
    calls = json.loads(line)["calls"]
    total = sum(ns for _, ns in calls) / 1e6
    if 2600 < len(calls) < 2700 and 80 < total < 90: reps.append(calls)
  if not reps: raise SystemExit(f"no decode replays found in {REF}")
  rows = []
  for calls in reps:
    starts = [i for i, (n, _) in enumerate(calls) if "attention" in n]
    if len(starts) != 35: raise SystemExit(f"{len(starts)} attention markers, expected 35")
    edges = [0] + starts + [len(calls)]
    rows.append([sum(ns for _, ns in calls[a:b]) / 1e6 for a, b in zip(edges, edges[1:])])
  return [st.median(r[i] for r in rows) for i in range(len(rows[0]))]


def main() -> int:
  ckpt = sys.argv[1]
  steps = int(sys.argv[2]) if len(sys.argv) > 2 else 16
  kv, _ = gguf_parse(ckpt)
  vocab = len(kv["tokenizer.ggml.tokens"])
  ids = [1] + [(i * 37 + 11) % (vocab - 1) + 1 for i in range(127)]
  model, _ = Transformer.from_gguf(ckpt, max_context=512)
  NL.fuse_linears(model); NL.replace_linears(model); NL.prepare_linears(model)
  tp, var = Tensor([0.0]), UOp.variable("start_pos", 0, 511)
  # Feed the previous token back, the way `bench_llm.trial` does. A fresh `Tensor([[cur]])` per step
  # is a PYTHON-device allocation plus a realize, and it lands in interval 0, which then measures the
  # probe's loop instead of the row (measured: 30.8 ms against 1.0 for the reference).
  out = model(Tensor(ids, dtype="int32").reshape(1, -1), (var.bind(0),), tp).realize()
  for s in range(5):  # the first 1-row step emits the decode segment, so warm past it
    out = model(out, (var.bind(128 + s),), tp).realize()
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

  per_trial, wall = [], []
  for s in range(steps):
    drain()
    t0 = time.monotonic_ns()
    out = model(out, (var.bind(128 + 5 + s),), tp).realize()
    t1 = time.monotonic_ns()
    _ = int(out.item())
    stamps = read()
    if len(stamps) < 30: continue
    edges = [t0] + stamps + [t1]
    per_trial.append([(b - a) / 1e6 for a, b in zip(edges, edges[1:])])
    wall.append((t1 - t0) / 1e6)
  if not per_trial: raise SystemExit("no stamps collected")
  width = {len(r) for r in per_trial}
  if width != {36}: raise SystemExit(f"inconsistent interval counts {width}")
  ours = [st.median(r[i] for r in per_trial) for i in range(36)]
  spread = [max(r[i] for r in per_trial) - min(r[i] for r in per_trial) for i in range(36)]
  ref = ref_intervals()
  if len(ref) != 36: raise SystemExit(f"reference has {len(ref)} intervals, expected 36")

  print(f"decode step, median of {len(per_trial)} trials: wall {st.median(wall):.2f} ms "
        f"({1000 / st.median(wall):.2f} tok/s), spread {max(wall) - min(wall):.2f} ms")
  print("| Interval | Covers | ref (ms) | ours (ms) | gap (ms) | ours spread |")
  print("| -------: | ------ | -------: | --------: | -------: | ----------: |")
  for i, (r, o, s) in enumerate(zip(ref, ours, spread, strict=True)):
    covers = ("prologue (entry)" if i == 0 else "blk 34 rest + head" if i == 35
              else f"blk {i - 1} rest + blk {i} head")
    print(f"| {i:8d} | {covers:20s} | {r:8.3f} | {o:9.3f} | {o - r:+8.3f} | {s:11.3f} |")
  print(f"| total | | {sum(ref):8.3f} | {sum(ours):9.3f} | {sum(ours) - sum(ref):+8.3f} | |")
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
