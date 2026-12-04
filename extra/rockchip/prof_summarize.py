#!/usr/bin/env python3
"""Summarise a py-spy speedscope profile into text buckets and a folded-stacks file.

Why this exists: py-spy only samples threads that are **on CPU** (verified: a 4 s sleep
contributes 0 of 573 samples at 200 Hz), so a sample count is a share of on-CPU time, not of
wall. It can therefore say *where* host time goes and in what proportion, but it cannot turn
that into milliseconds on its own. This script keeps the two claims apart: it prints shares
only, and names the frame that separates "inside a CPU program" from "in a gap".

`in-program` = the stack contains `--program-frame` (the CPUProgram.__call__ wrapper). Every
stack that does not contain it is host work between two programs -- the residual.

Usage:
  .venv/bin/python extra/rockchip/prof_summarize.py docs/rknpu/results/prof/pyspy-prefill.speedscope.json \
      [--program-frame timed_cpu_call] [--folded docs/rknpu/results/prof/prof.folded] [--top 25]
"""
from __future__ import annotations

import argparse, collections, json, pathlib


def main() -> int:
  ap = argparse.ArgumentParser()
  ap.add_argument("profile", type=pathlib.Path)
  ap.add_argument("--program-frame", default="timed_cpu_call")
  ap.add_argument("--folded", type=pathlib.Path, default=None)
  ap.add_argument("--top", type=int, default=25)
  ap.add_argument("--skip-frames", default="", help="comma-separated frame names to drop from folded output")
  ap.add_argument("--owner-frames", default="timed_exec_kernel,run_linear_prof",
                  help="the step frames whose direct child owns each gap sample")
  args = ap.parse_args()

  j = json.loads(args.profile.read_text())
  frames = j["shared"]["frames"]
  skip = {s for s in args.skip_frames.split(",") if s}

  def name(i: int) -> str:
    f = frames[i]
    return f["name"] or f"<{f.get('file','?')}:{f.get('line',0)}>"

  total = 0
  in_prog = 0
  per_thread: dict[str, int] = {}
  leaf_all: collections.Counter = collections.Counter()
  leaf_gap: collections.Counter = collections.Counter()
  parent_gap: collections.Counter = collections.Counter()
  frames_gap: collections.Counter = collections.Counter()
  owner_leaf: collections.Counter = collections.Counter()
  owner_tot: collections.Counter = collections.Counter()
  owners = [o for o in args.owner_frames.split(",") if o]
  folded: collections.Counter = collections.Counter()

  for prof in j["profiles"]:
    tname = prof.get("name", "?")
    stacks = prof.get("samples") or []
    per_thread[tname] = per_thread.get(tname, 0) + len(stacks)
    for stack in stacks:
      total += 1
      names = [name(i) for i in stack]
      leaf_all[names[-1]] += 1
      is_prog = any(args.program_frame in n for n in names)
      in_prog += is_prog
      path = [n for n in names if n not in skip]
      if path:
        folded[";".join(path)] += 1
      if not is_prog:
        leaf_gap[names[-1]] += 1
        parent_gap[(names[-1], names[-2] if len(names) > 1 else "")] += 1
        for n in names: frames_gap[n] += 1
        # which step inside the executor owns this sample: the deepest owner's direct child
        best = None
        for idx, n in enumerate(names):
          if any(o in n for o in owners): best = idx
        if best is not None:
          child = names[best + 1] if best + 1 < len(names) else names[best] + " (own body)"
          owner_tot[child] += 1
          owner_leaf[(child, names[-1])] += 1

  gap = total - in_prog
  print(f"profile: {args.profile}  ({args.profile.stat().st_size/1024:.0f} KiB)")
  print(f"threads: {per_thread}")
  print(f"on-CPU samples: {total}   in CPU program: {in_prog} ({100*in_prog/max(1,total):.1f}%)"
        f"   in gaps: {gap} ({100*gap/max(1,total):.1f}%)")
  print("NOTE: shares are of on-CPU time; ms comes from the probe's exact timers, not from here.\n")

  def dump(title: str, ctr: collections.Counter, denom: int, n: int) -> None:
    print(f"--- {title} (share of {denom} samples)")
    for k, v in ctr.most_common(n):
      label = k if isinstance(k, str) else f"{k[0]}  <-  {k[1]}"
      print(f"  {100*v/max(1,denom):6.2f}%  {v:6d}  {label}")
    print()

  dump("top leaf frames, all samples", leaf_all, total, args.top)
  dump("gap samples grouped by the step that owns them", owner_tot, max(1, gap), args.top)
  dump("gap samples: (owning step, leaf)", owner_leaf, max(1, gap), args.top + 10)
  dump("top leaf frames, GAP samples only", leaf_gap, max(1, gap), args.top)
  dump("top (leaf <- caller) in gaps", parent_gap, max(1, gap), args.top)
  dump("frames present anywhere in a gap stack", frames_gap, max(1, gap), args.top)

  if args.folded:
    args.folded.write_text("".join(f"{k} {v}\n" for k, v in folded.most_common()))
    print(f"wrote folded stacks {args.folded} ({len(folded)} unique paths, {total} samples)")
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
