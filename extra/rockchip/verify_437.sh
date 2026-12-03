#!/usr/bin/env bash
# Verify the gemma4 row against 437.36 with the clocks actually pinned, then close qwen35-4b.
#
# Refuses rather than runs unpinned: every number this board produced after the reboot came from
# `ondemand` governors. The 5.6 ms gap to the reference is smaller than the difference between the
# two clock bases measured on 2026-12-04 (456.8 pinned against 443.0 ondemand on a change worth
# 22 ms paired), so an unpinned run cannot decide it either way.
#
#   sudo /home/orangepi/oNPU/scripts/prepare_clocks_rk3588.sh
#   bash extra/rockchip/verify_437.sh
set -u
cd /home/orangepi/pr/tinygrad || exit 1
CK=/home/orangepi/vlm-bench/baseline-20261021/checkpoints
OUT=docs/rknpu/results
LOG=$OUT/verify-437.log
: > "$LOG"
say() { echo "$*" | tee -a "$LOG"; }

check() {
  local gov ddr npumin
  gov=$(cat /sys/devices/system/cpu/cpufreq/policy6/scaling_governor)
  ddr=$(cat /sys/class/devfreq/dmc/cur_freq)
  npumin=$(cat /sys/class/devfreq/fdab0000.npu/min_freq)
  say "clocks: cpu6=$gov ddr=$ddr npu_min=$npumin"
  [ "$gov" = performance ] && [ "$ddr" = 2112000000 ] && [ "$npumin" = 1000000000 ] || {
    say "REFUSING: clocks are not pinned. Run: sudo /home/orangepi/oNPU/scripts/prepare_clocks_rk3588.sh"
    exit 2; }
}

wait_cool() {
  local t
  t=$(awk '{printf "%.0f", $1/1000}' /sys/class/thermal/thermal_zone0/temp)
  while [ "$t" -gt 65 ]; do sleep 10; t=$(awk '{printf "%.0f", $1/1000}' /sys/class/thermal/thermal_zone0/temp); done
}

check
wait_cool
say "=== gemma4-e2b $(date -u +%H:%M:%S)"
DEV=CPU timeout 1800 .venv/bin/python -u extra/rockchip/bench_replay_c.py \
  --ckpt "$CK/Gemma4-E2B/google_gemma-4-E2B-it-Q8_0.gguf" --name verify437-gemma4 \
  --out "$OUT/verify437-gemma4" --npu --prompt 128 --gen 63 --context 512 \
  --warmups 3 --runs 3 2>&1 | grep -E "median ttft|wrote report" | tail -2 | tee -a "$LOG"

# Qwen3.5-4B is the row that OOMed with eleven checkpoints in page cache. It runs last, alone, and
# only if the board has room: the OOM killed the process and the driver then timed out submits.
# Off by default: this row OOMed and took the board down once (nine RKNPU soft resets on submits
# that blocked in reclaim). Run it deliberately with `--with-4b`, with the page cache dropped.
if [ "${1:-}" != "--with-4b" ]; then say "skip qwen35-4b (pass --with-4b to include it)"; say "done $(date -u +%H:%M:%S)"; exit 0; fi
avail=$(awk '/MemAvailable/{print int($2/1024)}' /proc/meminfo)
say "MemAvailable ${avail} MB before qwen35-4b"
if [ "$avail" -lt 9000 ]; then
  say "SKIP qwen35-4b: needs the page cache dropped first (sudo sh -c 'sync; echo 3 > /proc/sys/vm/drop_caches')"
else
  wait_cool
  say "=== qwen35-4b $(date -u +%H:%M:%S)"
  DEV=CPU timeout 1800 .venv/bin/python -u extra/rockchip/bench_replay_c.py \
    --ckpt "$CK/Qwen3.5-4B/Qwen3.5-4B-Q8_0.gguf" --name verify437-qwen35-4b \
    --out "$OUT/verify437-qwen35-4b" --npu --prompt 128 --gen 63 --context 512 \
    --warmups 3 --runs 3 2>&1 | grep -E "median ttft|wrote report|Killed" | tail -2 | tee -a "$LOG"
fi
say "done $(date -u +%H:%M:%S)"
