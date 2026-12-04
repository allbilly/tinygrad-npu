#!/usr/bin/env bash
# Refuse to start a measurement when the board is not quiet.
#
# Two measurements in this session were invalidated by my own stray work, not by the model: a 2.3 GB model
# load ran during DSOCR's trials (prefill_npu 323.6 -> 208.9 -> 31.5 ms), and a 99%-CPU `grep` over the
# session history ran during Gemma4's (1625.6 ms against a normal 592.2). Neither was visible in the report,
# because the clock-drift gate only sees the clocks.
#
# Usage: bench_guard.sh [--wait] [seconds]
#   exit 0  board is quiet
#   exit 1  busy (--wait keeps waiting up to `seconds`, default 300)
set -u

WAIT=0; LIMIT=300
[ "${1:-}" = "--wait" ] && { WAIT=1; LIMIT=${2:-300}; }

busy() {
  local load
  load=$(awk '{print $1}' /proc/loadavg)
  # Anything at or above 1.5 on an 8-core board means real work besides us. opcode/codex are exempt below.
  awk -v l="$load" 'BEGIN{exit !(l >= 1.5)}' && { echo "BUSY: load1=$load"; return 0; }
  # Skip our own process and every ancestor: the invoking shell's command line contains the very script
  # names this matches, so a plain pgrep reports the caller as busy forever (observed: it matched its own
  # `bash -c ... prefill_sites.py ...` wrapper).
  local p q anc=" $$ "
  q=$$
  while [ "$q" != 0 ] && [ -r /proc/$q/stat ]; do
    q=$(awk '{print $4}' /proc/$q/stat 2>/dev/null); anc="$anc$q "
  done
  for p in $(pgrep -f '[b]ench_replay_c|[b]ench_dsocr_npu|[p]refill_sites|[r]etime_api_exact|[r]etime_model|[o]npu.worker' 2>/dev/null); do
    case "$anc" in *" $p "*) continue;; esac
    echo "BUSY: pid $p is $(tr '\0' ' ' < /proc/$p/cmdline | cut -c1-80)"; return 0
  done
  return 1
}

waited=0
while busy; do
  if [ "$WAIT" = 0 ] || [ "$waited" -ge "$LIMIT" ]; then
    echo "refusing to measure: board is not quiet"; exit 1
  fi
  sleep 5; waited=$((waited+5))
done
load=$(awk '{print $1}' /proc/loadavg)
temp=$(awk '{printf "%.1f", $1/1000}' /sys/class/thermal/thermal_zone0/temp)
echo "quiet: load1=$load temp=${temp}C mem_avail=$(awk '/^MemAvailable:/{print int($2/1024)}' /proc/meminfo)MB"
exit 0
