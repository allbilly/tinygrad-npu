#!/usr/bin/env python3
"""Run the standard bench_llm protocol with position-indexed kernel replay on.

Every argv flag is passed through unchanged; this wrapper only installs the
patch, so the 3+3 command is identical to the one used for the 1,402.60 ms
baseline.  The replay statistics are printed after the report is written.
"""
from __future__ import annotations

import pathlib
import sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))

from replay_cache import install, stats  # noqa: E402

install()

from bench_llm import main  # noqa: E402

if __name__ == "__main__":
  rc = main()
  print(f"[replay] {stats}", flush=True)
  raise SystemExit(rc)
