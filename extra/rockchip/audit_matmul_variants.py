#!/usr/bin/env python3
"""Count which Rockchip*Matmul variants a model actually instantiates.

`RockchipProgram.__call__` picks the class from the compiled object's binary length and
marker, so the caller never names it -- a grep for `RockchipBatchedMatmul(` finds nothing
even when it is used every layer. This wraps all four constructors and counts **unique
instances** per class name, because `RockchipRoutedMatmul.__init__` and
`RockchipBucketedMatmul.__init__` both call `RockchipGroupedMatmul.__init__` via super().

Purpose: decide the scope of a NativeReplay port. Variants this model never uses do not
need to be ported.

Usage (from the archive tree):
  python .../audit_matmul_variants.py -- <benchmark_inference args>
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
    sys.path = [ARCHIVE] + [p for p in sys.path if p and "pr/tinygrad" not in p and p != ARCHIVE]

    import tinygrad.runtime.ops_rockchip as ops
    assert ops.__file__.startswith(ARCHIVE), f"wrong tree: {ops.__file__}"

    seen: dict[str, set[int]] = {}
    originals = {}
    for name in ("RockchipMatmul", "RockchipBatchedMatmul", "RockchipGroupedMatmul",
                 "RockchipRoutedMatmul", "RockchipBucketedMatmul"):
        cls = getattr(ops, name)
        originals[name] = cls.__init__

        def make(original):
            def counted(self, *args, **kwargs):
                original(self, *args, **kwargs)
                # Key by the concrete type, not by which __init__ ran, so a super() call
                # from a subclass does not create a second bucket.
                seen.setdefault(type(self).__name__, set()).add(id(self))
            return counted

        cls.__init__ = make(originals[name])

    print(json.dumps({"event": "patch", "classes": sorted(originals)}), flush=True)

    sys.argv = ["benchmark_inference"] + argv
    try:
        runpy.run_module("extra.rockchip.benchmark_inference", run_name="__main__")
    finally:
        print(json.dumps({"event": "matmul_variants",
                          "instances": {k: len(v) for k, v in sorted(seen.items())}}), flush=True)
    return 0


if __name__ == "__main__":
    sys.exit(main())
