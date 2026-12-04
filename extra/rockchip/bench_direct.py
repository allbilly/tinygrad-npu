#!/usr/bin/env python3
"""Run bench_threaded's 3+3 protocol with direct kernel dispatch on.

Same shape as bench_threaded.py: install the four-way split, then hand every
argument to bench_llm verbatim.  The only addition is the direct-dispatch
patch, which removes the pm_exec PatternMatcher traversal while keeping the
per-call resolution in exec_kernel/exec_copy.
"""
from __future__ import annotations

import pathlib
import runpy
import sys

HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))

import thread_split  # noqa: E402
from direct_dispatch import install, stats  # noqa: E402


def main() -> int:
  argv = sys.argv[1:]
  if argv[:1] == ["--"]: argv = argv[1:]
  thread_split.install()
  install()
  print(f"thread_split: {len(thread_split.THREAD_SPLIT)} kernels, {thread_split.THREAD_SPLIT_THREADS} threads: "
        f"{sorted(thread_split.THREAD_SPLIT)}", flush=True)
  sys.argv = [str(HERE / "bench_llm.py"), *argv]
  runpy.run_path(str(HERE / "bench_llm.py"), run_name="__main__")
  print(f"[dispatch] {stats}", flush=True)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
