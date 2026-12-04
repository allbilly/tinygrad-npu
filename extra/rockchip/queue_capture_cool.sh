#!/usr/bin/env bash
# Cooled decode capture: the fused submit/quantise/sync/dequantise split and the per-kernel table
# measured in the fast CPU state (<66 C), not the 69 C slow state. Durable output under docs/.
set -uo pipefail
cd /home/orangepi/pr/tinygrad || exit 1

OUT=docs/rknpu/results/decode-kernels-fast3
LOG=docs/rknpu/results/decode-kernels-fast3.log
TEMP=/sys/class/thermal/thermal_zone0/temp
LIMIT=65

exec > >(tee -a "$LOG") 2>&1

echo "== start $(date -Is)"
if pgrep -af 'bench_replay_c|bench_llm|dump_decode_kernels|ab_attn|ab_thread' | grep -v -e pgrep -e queue_capture; then
  echo "REFUSED: another NPU job is running"; exit 3
fi
if fuser /tmp/rk3588_npu_submit.lock >/dev/null 2>&1; then
  echo "REFUSED: NPU lock is held"; exit 3
fi

read_temp() { echo "$(( $(cat "$TEMP") / 1000 ))"; }
for attempt in $(seq 1 90); do
  t=$(read_temp)
  echo "  waiting for <= ${LIMIT} C: now ${t} C (attempt ${attempt})"
  [ "$t" -le "$LIMIT" ] && break
  sleep 20
done
t=$(read_temp)
if [ "$t" -gt "$LIMIT" ]; then echo "REFUSED: still ${t} C"; exit 3; fi

echo "== capturing at ${t} C"
PARALLEL=0 DEV=CPU:CLANG .venv/bin/python extra/rockchip/dump_decode_kernels.py --out "$OUT"
rc=$?
echo "== exit=$rc $(date -Is)"
exit "$rc"
