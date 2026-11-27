#!/usr/bin/env python3
"""Roll the reference's per-call profile up into the same classes we report, for a fair comparison.

`ONPU_REPLAY_CALLS_OUT` writes one JSON line per captured call: `{"calls": [[label, ns], ...]}`.
Per-kernel joins between the two engines are impossible (this tree and the reference share one kernel
name out of 31 and 36), so the only honest comparison is by class, with the class definitions written
down once:

  GEMM        anything that is the INT8/linear/matmul engine work
  attention   the attention kernels (scores, softmax, value)
  norm        RMS norm / quantise-preparation helpers
  copy        casts, layout copies, KV store
  other       everything else (activations, RoPE, indexing)

  python extra/rockchip/ref_call_rollup.py [path.jsonl] [--top 25]
"""
from __future__ import annotations

import collections
import json
import pathlib
import sys

CLASSES = (
    ("GEMM", ("linear", "matmul", "gemm", "mm")),
    ("attention", ("attention", "attn", "softmax")),
    ("norm", ("norm", "rms", "quant")),
    ("copy", ("copy", "cast", "store")),
)


def classify(label: str) -> str:
  low = label.lower()
  for name, needles in CLASSES:
    if any(n in low for n in needles):
      return name
  return "other"


def main() -> int:
  args = [a for a in sys.argv[1:] if not a.startswith("--")]
  top = 25
  if "--top" in sys.argv:
    top = int(sys.argv[sys.argv.index("--top") + 1])
  path = pathlib.Path(args[0] if args else
                      "/home/orangepi/pr/tinygrad/docs/rknpu/results/ref-calls.jsonl")
  if not path.exists():
    raise SystemExit(f"{path} missing: run `run_ref.py --profile` first")

  per_label: collections.Counter = collections.Counter()
  counts: collections.Counter = collections.Counter()
  lines = 0
  for line in path.read_text().splitlines():
    if not line.strip():
      continue
    rec = json.loads(line)
    calls = rec.get("calls") or []
    if not calls:
      continue
    lines += 1
    for label, ns in calls:
      per_label[label] += ns
      counts[label] += 1
  if not lines:
    raise SystemExit("no calls in the dump")

  total = sum(per_label.values()) / 1e6
  print(f"{path.name}: {lines} captured calls, {total:.2f} ms total, "
        f"{total / lines:.2f} ms per call\n")
  print(f"{'label':46}{'ms':>10}{'calls':>8}{'us/call':>10}{'%':>7}")
  for label, ns in per_label.most_common(top):
    ms = ns / 1e6
    print(f"{label[:46]:46}{ms:10.2f}{counts[label]:8}{ms / counts[label] * 1000:10.1f}"
          f"{100 * ms / total:6.1f}%")

  print(f"\n{'class':12}{'ms':>10}{'calls':>8}{'%':>7}")
  by_class: collections.Counter = collections.Counter()
  by_class_calls: collections.Counter = collections.Counter()
  for label, ns in per_label.items():
    by_class[classify(label)] += ns
    by_class_calls[classify(label)] += counts[label]
  for name in ("GEMM", "attention", "norm", "copy", "other"):
    if by_class[name]:
      print(f"{name:12}{by_class[name] / 1e6:10.2f}{by_class_calls[name]:8}"
            f"{100 * by_class[name] / 1e6 / total:6.1f}%")
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
