#!/usr/bin/env python3
"""Reconcile the reference's one-output prefill trace by NPU family.

Driver busy time and blocking ioctl wall belong to the submit. The interval
after ioctl return can contain several kinds of work and is not an exclusive
CPU kernel or fused-call duration. Legacy samples give only a driver-based
proxy for that interval because ioctl return times are absent.

  python docs/rknpu/results/ref-gemma4-body/family_reconcile.py [samples.json]
"""
from __future__ import annotations

import collections
import json
import pathlib
import re
import sys

from repro_body import submit_timing

HERE = pathlib.Path(__file__).resolve().parent


def family(label: str) -> str:
    """Group a reference label into the same families our site table prints."""
    name = label.split(":", 1)[1]
    m = re.match(r"rockchip_int8_(\d+)_(\d+)_(\d+)", name)
    if m:
        mm, nn, kk = (int(x) for x in m.groups())
        return f"linear m={mm} n={nn} k={kk}"
    return name


def _spearman(a: list[float], b: list[float]) -> float:
    ra = {v: i for i, v in enumerate(sorted(a))}
    rb = {v: i for i, v in enumerate(sorted(b))}
    x, y = [ra[v] for v in a], [rb[v] for v in b]
    mx, my = sum(x) / len(x), sum(y) / len(y)
    num = sum((xi - mx) * (yi - my) for xi, yi in zip(x, y))
    den = (sum((xi - mx) ** 2 for xi in x) * sum((yi - my) ** 2 for yi in y)) ** 0.5
    return num / den if den else 0.0


def pick_replay(samples: list, replays: list[dict], want: int | None = None) -> tuple[dict, list[tuple]]:
    """Rank separately captured label sequences by correlation, not by request identity."""
    cands = [r for r in replays if r["submits"] == len(samples)]
    if want is not None:
        exact = [r for i, r in enumerate(cands) if r.get("replays_index", i) == want]
        if not exact:
            raise SystemExit(f"no replay {want} with {len(samples)} submits")
        return exact[0], []
    if not cands:
        raise SystemExit(f"no replay with {len(samples)} submits: {[r['submits'] for r in replays]}")
    _, gaps = submit_timing(samples)
    scored = []
    for i, r in enumerate(cands):
        pos = [j for j, l in enumerate(r["labels"]) if l.startswith("ROCKCHIP:")]
        nk = [pos[k + 1] - pos[k] - 1 for k in range(len(pos) - 1)]
        scored.append((_spearman(gaps, nk), i, r))
    scored.sort(reverse=True, key=lambda t: t[0])
    best = scored[0]
    if len(scored) > 1 and best[0] - scored[1][0] < 0.01:
        raise SystemExit(f"replay identity is ambiguous: " + ", ".join(f"idx {i} rho {rho:.3f}" for rho, i, _ in scored))
    return best[2], scored


def main(samples_path: str, replay: int | None = None) -> int:
    samples = json.loads(pathlib.Path(samples_path).read_text())
    labels = json.loads((HERE / "labels.json").read_text())
    timing, gaps = submit_timing(samples)
    if timing["failed_submits"]:
        raise SystemExit(f"{timing['failed_submits']} failed submit ioctls; not a comparable trace")
    measured = timing["ioctl_wall_ms"] is not None
    chosen, scored = pick_replay(samples, labels["replays"], replay)
    if scored:
        print("replay candidates by gap/label rank correlation (not request identity):")
        for rho, i, r in scored:
            print(f"  candidate {i}: rho {rho:.3f}  calls {r['calls']}  submits {r['submits']}")
    else:
        print(f"replay binding: forced candidate, {chosen['calls']} calls")

    full = chosen["labels"]
    npu_pos = [i for i, l in enumerate(full) if l.startswith("ROCKCHIP:")]
    npu = [full[i] for i in npu_pos]
    if len(npu) != len(samples):
        print(f"label/submit mismatch: {len(npu)} vs {len(samples)}")
        return 1

    fams = [family(l) for l in npu]
    single_row = sorted(f for f in set(fams) if "m=1 " in f or f.startswith("rockchip_int8_1_"))
    print(f"samples {len(samples)}  families {len(set(fams))}")
    print(f"m=1 families (also used by the prefill output head): {single_row or 'none'}")
    print(f"entry to last entry {timing['entry_to_entry_ms']:.3f} ms; driver busy {timing['hw_ms']:.3f} ms")
    if measured:
        print(f"entry to last return {timing['entry_to_return_ms']:.3f} ms = blocking ioctl "
              f"{timing['ioctl_wall_ms']:.3f} ms + inter-submit gaps {timing['inter_submit_gap_ms']:.3f} ms")
    else:
        print("blocking ioctl wall, entry to last return, and inter-submit gaps: unknown (legacy)")
        print(f"driver span proxy {timing['driver_span_proxy_ms']:.3f} ms = driver busy "
              f"{timing['hw_ms']:.3f} ms + entry-delta minus driver busy {timing['driver_gap_proxy_ms']:.3f} ms")

    busy, wall, following = collections.Counter(), collections.Counter(), collections.Counter()
    for f, sample in zip(fams, samples):
        busy[f] += sample[1]
        if measured:
            wall[f] += sample[4]
    for f, gap in zip(fams, gaps):
        following[f] += gap
    print()
    after = "after ms" if measured else "after proxy ms"
    print(f"{'family':26s} {'submits':>7s} {'busy ms':>8s} {'ioctl ms':>9s} {after:>14s}")
    for f, n in collections.Counter(fams).most_common():
        ioctl = f"{wall[f] / 1e6:.2f}" if measured else "unknown"
        print(f"{f:26s} {n:7d} {busy[f] / 1e6:8.2f} {ioctl:>9s} {following[f] / 1e6:14.2f}")

    gap_counts, gap_ns = collections.Counter(), collections.Counter()
    for a, b, gap in zip(npu_pos, npu_pos[1:], gaps):
        count = sum(not label.startswith("COPY:") for label in full[a + 1:b])
        bucket = min(count, 2)
        gap_counts[bucket] += 1
        gap_ns[bucket] += gap
    print()
    print("Following intervals are grouped by the preceding submit, not attributed to that family or any CPU kernel.")
    for i, label in enumerate(("0", "1", "2+")):
        print(f"  {label} non-copy CPU labels: {gap_counts[i]} gaps, {gap_ns[i] / 1e6:.2f}"
              f" {'ms' if measured else 'ms proxy'}")
    return 0


if __name__ == "__main__":
    args = [a for a in sys.argv[1:] if not a.startswith("--replay=")]
    want = next((int(a.split("=", 1)[1]) for a in sys.argv[1:] if a.startswith("--replay=")), None)
    sys.exit(main(args[0] if args else str(HERE / "samples-prefill+1.json"), want))
