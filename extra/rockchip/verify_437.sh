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

# Qwen3.5-4B runs last here and unconditionally. It was gated behind `--with-4b` while its staging
# cost 9.76 GiB and the row died with exit 137 behind a full page cache; `prepare_linears` now frees
# the 4249 MiB of dead staging buffers, so it stages at 5508 MiB and completes in about 175 s with
# one flagged reset (M621). The MemAvailable check below is a memory precondition, not a hiding
# place: it names the remedy (drop the page cache) instead of skipping silently.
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
