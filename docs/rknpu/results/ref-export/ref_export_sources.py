#!/usr/bin/env python3
"""Export the REFERENCE tree's decode-geometry kernels (source + object), replayable elsewhere.

Why: the existing `ref-sources-generated/c-model/` dump is **prefill-shaped** for some kernels -- its
`r_16_32_4` source costs 42.3 us compiled, while the reference profile reports 10.0 us in-model for the
same name -- so replaying those sources measures different work (M122). Every PROGRAM carries its
rendered text in `src[2]` (Ops.SOURCE) and its object in `src[3]`, so the exact decode kernel can be
exported from the reference's own build, without the compiler hook that never fires for these kernels.

Run with the reference's own environment and argv (see ref_export_sources.sh, which lifts both out of
`ref-profile/run.sh`; only --runs/--report change). One plan per captured linear is written; plan 0 is
the decode plan (identified by its `int8_1_*` kernels, as in `ref_kernel_counts.py`).

  docs/rknpu/results/ref-export/ref_export_sources.py   (executed by the .sh wrapper)
"""
from __future__ import annotations
import collections, hashlib, os, pathlib, re, sys

REF = "/home/orangepi/tg-qwen35-pack-signature-fix"
sys.meta_path[:] = [f for f in sys.meta_path if "_EditableFinder" not in type(f).__name__]
sys.path[:] = [REF] + [p for p in sys.path if p not in ("", REF)]

import tinygrad  # noqa: E402

assert tinygrad.__file__ == f"{REF}/tinygrad/__init__.py", tinygrad.__file__

import tinygrad.llm.kernels.rockchip_replay as RR  # noqa: E402

OUT = pathlib.Path(os.environ.get("REF_EXPORT_OUT", "/tmp/opencode/ref-export"))
OUT.mkdir(parents=True, exist_ok=True)
PLANS: list[dict[str, tuple[bytes, bytes]]] = []
orig_init = RR.NativeReplay.__init__


def init_(self, linear, inputs, values, cleaner=None):
  orig_init(self, linear, inputs, values, cleaner)
  rows: dict[str, tuple[bytes, bytes]] = {}
  for call in self.calls:
    body = getattr(call, "body", None)
    if getattr(body, "op", None) is None or body.op.name != "PROGRAM": continue
    try:
      name = re.sub(r"\x1b\[[0-9;]*m", "", str(body.src[0].arg.function_name))
      src, obj = body.src[2].arg, body.src[3].arg
      if isinstance(src, str) and isinstance(obj, (bytes, bytearray)):
        rows.setdefault(name, (src.encode(), bytes(obj)))
    except Exception:
      continue
  PLANS.append(rows)


RR.NativeReplay.__init__ = init_

from extra.rockchip.benchmark_inference import main  # noqa: E402


def report() -> None:
  for i, rows in enumerate(PLANS):
    d = OUT / f"plan{i}"
    d.mkdir(exist_ok=True)
    for name, (src, obj) in rows.items():
      digest = hashlib.sha256(obj).hexdigest()[:12]
      (d / f"{name}__{digest}.c").write_bytes(src)
      (d / f"{name}__{digest}.o").write_bytes(obj)
    print(f"[ref-export] plan {i}: {len(rows)} kernels -> {d}", flush=True)
  print(f"[ref-export] decode plan is the one whose kernel names contain 'int8_1_'; output {OUT}", flush=True)


import atexit  # noqa: E402

atexit.register(report)

if __name__ == "__main__":
  raise SystemExit(main())
