#!/usr/bin/env python3
"""Paired ABBA report for the 2B comparison.

Reads docs/rknpu/results/abba-2b.log (one `<label>: <tps> tok/s  <ms> ms/token` line per arm) and
reports the cross pairs as ratios. A ratio below 1.0 means ours is faster. Pairing is by round:
`ref, ours, ours, ref`, so the two cross pairs in a round share a thermal window.
"""
from __future__ import annotations

import collections, pathlib, re, statistics as st, sys

LINE = re.compile(r"(round-(\d+)-(\d+)-(ref|ours)): ([\d.]+) tok/s\s+([\d.]+) ms/token")


def main(path: str) -> int:
    rows = []
    for line in pathlib.Path(path).read_text().split("\n"):
        m = LINE.search(line)
        if m:
            rows.append((int(m.group(2)), int(m.group(3)), m.group(4), float(m.group(6))))
    if not rows:
        print("no arms parsed"); return 1
    by_round = collections.defaultdict(dict)
    for rnd, order, arm, ms in rows:
        by_round[rnd][(order, arm)] = ms
    print(f"{'round':>5} {'ref1':>8} {'ours1':>8} {'ours2':>8} {'ref2':>8} {'r1':>7} {'r2':>7}")
    ratios = []
    for rnd in sorted(by_round):
        d = by_round[rnd]
        try:
            ref1, ours1 = d[(1, "ref")], d[(2, "ours")]
            ours2, ref2 = d[(3, "ours")], d[(4, "ref")]
        except KeyError:
            print(f"{rnd:>5}  incomplete"); continue
        r1, r2 = ours1 / ref1, ours2 / ref2
        ratios += [r1, r2]
        print(f"{rnd:>5} {ref1:8.2f} {ours1:8.2f} {ours2:8.2f} {ref2:8.2f} {r1:7.4f} {r2:7.4f}")
    if not ratios:
        print("no complete rounds"); return 1
    wins = sum(1 for r in ratios if r < 1.0)
    print(f"\ncross pairs: {wins}/{len(ratios)} ours faster; median ratio {st.median(ratios):.4f} "
          f"({(st.median(ratios)-1)*100:+.2f}%)")
    print(f"spread: ours {min(r for r in ratios):.4f}..{max(r for r in ratios):.4f}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1] if len(sys.argv) > 1 else "docs/rknpu/results/abba-2b.log"))
