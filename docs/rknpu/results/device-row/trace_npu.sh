#!/usr/bin/env bash
# UNTESTED (needs root): does the NPU hold 1 GHz during 2560x4096 submits?
#
# The device row is 400-402 us per submit against the reference's 353.7, with byte-identical
# registers (31/31), ioctl overhead 0.7%, and weight placement excluded (2 MB-aligned 400-402 vs
# offset 394 us). What is left is the NPU's clock/power state, which devfreq reports as 1 GHz but
# which the driver is documented to lower internally. This samples the clock *while* submits run and
# records whatever the driver exposes about load.
#
#   sudo bash docs/rknpu/results/device-row/trace_npu.sh
#
# Writes docs/rknpu/results/device-row/trace.log (fixed name: no dates under docs/rknpu).
set -euo pipefail
[ "$(id -u)" -eq 0 ] || { echo "needs root: sudo bash $0" >&2; exit 2; }
HERE="$(cd "$(dirname "$0")" && pwd)"
ROOT="$(cd "$HERE/../../../.." && pwd)"   # device-row -> results -> rknpu -> docs -> repo
OUT="$HERE/trace.log"
NPU=/sys/class/devfreq/fdab0000.npu
cd "$ROOT"
: > "$OUT"
{
  echo "# npu devfreq: min $(cat $NPU/min_freq) max $(cat $NPU/max_freq) governor $(cat $NPU/governor)"
  echo "# ddr cur $(cat /sys/class/devfreq/dmc/cur_freq)"
  ls /sys/kernel/debug/rknpu 2>/dev/null | sed 's/^/# rknpu debugfs: /' || echo "# no rknpu debugfs node"
} >> "$OUT"

# run a short, fixed submit load and sample the clock underneath it
# The submit must run as the OWNING USER: `/tmp` is sticky and `fs.protected_regular` makes even root
# fail with EACCES on another user's file when CAP_FOWNER is absent (this shell runs in a container).
# Only the sampler needs root.
setpriv --reuid=orangepi --regid=orangepi --init-groups \
  env HOME=/home/orangepi XDG_CACHE_HOME=/home/orangepi/.cache DEV=CPU:CLANG \
  .venv/bin/python -u docs/rknpu/results/split-bench/submit_split.py 40 > /tmp/opencode/trace_submit.out 2>&1 &
WORK=$!
freqs=()
while kill -0 "$WORK" 2>/dev/null; do
  freqs+=("$(cat $NPU/cur_freq 2>/dev/null || echo 0)")
  # whatever the driver exposes about current load, if anything
  for node in freq load power volt; do
    [ -r "/sys/kernel/debug/rknpu/$node" ] && echo "load $node $(cat /sys/kernel/debug/rknpu/$node)" >> "$OUT"
  done
  sleep 0.02
done
wait "$WORK" || true
cat /tmp/opencode/trace_submit.out >> "$OUT"
python3 - <<'PY' >> "$OUT"
import statistics as st, os
# re-read the samples the loop wrote to stdout is not possible here; the loop appends them below
PY
{
  echo "# samples ${#freqs[@]}"
  printf '%s\n' "${freqs[@]}" | sort | uniq -c | sort -rn | head -5 | sed 's/^/# freq /'
} >> "$OUT"
echo "wrote $OUT"
