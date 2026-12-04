#!/usr/bin/env python3
"""Log every _TinyJit creation and call, without editing the archive tree.

The open question is whether the prefill path really forks into multiple `_TinyJit`
objects (`rockchip.py:834` keys a `variants` dict on `(device, dtype, max_shape)`). If it
does, each new key starts at `cnt == 0` and pays a full "jit-ignore" pass.

This patches `tinygrad.engine.jit._TinyJit` at import time and runs the benchmark in the
same process, so the archive tree stays byte-identical.

Usage (run from the archive tree):
  python /home/orangepi/pr/tinygrad/extra/rockchip/trace_jit_calls.py -- <benchmark args>
"""
from __future__ import annotations

import json
import os
import runpy
import sys

ARCHIVE = "/home/orangepi/tg-qwen35-pack-signature-fix"


def main() -> int:
    argv = [a for a in sys.argv[1:] if a != "--"]
    if not argv:
        print("no benchmark args given", file=sys.stderr)
        return 2

    os.chdir(ARCHIVE)
    # The archive tree must win over this checkout, or the import resolves to the port.
    sys.path = [ARCHIVE] + [p for p in sys.path if p and "pr/tinygrad" not in p and p != ARCHIVE]

    import tinygrad.engine.jit as jitmod
    assert jitmod.__file__.startswith(ARCHIVE), f"wrong tinygrad: {jitmod.__file__}"

    created = {"n": 0, "greedy_forward": 0}
    orig_init = jitmod._TinyJit.__init__
    orig_call = jitmod._TinyJit.__call__

    def traced_init(self, fxn=None, captured=None, prune=False, **kwargs):
        orig_init(self, fxn, captured, prune, **kwargs)
        created["n"] += 1
        name = getattr(fxn, "__name__", None)
        # ONPU_FIX_SKIP_IGNORE=1 tests whether the cnt==0 "jit-ignore" pass can be dropped:
        # start the prefill JIT at cnt=1 so its first call captures instead. Only the first
        # greedy_forward object (greedy_prefill_jit) is touched; greedy_rollout_jit is not
        # used by this path (decode runs through the scalar `step` JIT).
        if name == "greedy_forward":
            created["greedy_forward"] += 1
            if os.environ.get("ONPU_FIX_SKIP_IGNORE") == "1" and created["greedy_forward"] == 1 and self.fxn is not None:
                self.cnt = 1
                print(json.dumps({"event": "patch", "fix": "prefill cnt=1 (skip jit-ignore)"}), flush=True)
        print(json.dumps({"event": "jit_new", "n": created["n"], "id": id(self),
                          "fxn": name, "cnt": self.cnt}), flush=True)

    def traced_call(self, *args, **kwargs):
        before = self.cnt
        result = orig_call(self, *args, **kwargs)
        captured = getattr(self, "captured", None)
        print(json.dumps({"event": "jit_call", "id": id(self), "fxn": getattr(self.fxn, "__name__", None),
                          "cnt_before": before, "cnt_after": self.cnt,
                          "native_runs": getattr(captured, "native_runs", None),
                          "warmed": getattr(captured, "warmed", None),
                          "captured_id": id(captured) if captured is not None else None,
                          "reason": getattr(captured, "reason", None)}), flush=True)
        return result

    jitmod._TinyJit.__init__ = traced_init
    jitmod._TinyJit.__call__ = traced_call

    # ONPU_FIX_WARMED=1 tests the proposed fix without editing the archive: the capture
    # pass (cnt==1) already executed the graph, so a wrapper built from it has nothing to
    # warm and should start warmed.
    if os.environ.get("ONPU_FIX_WARMED") == "1":
        from tinygrad.llm.kernels.rockchip_replay import RockchipCapturedJit
        orig_wrap_init = RockchipCapturedJit.__init__

        def warmed_init(self, captured, cleaner=None, *, program_transform=None):
            orig_wrap_init(self, captured, cleaner, program_transform=program_transform)
            self.warmed = True

        RockchipCapturedJit.__init__ = warmed_init
        print(json.dumps({"event": "patch", "fix": "warmed=True on wrap"}), flush=True)

    sys.argv = ["benchmark_inference"] + argv
    runpy.run_module("extra.rockchip.benchmark_inference", run_name="__main__")
    return 0


if __name__ == "__main__":
    sys.exit(main())
