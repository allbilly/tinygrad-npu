"""The reference's prefill host split, from its own submit timestamps.

`ioctl_probe.c` records a monotonic timestamp before every submit, and the submit blocks, so
`ts[i] - ts[i-1] - hw[i-1]` is the host work done between submit i-1 and submit i. Pairing the
samples with `NativeReplay.labels` (same order) attributes that work to the kernel that preceded
it, which is the only way to compare host classes with the reference without its instrumented
component profile.

Usage: python extra/rockchip/ref_host_split.py <samples.json> <labels.json>
"""
from __future__ import annotations

import collections
import json
import sys


def main(samples_path: str, labels_path: str) -> int:
    samples = json.load(open(samples_path))
    labels = json.load(open(labels_path))
    replays = [r for r in labels["replays"] if r["submits"] == len(samples)]
    if not replays:
        print(f"no replay with {len(samples)} submits; replays: {[r['submits'] for r in labels['replays']]}")
        return 1
    # Only ROCKCHIP programs submit; COPY entries are memcpy on the host.
    npu = [l for l in replays[0]["labels"] if l.startswith("ROCKCHIP:")]
    npu = [l.split(":", 1)[1] for l in npu]
    if len(npu) != len(samples):
        print(f"label/submit mismatch: {len(npu)} labels vs {len(samples)} samples")
        return 1

    # Map each NPU submit to its index in the full label list, so the labels between two submits
    # (the CPU kernels that run in that gap) can be attributed to it.
    full = replays[0]["labels"]
    npu_pos = [i for i, l in enumerate(full) if l.startswith("ROCKCHIP:")]
    by = collections.Counter()
    cpu = collections.Counter()
    total = 0.0
    for i in range(1, len(samples)):
        ts, hw, _tasks, _cores = samples[i]
        prev_ts, prev_hw, _pt, _pc = samples[i - 1]
        host_ms = (ts - prev_ts - prev_hw) / 1e6
        by[npu[i - 1]] += host_ms
        between = full[npu_pos[i - 1] + 1:npu_pos[i]]
        work = [l.split(":", 1)[1] for l in between if not l.startswith("COPY:")]
        copies = sum(1 for l in between if l.startswith("COPY:"))
        if work:
            # The CPU kernel(s) in this gap own it; split evenly when several share it. A gap with
            # only copies is attributed to a COPY bucket, not to a kernel it does not contain.
            for w in dict.fromkeys(work):
                cpu[w] += host_ms / len(dict.fromkeys(work))
        elif copies:
            cpu["<copy>"] += host_ms
        total += host_ms
    span = (samples[-1][0] - samples[0][0]) / 1e6
    device = sum(s[1] for s in samples) / 1e6
    print(f"submits {len(samples)}  device {device:.1f} ms  span {span:.1f} ms  "
          f"host between submits {total:.1f} ms")
    print("host by CPU kernel (the work between two submits):")
    for name, ms in cpu.most_common(18):
        print(f"  {ms:8.2f} ms  {name}")
    print("host by preceding NPU family:")
    for name, ms in by.most_common(8):
        print(f"  {ms:8.2f} ms  {name}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1], sys.argv[2]))
