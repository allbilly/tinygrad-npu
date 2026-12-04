#!/usr/bin/env bash
# Warm into the 52-55 C cold-start band, verify the board is idle, then run one oracle-shaped
# pilot. Durable: logs and the report stay under docs/rknpu/results/, never /tmp.
set -uo pipefail
cd /home/orangepi/pr/tinygrad || exit 1

OUT=docs/rknpu/results/oracle-pilot
CKPT=/home/orangepi/vlm-bench/baseline-20261021/checkpoints/Qwen3.5-4B/Qwen3.5-4B-Q8_0.gguf
TEMP=/sys/class/thermal/thermal_zone0/temp

mkdir -p "$OUT"
exec > >(tee -a "$OUT/run.log") 2>&1

echo "== start $(date -Is)"
if pgrep -af 'bench_replay_c|bench_llm|dump_decode_kernels' | grep -v -e pgrep -e queue_pilot; then
  echo "REFUSED: another benchmark is running"; exit 3
fi
if fuser /tmp/rk3588_npu_submit.lock >/dev/null 2>&1; then
  echo "REFUSED: NPU lock is held"; exit 3
fi

# Idle sits near 51.8 C, just under the declared 52-55 C start band. Warm with bounded CPU work
# instead of lowering the gate.
read_temp() { echo "$(( $(cat "$TEMP") / 1000 ))"; }

warm() {
  .venv/bin/python - "$1" <<'PY'
import multiprocessing as mp, sys, time
seconds = float(sys.argv[1])
def burn(stop):
    x = 0.0
    while time.time() < stop:
        x += 1.0
    return x
procs = [mp.Process(target=burn, args=(time.time() + seconds,)) for _ in range(6)]
[p.start() for p in procs]
[p.join() for p in procs]
PY
}

for attempt in $(seq 1 24); do
  t=$(read_temp)
  echo "  pre-start temp ${t} C (attempt ${attempt})"
  if [ "$t" -ge 52 ] && [ "$t" -le 55 ]; then break; fi
  if [ "$t" -lt 52 ]; then warm 6; else sleep 20; fi
done
t=$(read_temp)
if [ "$t" -lt 52 ] || [ "$t" -gt 55 ]; then
  echo "REFUSED: could not enter 52-55 C, at ${t} C"; exit 3
fi

echo "== launching pilot at ${t} C"
PARALLEL=0 DEV=CPU:CLANG .venv/bin/python extra/rockchip/bench_replay_c.py \
  --npu --ckpt "$CKPT" \
  --oracle-prompt extra/rockchip/oracle-prompt.json \
  --name oracle-pilot --out "$OUT" --pilot --warmups 1 --runs 1
rc=$?
echo "== exit=$rc $(date -Is)"
exit "$rc"
