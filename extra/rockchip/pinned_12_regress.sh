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
set -o pipefail
cd "$(dirname "$0")/../.." || exit 1
PY=${PY:-.venv/bin/python}
CK=${CK:?set CK to the tinygrad downloads directory (contains qwen35-4b/, gemma2-2b/, ...)}
OUT=${OUT:-docs/rknpu/results}
mkdir -p "$OUT"
PREFIX=${PREFIX:-regress}
LOG=${LOG:-$OUT/pinned12-regress.log}
: > "$LOG"

say() { echo "$*" | tee -a "$LOG"; }

gov6=$(cat /sys/devices/system/cpu/cpufreq/policy6/scaling_governor 2>/dev/null)
ddr=$(cat /sys/class/devfreq/dmc/cur_freq 2>/dev/null)
npu_min=$(cat /sys/class/devfreq/fdab0000.npu/min_freq 2>/dev/null)
say "clocks: cpu6=${gov6:-?} ddr=${ddr:-N/A} npu_min=${npu_min:-N/A}"
if [ -e /dev/accel/accel0 ]; then
  say "rocket host: no npu/dmc devfreq; timing rows are not clock-pinned"
elif [ "$gov6" = performance ] && [ "$ddr" = 2112000000 ] && [ "$npu_min" = 1000000000 ]; then
  say "clocks pinned"
else
  say "REFUSING: clocks are not pinned"; exit 2
fi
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

# Vendor resets are counted from RKNPU log lines; rocket reports a scheduler timeout instead.
resets() {
  if [ -e /dev/accel/accel0 ]; then
    dmesg 2>/dev/null | awk '/NPU job timed out/{n++} END{print n+0}'
  else
    dmesg 2>/dev/null | awk '/RKNPU: soft reset/{n++} END{print n+0}'
  fi
}

