#!/bin/sh
# Canonical invocation for every harness in this directory.
# The environment is part of the command, so it lives here instead of in someone's memory:
#   - DEV=CPU:CLANG     the default CPU device uses LLVM and fails on this tree's programs
#   - CACHELEVEL=0      only for dumps that must recompile; not set by default
# Usage: ./run.sh <script.py> [args...]
set -e
cd "$(dirname "$0")/../../.."
exec env DEV=CPU:CLANG .venv/bin/python -u "docs/rknpu/results/split-bench/$@"
