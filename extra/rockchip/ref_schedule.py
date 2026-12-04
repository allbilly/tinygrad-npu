#!/usr/bin/env python3
"""The reference's prefill schedule, from its own replay, and the class diff against ours.

The reference compiles one C function for a whole prefill and calls it once. `NativeReplay` can emit a
per-call timestamp for every statement when `ONPU_REPLAY_PROFILE=1` and dump the ordered
(label, ns) list when `ONPU_REPLAY_CALLS_OUT` names a file, so the schedule is observable without
editing the reference tree:

  REF_PROFILE=1 REF_DUMP_C=<dir>/c .venv/bin/python docs/rknpu/results/ref-gemma4-body/repro_body.py \
      --out-dir docs/rknpu/results/ref-gemma4-schedule/run

This reads the result and puts both engines' prefill in one table, class by class. It answers the only
question that decides the port: which class holds the reference's 189 ms outside the submits, and what
does it run there.

  .venv/bin/python extra/rockchip/ref_schedule.py docs/rknpu/results/ref-gemma4-schedule
"""
from __future__ import annotations

import collections
import json
import pathlib
import sys

# Our side: the SDK-prefill site log, the configuration the certified cell runs. `run-sdk.log` is the
# 493.5 ms instrumented pass; its absolute numbers are inflated by the per-site counters, so only its
# shares are used, never its total.
OURS_LOG = pathlib.Path("docs/rknpu/results/gemma4-prefill-sites/run-sdk.log")


def load_calls(path: pathlib.Path) -> list[list[tuple[str, int]]]:
  segments = []
  for line in path.read_text().splitlines():
    if not line.strip():
      continue
    row = json.loads(line)
    segments.append([(str(label), int(ns)) for label, ns in row["calls"]])
  return segments


def aggregate(segments: list[list[tuple[str, int]]]) -> tuple[collections.Counter, collections.Counter]:
  total = collections.Counter()
  count = collections.Counter()
  for segment in segments:
    for label, ns in segment:
      total[label] += ns
      count[label] += 1
  return total, count


def kind(label: str) -> str:
  """One class name per call, in the reference's own vocabulary."""
  name = label.split(":", 1)[1] if ":" in label else label
  if label.startswith("COPY:"):
    return "copy (host)"
  if name.startswith("rockchip_int8_"):
    return "linear " + "_".join(name.split("_")[2:5])
  if "attention" in name or "attn" in name:
    return "attention"
  if "gelu" in name or "silu" in name or "swiglu" in name:
    return "activation / pack"
  if "quant" in name or "row" in name or "pack" in name:
    return "quantise / pack"
  if "embed" in name:
    return "embedding"
  if "norm" in name or "rms" in name:
    return "norm"
  return name


def ours_by_kernel(log: pathlib.Path) -> dict[str, tuple[float, int]]:
  """Parse our site table: `kernel  ms  calls  us/call  %`. Rows under 2% are aggregated as `other`."""
  rows: dict[str, tuple[float, int]] = {}
  for line in log.read_text().splitlines():
    parts = line.split()
    if len(parts) != 5 or not parts[0][0].isalpha():
      continue
    try:
      ms, calls = float(parts[1]), int(parts[2])
    except ValueError:
      continue
    rows[parts[0]] = (ms, calls)
  return rows


def our_kind(kernel: str) -> str:
  if kernel.startswith("rockchip_linear_"):
    return "linear " + "_".join(kernel.split("_")[2:5])
  if "attn" in kernel:
    return "attention"
  if "gelu" in kernel or "silu" in kernel:
    return "activation / pack"
  if kernel.startswith("qz_") or "pack" in kernel:
    return "quantise / pack"
  if "argmax" in kernel or "embed" in kernel:
    return "embedding"
  if kernel.startswith("r_"):
    return "row preparation"
  return "elementwise / other"


