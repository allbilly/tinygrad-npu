#!/bin/bash
# Paired ABBA across the two trees for Qwen3.5-2B decode.
#
# A single-tree median cannot resolve 0.6 ms against a 1.4 ms trial spread. Each round runs
# ref, ours, ours, ref as separate processes; the two cross pairs (first ref vs first ours,
# second ours vs second ref) share a thermal window, so their ratios cancel drift.
#
# Both arms: 128-token prompt, 63 decode intervals, context 512, 2 warm-ups + 3 measured trials.
# The reference arm uses run63.sh (--tokens 63 instead of 8) so both arms measure ~62-63 intervals;
#   ours: bench_replay_c --gen 63        (63 intervals)
# Both use 2 warm-ups + 3 measured trials: the reference harness asserts runs>0 in its profile
# and refuses --runs 1 (observed: AssertionError, prefill runs 0).
#   ref : benchmark_inference --tokens 64 (63 intervals)
# Output: docs/rknpu/results/abba-2b/round-<r>-<order>-<arm>.json plus a one-line summary per arm.
set -u
ROOT=/home/orangepi/pr/tinygrad
OUT=$ROOT/docs/rknpu/results/abba-2b63
CKPT=/home/orangepi/vlm-bench/baseline-20261021/checkpoints/Qwen3.5-2B/Qwen3.5-2B-Q8_0.gguf
mkdir -p "$OUT"

run_ours() {  # $1 = label
  local d="$OUT/$1"
  rm -rf "$d"
  ( cd "$ROOT" && PARALLEL=0 DEV=CPU:CLANG timeout 1800 .venv/bin/python -u extra/rockchip/bench_replay_c.py \
      --ckpt "$CKPT" --name "$1" --out "$d" --npu --prompt 128 --gen 63 --context 512 \
      --warmups 2 --runs 3 --expect-submits 131 > "$d.log" 2>&1 )
  [ -f "$d/report.json" ] && cp "$d/report.json" "$OUT/$1.json"
}

run_ref() {  # $1 = label
  ( cd "$ROOT" && timeout 1800 bash docs/rknpu/results/qwen35-2b-ref/run63.sh 3 > "$OUT/$1.log" 2>&1 )
  cp "$ROOT/docs/rknpu/results/qwen35-2b-ref63/report.json" "$OUT/$1.json" 2>/dev/null
}

for r in 1 2 3; do
  for arm in ref ours ours ref; do
    n=$(( $(ls "$OUT"/round-$r-*.json 2>/dev/null | wc -l) + 1 ))
    label="round-$r-$n-$arm"
    echo "== $label $(date -Is)"
    if [ "$arm" = ref ]; then run_ref "$label"; else run_ours "$label"; fi
    python3 - "$OUT/$label.json" "$label" <<'PY'
import json, sys, pathlib
p, label = pathlib.Path(sys.argv[1]), sys.argv[2]
try:
    j = json.loads(p.read_text())
except Exception:
    print(f"{label}: MISSING"); raise SystemExit
if "median_decode_tps" in j:
    tps = j["median_decode_tps"]          # reference: its median over the 3 trials
else:
    # Ours: the same quantity. `decode_tokens_per_second[0]` is the FIRST trial only, which is a
    # different statistic from the reference's median and was used in the first ABBA by mistake.
    tps = j["median_decode_tokens_per_second"]
print(f"{label}: {tps:.4f} tok/s  {1000/tps:.3f} ms/token")
PY
  done
done
