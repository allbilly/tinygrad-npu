#!/usr/bin/env bash
# Preflight before any timed run on this board. Read-only: it changes nothing.
#
# Why this exists: the board rebooted once during a 12-row sweep, in the qwen35-4b row, before that row
# wrote a report. Nothing survived to say why - journald is not persistent, /sys/fs/pstore is empty, and
# the row's output was lost in a buffering grep. This checks the state a reboot silently resets, and
# prints GO or NO-GO with the reason, so a run cannot start from a state that would invalidate it.
#
#   extra/rockchip/preflight_rk3588.sh [min_free_mb]
set -u
cd "$(dirname "$0")/../.." || exit 1
need_mb=${1:-4096}
fail=0
say() { printf '%-28s %s\n' "$1" "$2"; }
bad() { printf '%-28s %s\n' "$1" "$2"; fail=1; }

rocket=0; [ -e /dev/accel/accel0 ] && rocket=1

gov=$(cat /sys/devices/system/cpu/cpufreq/policy6/scaling_governor 2>/dev/null)
cur=$(cat /sys/devices/system/cpu/cpufreq/policy6/scaling_cur_freq 2>/dev/null)
if [ "$rocket" = 1 ]; then
  say "cpu6" "gov=${gov:-?} cur=${cur:-?}  (rocket host: not pinnable from userspace)"
elif [ "$gov" = performance ] && [ "$cur" = 2256000 ]; then
  say "cpu6" "performance @ 2256000"
else
  bad "cpu6" "gov=${gov:-?} cur=${cur:-?}  (run prepare_clocks_rk3588.sh as root)"
fi

ddr=$(cat /sys/class/devfreq/dmc/cur_freq 2>/dev/null)
if [ "$rocket" = 1 ]; then
  say "ddr" "${ddr:-N/A}  (no dmc devfreq on this kernel)"
elif [ "$ddr" = 2112000000 ]; then say "ddr" "2112000000"
else bad "ddr" "${ddr:-?}  (528 MHz is 1/4 the bandwidth)"; fi

npu_min=$(cat /sys/class/devfreq/fdab0000.npu/min_freq 2>/dev/null)
npu_cur=$(cat /sys/class/devfreq/fdab0000.npu/cur_freq 2>/dev/null)
if [ -n "$npu_min" ]; then
  [ "$npu_min" = 1000000000 ] && say "npu" "min 1 GHz, cur ${npu_cur}" \
    || bad "npu" "min=${npu_min:-?} cur=${npu_cur:-?}"
elif [ "$rocket" = 1 ]; then
  say "npu clock" "N/A (rocket: no npu devfreq; boot clock applies)"
else
  bad "npu" "min=${npu_min:-?} cur=${npu_cur:-?}"
fi

if [ "$rocket" = 1 ]; then
  say "device" "/dev/accel/accel0 present (rocket)"
elif [ -e /dev/dri/card1 ]; then say "device" "/dev/dri/card1 present"
else bad "device" "/dev/dri/card1 MISSING"; fi

lock=/tmp/rk3588_npu_submit.lock
if [ -e "$lock" ]; then
  holders=$(fuser "$lock" 2>/dev/null | tr -d ' ')
  # /tmp is tmpfs, so after a reboot any lock file is a leftover from a dead process, not a holder.
  if [ -n "$holders" ]; then bad "submit lock" "held by PID $holders"
  else say "submit lock" "stale file, no holder (safe: tmpfs, cleared on boot)"; fi
else say "submit lock" "absent"; fi

orphans=$(pgrep -af 'bench_llm|bench_replay_c|run_ref|onpu.worker' | grep -v pgrep | wc -l)
[ "$orphans" -eq 0 ] && say "orphan procs" "none" || bad "orphan procs" "$orphans running"

free_mb=$(awk '/^MemAvailable:/{print int($2/1024)}' /proc/meminfo)
[ "$free_mb" -ge "$need_mb" ] && say "memory" "${free_mb} MB available (need ${need_mb})" \
  || bad "memory" "${free_mb} MB available, need ${need_mb} (cache drop is denied; reboot to clear)"

if [ "$rocket" = 1 ]; then
  timeouts=$(dmesg 2>/dev/null | grep -c 'NPU job timed out' || true)
  say "npu timeouts (boot)" "${timeouts:-0}"
else
  resets=$(dmesg 2>/dev/null | grep -c 'RKNPU: soft reset' || true)
  [ "${resets:-0}" -eq 0 ] && say "npu resets (boot)" "none" \
    || say "npu resets (boot)" "$resets  (one per process start is normal; more means a wedge)"
fi

temp=$(awk '{printf "%.1f", $1/1000}' /sys/class/thermal/thermal_zone0/temp 2>/dev/null)
say "temperature" "${temp} C"

if [ "$fail" -eq 0 ]; then echo "GO"; exit 0; fi
echo "NO-GO: fix the lines above before timing anything"
exit 2
