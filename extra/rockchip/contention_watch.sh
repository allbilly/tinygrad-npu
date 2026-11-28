#!/usr/bin/env bash
# Sample the reclaim / memory-pressure counters and temperature while a benchmark runs.
#
# Why: two Gemma4 runs with identical argv and identical pinned clocks differed by 3.4% in decode
# (11.36 at 68-71 C vs 10.98 at 78-81 C), and the hot run's step_ms showed intermittent 100+ ms
# spikes clustered early in each trial. Uniform thermal derating raises every step by a few percent;
# it does not produce 20 ms stalls. Those are the signature of memory reclaim, so this records the
# counters that can confirm or refute it:
#   pgscan_kswapd / pgsteal_kswapd  - pages the kernel reclaimed in the background
#   pgmajfault                      - faults that had to read back from the SD card
#   workingset_refault              - pages evicted and immediately needed again (the pathological case)
#   MemAvailable                    - headroom the page cache is allowed to use
#
# Usage: contention_watch.sh <pid> <outfile>
set -u
PID=${1:?pid}
OUT=${2:?outfile}
: > "$OUT"
# The NPU clock is the one documented hardware blind spot: the driver lowers cur_freq to 800 MHz under
# sustained load even with min_freq == max_freq == 1 GHz, and the reports only sample at trial
# boundaries (trial_clock_drift_hz read 0.0 in every row). A per-2s sample is the only way to see it.
NPUF=/sys/class/devfreq/fdab0000.npu/cur_freq
CPU6F=/sys/devices/system/cpu/cpufreq/policy6/scaling_cur_freq
echo "# t_s temp_c memavail_mb kswapd_cpu_pct pgscan_kswapd pgsteal_kswapd pgmajfault refault npu_hz cpu6_hz" >> "$OUT"
T0=$(date +%s)
prev_cpu=$(awk '{print $14+$15}' /proc/$PID/stat 2>/dev/null || echo 0)
prev_wall=$(date +%s%N)
while kill -0 "$PID" 2>/dev/null; do
  now=$(date +%s); wall=$(date +%s%N)
  temp=$(awk '{printf "%.1f", $1/1000}' /sys/class/thermal/thermal_zone0/temp)
  avail=$(awk '/^MemAvailable:/{print int($2/1024)}' /proc/meminfo)
  cur_cpu=$(awk '{print $14+$15}' /proc/$PID/stat 2>/dev/null || echo "$prev_cpu")
  dt=$(( (wall - prev_wall) / 1000000 )); [ "$dt" -lt 1 ] && dt=1
  pct=$(awk -v d=$((cur_cpu-prev_cpu)) -v t=$dt 'BEGIN{printf "%.1f", 100*d/t}')
  prev_cpu=$cur_cpu; prev_wall=$wall
  read -r scan steal maj refault < <(awk '
    /^pgscan_kswapd /{s=$2} /^pgsteal_kswapd /{st=$2} /^pgmajfault /{mj=$2}
    /^workingset_refault /{rf=$2} END{print s+0, st+0, mj+0, rf+0}' /proc/vmstat)
  echo "$((now-T0)) $temp $avail $pct $scan $steal $maj $refault $(cat $NPUF 2>/dev/null || echo NA) $(cat $CPU6F 2>/dev/null || echo NA)" >> "$OUT"
  sleep 2
done
echo "# done" >> "$OUT"