# The gate used to be one-sided: a 45 C cold start passed it and produced a 45% spread. Warm the
# board with the smoke matmul rather than waiting, since idle does not warm it at all.
warm_board() {
  local t cap=$((SECONDS + 900))
  t=$(awk '{printf "%.0f", $1/1000}' /sys/class/thermal/thermal_zone0/temp)
  while [ "$t" -lt "$T_MIN" ] && [ "$SECONDS" -lt "$cap" ]; do
    timeout 120 "$PY" extra/rockchip/smoke_matmul.py >> "$LOG" 2>&1 || {
      say "ABORT: warm-up smoke failed"; exit 3; }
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

complete_report() {
  [ -f "$1/report.json" ] && "$PY" -c '
import json, sys
d = json.load(open(sys.argv[1]))
sys.exit(0 if d["complete"] is True and d["trials_completed"] == len(d["ttft_ms"]) == 3 else 1)
' "$1/report.json" 2>/dev/null
}

run() { # name ckpt [extra args...]
  local name=$1 ck=$2; shift 2
  local dir="$OUT/$PREFIX-$name"
  if complete_report "$dir"; then
    say "=== $name SKIP (3 trials)"; return
  fi
  [ -f "$ck" ] || { say "=== $name MISSING CHECKPOINT $ck"; exit 3; }
  local need=${MIN_FREE_MB:-4096}
  local free_mb; free_mb=$(awk '/^MemAvailable:/{print int($2/1024)}' /proc/meminfo)
  if [ "$free_mb" -lt "$need" ]; then
    say "=== $name ABORT: MemAvailable ${free_mb} MB < ${need} MB (page cache is not droppable here)"
    exit 4
  fi
  say "  mem: ${free_mb} MB available (need ${need})"
  wait_cool
  warm_board
  local r0; r0=$(resets) || r0=
  drop_caches
  say "=== $name $(date -u +%H:%M:%S) temp=$(awk '{printf "%.1f", $1/1000}' /sys/class/thermal/thermal_zone0/temp)C"
  # Full per-row log, not a grep in the pipe. The 4B row rebooted the board once and left no trace of
  # how far it got, because a buffering grep kept every line in memory until the process exited.
  DEV=CPU timeout 1800 "$PY" -u extra/rockchip/bench_replay_c.py \
    --ckpt "$ck" --name "$PREFIX-$name" --out "$dir" --npu \
    --prompt 128 --gen 63 --context 512 --warmups 3 --runs 3 --cool-to "$COOL_TO" "$@" \
    > "$OUT/$PREFIX-$name.log" 2>&1 || {
      say "ABORT $name: benchmark exited $?; see $OUT/$PREFIX-$name.log"; exit 3; }
  complete_report "$dir" || { say "ABORT $name: missing or incomplete $dir/report.json"; exit 3; }
  grep -E "median ttft|Bad address|Error|TypeError|UnboundLocal" "$OUT/$PREFIX-$name.log" | tail -2 | tee -a "$LOG"
  local r1; r1=$(resets) || r1=
  if [[ -n "$r0" && -n "$r1" ]] && (( r1 - r0 > 1 )); then
    say "WARN $name: $((r1 - r0)) NPU soft resets (one expected at benchmark startup)"
  fi
  say "DONE $name $(date -u +%H:%M:%S)"
}

# A normal row, and first because it is the largest. It was opt-in while its staging cost 9.76 GiB
# and the row died with exit 137 behind a full page cache. `prepare_linears` releases cached CPU
# staging buffers between linears. RSS after packing is not the peak during the load.
MIN_FREE_MB=9216 run qwen35-4b $CK/qwen35-4b/Qwen3.5-4B-Q8_0.gguf
run qwen35-08b  $CK/qwen35-08b/Qwen3.5-0.8B-Q8_0.gguf
run qwen35-2b   $CK/qwen35-2b/Qwen3.5-2B-Q8_0.gguf
run qwen25-15b  $CK/qwen25-15b/qwen2.5-1.5b-instruct-q8_0.gguf
run gemma2-2b   $CK/gemma2-2b/gemma-2-2b-it-Q8_0.gguf
run phi3-38b    $CK/phi3-38b/Phi-3-mini-4k-instruct-Q8_0.gguf
run qwen3-vl-2b $CK/qwen3-vl-2b/Qwen3VL-2B-Instruct-Q8_0.gguf
run qwen3-06b   $CK/qwen3-06b/Qwen3-0.6B-Q8_0.gguf
# The sweep asked for qwen2_0_5b-... (underscore) and the file on disk is qwen2-0_5b-... (hyphen); the
# sha256 of this file matches the ledger row's recorded hash, so this is the right checkpoint.
run qwen2-05b   $CK/qwen2-05b/qwen2-0_5b-instruct-q8_0.gguf
run tinyllama   $CK/tinyllama/tinyllama-1.1b-chat-v1.0.Q8_0.gguf
run gemma4-e2b  $CK/gemma4-e2b/google_gemma-4-E2B-it-Q8_0.gguf

say "=== deepseekocr-3b $(date -u +%H:%M:%S)"
if complete_report "$OUT/$PREFIX-deepseekocr-3b"; then
  say "=== deepseekocr-3b SKIP (3 trials)"
else
  wait_cool
  drop_caches
  DEV=CPU timeout 1800 "$PY" -u extra/rockchip/bench_dsocr.py \
    --q8-experts --ckpt "$CK/deepseekocr-3b/DeepSeek-OCR-Q8_0.gguf" \
    --name "$PREFIX-deepseekocr-3b" --out "$OUT/$PREFIX-deepseekocr-3b" --npu \
    --prompt 128 --gen 64 --context 512 --warmups 3 --runs 3 --cool-to "$COOL_TO" \
    > "$OUT/$PREFIX-deepseekocr-3b.log" 2>&1 || {
      say "ABORT deepseekocr-3b: benchmark exited $?; see $OUT/$PREFIX-deepseekocr-3b.log"; exit 3; }
  complete_report "$OUT/$PREFIX-deepseekocr-3b" || {
    say "ABORT deepseekocr-3b: missing or incomplete report"; exit 3; }
  tail -3 "$OUT/$PREFIX-deepseekocr-3b.log" | tee -a "$LOG"
fi

say "done $(date -u +%H:%M:%S)"
