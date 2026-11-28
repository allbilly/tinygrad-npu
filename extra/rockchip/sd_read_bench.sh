#!/usr/bin/env bash
# Queued SD read benchmark: waits for the pinned 12-model sweep to exit, then measures the card.
#
# It must not run during the sweep: a cache drop would evict the model a trial is using, and a concurrent
# read would contend for the same device. So it blocks on the runner pid first.
#
# Arms, because they answer different questions:
#   cold   - page cache dropped, so the number is the card
#   warm   - what the page cache hides
#   direct - O_DIRECT, bypassing the cache without needing a drop
set -u
cd /home/orangepi/pr/tinygrad || exit 1
LOG=docs/rknpu/results/sd_read.log
: > "$LOG"
say() { echo "$*" | tee -a "$LOG"; }

RUNNER=${1:-0}
if [ "$RUNNER" != 0 ]; then
  waited=0
  while kill -0 "$RUNNER" 2>/dev/null && [ "$waited" -lt 7200 ]; do sleep 10; waited=$((waited+10)); done
  say "runner ${RUNNER} gone after ${waited}s wait ($(date -u +%H:%M:%S))"
else
  say "no runner pid given, measuring immediately"
fi

CK=/home/orangepi/vlm-bench/baseline-20261021/checkpoints/Qwen3.5-4B/Qwen3.5-4B-Q8_0.gguf
say "file $(basename "$CK") $(( $(stat -c %s "$CK") / 1024 / 1024 )) MB on $(findmnt -no SOURCE /)"
drop() { printf 'orangepi\n' | sudo -S sh -c 'sync; echo 3 > /proc/sys/vm/drop_caches' 2>/dev/null; }
arm() { local label=$1; shift; say "$(printf '%-14s %s' "$label" "$(dd if="$CK" of=/dev/null "$@" 2>&1 | tail -1)")"; }

drop; arm "cold 1M"   bs=1M  count=1024
      arm "warm 1M"   bs=1M  count=1024
drop; arm "cold 128k" bs=128k count=8192
      arm "direct 1M" bs=1M  count=1024 iflag=direct
      arm "direct 4M" bs=4M  count=256  iflag=direct
say "done $(date -u +%H:%M:%S)"
