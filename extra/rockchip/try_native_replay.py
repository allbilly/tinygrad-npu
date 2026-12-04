#!/usr/bin/env python3
"""Install RockchipCapturedJit on the prefill JIT in the ported tree and time it.

The replay layer is ported but not yet wired through the archive's `in_phase` machinery
(1,071 lines, including the preparation-pool program transform). This tests the replay
**alone**: after the prefill JIT captures, wrap its `CapturedJit` in `RockchipCapturedJit`
with no `program_transform`, and see whether the prefill drops from ~22.4 s toward ~1.2 s.

If it does, the replay is what collapses the per-program dispatch and the remaining work is
wiring. If it does not, the `reason` logged here says why.

Only the first `greedy_forward` JIT (greedy_prefill_jit) is wrapped; decode is left alone so
its number stays comparable.

Usage (from ~/pr/tinygrad):
  DEV=CPU .venv/bin/python extra/rockchip/try_native_replay.py -- <bench_llm args>
"""
from __future__ import annotations

import json
import os
import runpy
import sys

HERE = os.path.dirname(os.path.abspath(__file__))


def main() -> int:
    argv = [a for a in sys.argv[1:] if a != "--"]
    if not argv:
        print("no bench_llm args given", file=sys.stderr)
        return 2

    sys.path.insert(0, HERE)
    import tinygrad.engine.jit as jitmod
    from tinygrad.llm.kernels.rockchip_replay import RockchipCapturedJit

    state = {"seen": 0, "wrapped": 0, "failed": 0}
    first = {"id": None}
    orig_call = jitmod._TinyJit.__call__

    def wrapped_call(self, *args, **kwargs):
        result = orig_call(self, *args, **kwargs)
        name = getattr(self.fxn, "__name__", None)
        # This tree's model has only forward(); prefill_jit is created first (model.py:813).
        if name == "forward":
            if first["id"] is None: first["id"] = id(self)
            if id(self) != first["id"]:
                return result
            state["seen"] += 1
            captured = getattr(self, "captured", None)
            if captured is not None and not isinstance(captured, RockchipCapturedJit):
                try:
                    self.captured = RockchipCapturedJit(captured, None)
                    state["wrapped"] += 1
                    print(json.dumps({"event": "wrapped", "captured_id": id(self.captured)}), flush=True)
                except Exception as exc:
                    state["failed"] += 1
                    print(json.dumps({"event": "wrap_failed",
                                      "err": f"{type(exc).__name__}: {exc}"}), flush=True)
            elif isinstance(captured, RockchipCapturedJit):
                print(json.dumps({"event": "replay_state", "reason": captured.reason,
                                  "warmed": captured.warmed,
                                  "native_runs": captured.native_runs}), flush=True)
        return result

    jitmod._TinyJit.__call__ = wrapped_call
    print(json.dumps({"event": "patch", "target": "prefill RockchipCapturedJit"}), flush=True)

    sys.argv = ["bench_llm"] + argv
    try:
        runpy.run_path(os.path.join(HERE, "bench_llm.py"), run_name="__main__")
    finally:
        print(json.dumps({"event": "summary", **state}), flush=True)
    return 0


if __name__ == "__main__":
    sys.exit(main())