def main(argv: list[str]) -> int:
  root = pathlib.Path(argv[1] if len(argv) > 1 else "docs/rknpu/results/ref-gemma4-schedule")
  # `run3` holds the first trace taken with the exec-env shim (the probe's `sitecustomize` reaching
  # the worker); the driver stops before admission because the app's own proof rejects a profiling
  # replay, which is exactly why the trace is diagnostic only.
  calls = next((p for p in (root / "run3" / "calls.jsonl", root / "run" / "calls.jsonl") if p.exists()),
               root / "run3" / "calls.jsonl")
  if not calls.exists(): raise SystemExit(f"no calls trace at {calls}: run repro_body.py with REF_PROFILE=1")
  segments = load_calls(calls)
  # The 128-token prefill is the first capture and the one whose total matches the row's TTFT.
  # Later segments are the decode replays (277 submits) and, in the wide-tile cohort, a second
  # prefill shape. Print every segment so a mis-pick is visible rather than silent.
  for i, segment in enumerate(segments):
    print(f"  replay {i}: {len(segment):5d} calls  {sum(ns for _, ns in segment) / 1e6:8.2f} ms")
  prefill_index = 0
  prefill = segments[prefill_index]
  total_ns, count = aggregate(segments)
  pre_ms = sum(ns for _, ns in prefill) / 1e6
  print(f"replays captured: {len(segments)}; prefill is replay #{prefill_index} "
        f"({len(prefill)} calls, {pre_ms:.2f} ms of replay-tracked work)")
  print(f"all replays: {sum(ns for s in segments for _, ns in s) / 1e6:.2f} ms, {sum(len(s) for s in segments)} calls")

  print("\n== the reference's prefill, by kernel (sorted by time)")
  print(f"{'kernel':52s} {'ms':>8} {'calls':>6} {'us/call':>8}")
  rows = sorted(((ns / 1e6, count[label], label) for label, ns in total_ns.items()), reverse=True)
  # Only the prefill's own calls: recompute counts restricted to the prefill replay.
  pcount = collections.Counter(label for label, _ in prefill)
  ptotal = collections.Counter()
  for label, ns in prefill: ptotal[label] += ns
  rows = sorted(((ns / 1e6, pcount[label], label) for label, ns in ptotal.items()), reverse=True)
  for ms, n, label in rows:
    print(f"{label:52s} {ms:8.3f} {n:6d} {ms / n * 1000:8.1f}")

  ref_classes: collections.Counter = collections.Counter()
  ref_calls: collections.Counter = collections.Counter()
  for label, ns in prefill:
    ref_classes[kind(label)] += ns / 1e6
    ref_calls[kind(label)] += 1
  ours = ours_by_kernel(OURS_LOG)
  our_classes: collections.Counter = collections.Counter()
  our_calls: collections.Counter = collections.Counter()
  for kernel, (ms, n) in ours.items():
    our_classes[our_kind(kernel)] += ms
    our_calls[our_kind(kernel)] += n

  print("\n== class comparison, prefill only (ours: run-sdk.log sites, shares not absolutes)")
  print(f"{'class':30s} {'ours ms':>9} {'ref ms':>9} {'ours calls':>11} {'ref calls':>10}")
  for name in sorted(set(ref_classes) | set(our_classes), key=lambda k: -(our_classes[k] + ref_classes[k])):
    print(f"{name:30s} {our_classes[name]:9.2f} {ref_classes[name]:9.2f} {our_calls[name]:11d} {ref_calls[name]:10d}")
  print(f"{'TOTAL':30s} {sum(our_classes.values()):9.2f} {sum(ref_classes.values()):9.2f} "
        f"{sum(our_calls.values()):11d} {sum(ref_calls.values()):10d}")

  out = root / "schedule.json"
  out.write_text(json.dumps({
      "prefill_replay": prefill_index, "replays": len(segments),
      "prefill_calls": [{"label": label, "ns": ns} for label, ns in prefill],
      "ref_classes_ms": dict(ref_classes), "ref_class_calls": dict(ref_calls),
      "our_classes_ms": dict(our_classes), "our_class_calls": dict(our_calls),
  }, indent=1) + "\n")
  print(f"\nwrote {out}")
  return 0


if __name__ == "__main__":
  raise SystemExit(main(sys.argv))
