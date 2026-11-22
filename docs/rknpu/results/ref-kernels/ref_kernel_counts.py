#!/usr/bin/env python3
"""Count the reference's decode kernels by name, by watching its own replay builder.

Run *inside* the reference tree with its own environment and argv (see ref_kernel_counts.sh, which
lifts both out of `ref-profile/run.sh` -- retyping those flags has silently dropped five of them
before, M22). This file only adds the hook:

  `NativeReplay.__init__` stores `self.calls = [call.without_after for call in linear.src]`, i.e. the
  kernel list of one captured plan. Wrapping it records, per built plan, the histogram of kernel
  function names. Plans built after the first token are the decode plans, and each `calls` list is one
  token's work, so the histogram is calls-per-token by kernel.

  `captured_calls` in the report aggregates by device only (`PROGRAM:CPU 1086`), which is why the
  elementwise row has had no denominator until now.
"""
from __future__ import annotations
import collections, os, pathlib, sys

REF = "/home/orangepi/tg-qwen35-pack-signature-fix"
sys.meta_path[:] = [f for f in sys.meta_path if "_EditableFinder" not in type(f).__name__]
sys.path[:] = [REF] + [p for p in sys.path if p not in ("", REF)]

import tinygrad  # noqa: E402

assert tinygrad.__file__ == f"{REF}/tinygrad/__init__.py", tinygrad.__file__

import tinygrad.llm.kernels.rockchip_replay as RR  # noqa: E402

PLANS: list[dict] = []
orig_init = RR.NativeReplay.__init__


def init_(self, linear, inputs, values, cleaner=None):
  orig_init(self, linear, inputs, values, cleaner)
  hist: collections.Counter = collections.Counter()
  total = 0
  for call in self.calls:
    body = getattr(call, "body", None)
    arg = getattr(getattr(body, "src", [None])[0], "arg", None)
    name = getattr(arg, "function_name", None) or getattr(arg, "name", None) or "?"
    # names carry ANSI colour codes from the renderer's specialisation; strip for a stable key
    name = __import__("re").sub(r"\x1b\[[0-9;]*m", "", str(name))
    hist[name] += 1
    total += 1
  PLANS.append({"n": total, "hist": hist})


RR.NativeReplay.__init__ = init_

from extra.rockchip.benchmark_inference import main  # noqa: E402


def report() -> None:
  out = pathlib.Path(os.environ.get("REF_KERNEL_OUT", "/tmp/opencode/ref-kernel-counts.txt"))
  out.parent.mkdir(parents=True, exist_ok=True)
  with out.open("w") as f:
    f.write(f"plans built: {len(PLANS)}\n")
    for i, p in enumerate(PLANS):
      f.write(f"\n# plan {i} ({p['n']} calls)\n")
      for name, n in p["hist"].most_common():
        f.write(f"{n:6d}  {name}\n")
  # stdout summary: the last plan is the decode plan (built after the first token, reused per token)
  if PLANS:
    last = PLANS[-1]
    print(f"\n[ref-kernels] {len(PLANS)} plans; last plan {last['n']} calls, {len(last['hist'])} distinct", flush=True)
    for name, n in last["hist"].most_common(20):
      print(f"  {n:6d}  {name}", flush=True)
  print(f"[ref-kernels] full table: {out}", flush=True)


import atexit  # noqa: E402

atexit.register(report)

if __name__ == "__main__":
  raise SystemExit(main())
