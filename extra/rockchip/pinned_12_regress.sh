#!/usr/bin/env bash
# Re-measure the 12 rows ONE MODEL AT A TIME, dropping the page cache before each.
#
# Why this exists: `pinned_12.sh` runs the 12 models back to back in one process chain, so by the last
# rows the page cache holds ~12 checkpoints (up to 60 GB of pages on a 15 GB board) and the kernel is
# reclaiming under the benchmark. Measured cost of that, same argv and same pinned clocks:
#
#   DSOCR   clean artefact  prefill_npu_ms 27.2 / 27.2 / 37.9   ttft 634.2 / 644.8 / 695.9   decode 38.36
#           sweep last row  prefill_npu_ms 84.1 / 32.6 / 64.7   ttft 847.2 / 709.7 / 929.7   decode 28.44
#   Gemma4  clean artefact  11.36 tok/s at 68-71 C              10.98 tok/s at 78-81 C
#
# The device-time field is measured around the submit, so a submit that blocks on page allocation is
# indistinguishable from slow NPU work in the headline. One row per boot-fresh cache removes it.
#
# Clock pins are checked, never applied (prepare_clocks_rk3588.sh is the canonical script and is
# root-owned). The cache drop is best-effort: `sudo -n` may be denied, and the log says which happened.
set -u
cd /home/orangepi/pr/tinygrad || exit 1
CK=/home/orangepi/vlm-bench/baseline-20261021/checkpoints
OUT=docs/rknpu/results
PREFIX=${PREFIX:-regress}
LOG=${LOG:-$OUT/pinned12-regress.log}
: > "$LOG"

say() { echo "$*" | tee -a "$LOG"; }

gov6=$(cat /sys/devices/system/cpu/cpufreq/policy6/scaling_governor)
ddr=$(cat /sys/class/devfreq/dmc/cur_freq)
npu_min=$(cat /sys/class/devfreq/fdab0000.npu/min_freq)
say "clocks: cpu6=$gov6 ddr=$ddr npu_min=$npu_min"
[ "$gov6" = performance ] && [ "$ddr" = 2112000000 ] && [ "$npu_min" = 1000000000 ] || {
  say "REFUSING: clocks are not pinned"; exit 2; }
# Full state check, not just clocks: a reboot also clears the submit lock, orphans and the page cache,
# and one of those is a plausible cause of the reboot that killed this sweep in its first row.
"$(dirname "$0")/preflight_rk3588.sh" "${MIN_FREE_MB:-4096}" | tee -a "$LOG" || {
  say "REFUSING: preflight failed"; exit 2; }

# Every row must start from the same state, and there are two state variables that move the number:
# the page cache (measured: DSOCR prefill_npu 27.2 -> 84.1 ms on the same argv) and temperature
# (measured: Gemma4 11.36 tok/s at 68-71 C vs 10.98 at 78-81 C). The board cools from 84 C to 64 C in
# about five minutes when idle, so waiting costs little and removes the drift instead of recording it.
T_START=${T_START:-65}
# Every measured trial waits for this ceiling, so the run's own heat cannot walk the band upward inside
# the run. Reproduced cause: qwen35-4b 1212.9 / 1251.7 / 1402.4 at 79.5 -> 83.2 C (15.6% spread).
COOL_TO=${COOL_TO:-78}
T_MIN=${T_MIN:-58}

# A soft reset is the driver timing out a submit. Counting it before and after a row turns a wedged
# row into a named stop instead of a 30-minute timeout (qwen35-2b burned 25 minutes this way).
resets() { dmesg 2>/dev/null | grep -c 'soft reset'; }

# The gate used to be one-sided: a 45 C cold start passed it and produced a 45% spread. Warm the
# board with the smoke matmul rather than waiting, since idle does not warm it at all.
warm_board() {
  local t cap=$((SECONDS + 900))
  t=$(awk '{printf "%.0f", $1/1000}' /sys/class/thermal/thermal_zone0/temp)
  while [ "$t" -lt "$T_MIN" ] && [ "$SECONDS" -lt "$cap" ]; do
    timeout 120 .venv/bin/python extra/rockchip/smoke_matmul.py >/dev/null 2>&1
    t=$(awk '{printf "%.0f", $1/1000}' /sys/class/thermal/thermal_zone0/temp)
  done
  say "  warm start: ${t}C (floor ${T_MIN}C)"
}

wait_cool() {
  local t
  t=$(awk '{printf "%.0f", $1/1000}' /sys/class/thermal/thermal_zone0/temp)
  while [ "$t" -gt "$T_START" ]; do sleep 10; t=$(awk '{printf "%.0f", $1/1000}' /sys/class/thermal/thermal_zone0/temp); done
}

drop_caches() {
  if sudo -n sh -c 'sync; echo 3 > /proc/sys/vm/drop_caches' 2>/dev/null; then
    say "  cache drop: ok, MemAvailable=$(awk '/^MemAvailable:/{print int($2/1024)}' /proc/meminfo) MB"
  else
    say "  cache drop: DENIED (sudo -n); row runs with whatever cache exists"
  fi
}

