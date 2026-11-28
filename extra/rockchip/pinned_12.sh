#!/usr/bin/env bash
# Re-measure the 12 model rows under one pinned-clock session, 3+3, and write one report per model.
#
# Clocks must already be pinned (`prepare_clocks_rk3588.sh`); this script only checks, it cannot pin.
# Protocol is the ledger's: 128 prompt, 64 generated (--gen 63), context 512, 3 warm-ups + 3 measured,
# affinity pinned by the harness. DSOCR uses its own bench because it needs --q8-experts.
set -u
cd /home/orangepi/pr/tinygrad || exit 1
CK=/home/orangepi/vlm-bench/baseline-20261021/checkpoints
OUT=docs/rknpu/results
LOG=$OUT/pinned12.log
: > "$LOG"

say() { echo "$*" | tee -a "$LOG"; }

# Refuse to run unpinned: a row measured here is only comparable at max clocks.
gov6=$(cat /sys/devices/system/cpu/cpufreq/policy6/scaling_governor)
ddr=$(cat /sys/class/devfreq/dmc/cur_freq)
npu_min=$(cat /sys/class/devfreq/fdab0000.npu/min_freq)
say "clocks: cpu6=$gov6 ddr=$ddr npu_min=$npu_min"
[ "$gov6" = performance ] && [ "$ddr" = 2112000000 ] && [ "$npu_min" = 1000000000 ] || {
  say "REFUSING: clocks are not pinned"; exit 2; }

run() { # name ckpt [extra args...]
  local name=$1 ck=$2; shift 2
  # Resumable: a model with a finished 3-trial report is skipped, so a killed run costs one model.
  if [ -f "$OUT/pinned-$name/report.json" ] && \
     [ "$(.venv/bin/python -c "import json;print(len(json.load(open('$OUT/pinned-$name/report.json'))['ttft_ms']))" 2>/dev/null)" = 3 ]; then
    say "=== $name SKIP (already 3 trials)"; return
  fi
  say "=== $name $(date -u +%H:%M:%S)"
  DEV=CPU timeout 1800 .venv/bin/python -u extra/rockchip/bench_replay_c.py \
    --ckpt "$ck" --name "pinned-$name" --out "$OUT/pinned-$name" --npu \
    --prompt 128 --gen 63 --context 512 --warmups 3 --runs 3 "$@" 2>&1 \
    | grep -E "median ttft|Bad address|Error|TypeError" | tail -2 | tee -a "$LOG"
  say "DONE $name $(date -u +%H:%M:%S)"
}

run qwen35-4b   $CK/Qwen3.5-4B/Qwen3.5-4B-Q8_0.gguf
run qwen35-08b  $CK/Qwen3.5-0.8B/Qwen3.5-0.8B-Q8_0.gguf
run qwen35-2b   $CK/Qwen3.5-2B/Qwen3.5-2B-Q8_0.gguf
run qwen25-15b  $CK/Qwen2.5-1.5B/qwen2.5-1.5b-instruct-q8_0.gguf
run gemma2-2b   $CK/Gemma2-2B/gemma-2-2b-it-Q8_0.gguf
run phi3-38b    $CK/Phi3-3.8B/Phi-3-mini-4k-instruct-Q8_0.gguf
run qwen3-vl-2b $CK/Qwen3-VL-2B/Qwen3VL-2B-Instruct-Q8_0.gguf
run qwen3-06b   $CK/Qwen3-0.6B/Qwen3-0.6B-Q8_0.gguf
# The file on disk is qwen2-0_5b (hyphen); the underscore spelling failed with FileNotFoundError and
# silently skipped the row. Its sha256 834f4115 matches the ledger row's recorded hash.
run qwen2-05b   $CK/Qwen2-0.5B/qwen2-0_5b-instruct-q8_0.gguf
run tinyllama   $CK/TinyLlama-1.1B/tinyllama-1.1b-chat-v1.0.Q8_0.gguf
run gemma4-e2b  $CK/Gemma4-E2B/google_gemma-4-E2B-it-Q8_0.gguf

say "=== deepseekocr-3b $(date -u +%H:%M:%S)"
DEV=CPU timeout 1800 .venv/bin/python -u docs/rknpu/results/dsocr-npu/bench_dsocr_npu.py \
  --q8-experts --ckpt "$CK/DeepSeekOCR-3B(A570M)/DeepSeek-OCR-Q8_0.gguf" \
  --name pinned-deepseekocr-3b --out "$OUT/pinned-deepseekocr-3b" --npu \
  --prompt 128 --gen 64 --context 512 --warmups 3 --runs 3 2>&1 \
  | grep -E "median ttft|Bad address|Error" | tail -2 | tee -a "$LOG"

say "done $(date -u +%H:%M:%S)"
