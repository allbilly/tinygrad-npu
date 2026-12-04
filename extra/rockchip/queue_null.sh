#!/usr/bin/env bash
# A/A null at the oracle workload (140 tokens, context 512), five ABBA rounds of the SAME code.
# Establishes the measurement envelope before any A/B is read. Durable output under docs/.
set -uo pipefail
cd /home/orangepi/pr/tinygrad || exit 1

OUT=docs/rknpu/results/oracle-null-f
CKPT=/home/orangepi/vlm-bench/baseline-20261021/checkpoints/Qwen3.5-4B/Qwen3.5-4B-Q8_0.gguf
TEMP=/sys/class/thermal/thermal_zone0/temp
# trip_point_0 is 75 C and the cpufreq cooling devices engage there; measured 4x CPU slowdown
# across it. The band and the short null arms both exist to stay clear of it.
BAND_LO=58
BAND_HI=74
NULL_STEPS=16

mkdir -p "$OUT"
exec > >(tee -a "$OUT/run.log") 2>&1

echo "== start $(date -Is)"
if pgrep -af 'bench_replay_c|bench_llm|dump_decode_kernels' | grep -v -e pgrep -e queue_null; then
  echo "REFUSED: another benchmark is running"; exit 3
fi
if fuser /tmp/rk3588_npu_submit.lock >/dev/null 2>&1; then
  echo "REFUSED: NPU lock is held"; exit 3
fi

read_temp() { echo "$(( $(cat "$TEMP") / 1000 ))"; }

# The harness requires a declared cold start; idle is ~52 C, so wait for the dump's heat to clear.
# The pre-run checkpoint hash takes ~10 s and warms the board, so aim at the LOWER half of the band.
# The start window is a sanity check; the timed band (60-72) and the 74 C ceiling are the gates.
for attempt in $(seq 1 60); do
  t=$(read_temp)
  echo "  pre-start temp ${t} C (attempt ${attempt})"
  if [ "$t" -ge 50 ] && [ "$t" -le 61 ]; then break; fi
  sleep 20
done
t=$(read_temp)
if [ "$t" -lt 50 ] || [ "$t" -gt 61 ]; then
  echo "REFUSED: could not enter 50-61 C, at ${t} C"; exit 3
fi

echo "== launching null at ${t} C, band ${BAND_LO}-${BAND_HI} C, ${NULL_STEPS} outputs/arm"
PARALLEL=0 DEV=CPU:CLANG .venv/bin/python extra/rockchip/bench_replay_c.py \
  --npu --ckpt "$CKPT" \
  --oracle-prompt extra/rockchip/oracle-prompt.json \
  --name oracle-null --out "$OUT" --null-rounds 5 --null-steps "$NULL_STEPS" \
  --thermal-band "$BAND_LO" "$BAND_HI"
rc=$?
echo "== exit=$rc $(date -Is)"
exit "$rc"