run() { # name ckpt [extra args...]
  local name=$1 ck=$2; shift 2
  local dir="$OUT/$PREFIX-$name"
  if [ -f "$dir/report.json" ] && \
     [ "$(.venv/bin/python -c "import json;print(len(json.load(open('$dir/report.json'))['ttft_ms']))" 2>/dev/null)" = 3 ]; then
    say "=== $name SKIP (3 trials)"; return
  fi
  [ -f "$ck" ] || { say "=== $name MISSING CHECKPOINT $ck"; return; }
  local need=${MIN_FREE_MB:-4096}
  local free_mb; free_mb=$(awk '/^MemAvailable:/{print int($2/1024)}' /proc/meminfo)
  if [ "$free_mb" -lt "$need" ]; then
    say "=== $name ABORT: MemAvailable ${free_mb} MB < ${need} MB (page cache is not droppable here)"
    exit 4
  fi
  say "  mem: ${free_mb} MB available (need ${need})"
  wait_cool
  warm_board
  local r0; r0=$(resets)
  drop_caches
  say "=== $name $(date -u +%H:%M:%S) temp=$(awk '{printf "%.1f", $1/1000}' /sys/class/thermal/thermal_zone0/temp)C"
  # Full per-row log, not a grep in the pipe. The 4B row rebooted the board once and left no trace of
  # how far it got, because a buffering grep kept every line in memory until the process exited.
  DEV=CPU timeout 1800 .venv/bin/python -u extra/rockchip/bench_replay_c.py \
    --ckpt "$ck" --name "$PREFIX-$name" --out "$dir" --npu \
    --prompt 128 --gen 63 --context 512 --warmups 3 --runs 3 --cool-to "$COOL_TO" "$@" \
    > "$OUT/$PREFIX-$name.log" 2>&1
  grep -E "median ttft|Bad address|Error|TypeError|UnboundLocal" "$OUT/$PREFIX-$name.log" | tail -2 | tee -a "$LOG"
  local r1; r1=$(resets)
  if [ "$r1" -gt "$r0" ]; then
    # A reset that still finishes three trials is a recovered device, not a wedged row: measured
    # qwen3-06b at 159 ms with one reset (55 -> 56). Only a row that produced no report stops the
    # sweep, which is the case that used to burn 25 minutes.
    trials=$(.venv/bin/python -c "import json,sys;print(len(json.load(open('$dir/report.json'))['ttft_ms']))" 2>/dev/null || echo 0)
    if [ "${trials:-0}" -ge 3 ]; then
      say "WARN $name: $((r1 - r0)) NPU soft reset(s) during the row; it completed $trials trials and is flagged"
    else
      say "RESET during $name: NPU soft resets $r0 -> $r1 and only ${trials:-0} trials; stopping the sweep"
      exit 3
    fi
  fi
  say "DONE $name $(date -u +%H:%M:%S)"
}

# A normal row, and first because it is the largest. It was opt-in while its staging cost 9.76 GiB
# and the row died with exit 137 behind a full page cache. `prepare_linears` now releases the 4249 MiB
# of dead staging buffers, so it stages at 5508 MiB and completes: 1200.32 ms / 6.749 tok/s in three
# trials with one flagged reset (M621, M624). The 54.6 s "prefill" the old comment quoted is warmup 2,
# the capture trial, not steady state.
MIN_FREE_MB=9216 run qwen35-4b $CK/Qwen3.5-4B/Qwen3.5-4B-Q8_0.gguf
run qwen35-08b  $CK/Qwen3.5-0.8B/Qwen3.5-0.8B-Q8_0.gguf
run qwen35-2b   $CK/Qwen3.5-2B/Qwen3.5-2B-Q8_0.gguf
run qwen25-15b  $CK/Qwen2.5-1.5B/qwen2.5-1.5b-instruct-q8_0.gguf
run gemma2-2b   $CK/Gemma2-2B/gemma-2-2b-it-Q8_0.gguf
run phi3-38b    $CK/Phi3-3.8B/Phi-3-mini-4k-instruct-Q8_0.gguf
run qwen3-vl-2b $CK/Qwen3-VL-2B/Qwen3VL-2B-Instruct-Q8_0.gguf
run qwen3-06b   $CK/Qwen3-0.6B/Qwen3-0.6B-Q8_0.gguf
# The sweep asked for qwen2_0_5b-... (underscore) and the file on disk is qwen2-0_5b-... (hyphen); the
# sha256 of this file matches the ledger row's recorded hash, so this is the right checkpoint.
run qwen2-05b   $CK/Qwen2-0.5B/qwen2-0_5b-instruct-q8_0.gguf
run tinyllama   $CK/TinyLlama-1.1B/tinyllama-1.1b-chat-v1.0.Q8_0.gguf
run gemma4-e2b  $CK/Gemma4-E2B/google_gemma-4-E2B-it-Q8_0.gguf

say "=== deepseekocr-3b $(date -u +%H:%M:%S)"
wait_cool
drop_caches
DEV=CPU timeout 1800 .venv/bin/python -u docs/rknpu/results/dsocr-npu/bench_dsocr_npu.py \
  --q8-experts --ckpt "$CK/DeepSeekOCR-3B(A570M)/DeepSeek-OCR-Q8_0.gguf" \
  --name "$PREFIX-deepseekocr-3b" --out "$OUT/$PREFIX-deepseekocr-3b" --npu \
  --prompt 128 --gen 64 --context 512 --warmups 3 --runs 3 --cool-to "$COOL_TO" \
  > "$OUT/$PREFIX-deepseekocr-3b.log" 2>&1
# The row failed once with its error swallowed by a `grep` in the pipe, leaving no report and no reason.
tail -3 "$OUT/$PREFIX-deepseekocr-3b.log" | tee -a "$LOG"

say "done $(date -u +%H:%M:%S)"
