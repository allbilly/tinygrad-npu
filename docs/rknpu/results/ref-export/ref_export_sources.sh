#!/usr/bin/env bash
# Export the reference decode kernels (source + object) using its own env and argv, using the reference's own
# environment and argv lifted out of `ref-profile/run.sh` (M22: never retype these flags).
# Only two args are changed: --runs 1 (counting, not timing) and --report to a scratch path so the
# existing ref-profile report is not overwritten.
set -euo pipefail
HERE="$(cd "$(dirname "$0")" && pwd)"
R="$HERE/../ref-profile/run.sh"
TREE=/home/orangepi/tg-qwen35-pack-signature-fix
# each `export` line may carry several assignments; env needs one per argument
mapfile -t ENVS < <(grep '^export ' "$R" | sed 's/^export //' | tr ' ' '\n' | grep -v '^$')
ARGS=$(python3 - "$R" <<'PY'
import re, sys
s = open(sys.argv[1]).read().replace('\\\n', ' ')   # join continuations first (a raw-string
m = re.search(r'exec\s+taskset[^\n]*', s)               # regex cannot express backslash-newline)
block = m.group(0)
i = block.index('benchmark_inference')
print(block[i + len('benchmark_inference'):].strip())
PY
)
ARGS=$(printf '%s' "$ARGS" | sed -E 's#--report [^ ]+#--report /tmp/opencode/ref-export-report.json#; s#--runs [^ ]+#--runs 1#')
case "$ARGS" in *'$'*) echo "unexpanded variable left in argv: $ARGS" >&2; exit 2;; esac
cd "$TREE"
export REF_EXPORT_OUT="$HERE/export"
env "${ENVS[@]}" PYTHONPATH="$TREE" taskset -c 4-7 \
  /home/orangepi/pr/tinygrad/.venv/bin/python -u "$HERE/ref_export_sources.py" $ARGS
