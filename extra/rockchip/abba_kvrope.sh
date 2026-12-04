#!/bin/bash
# Paired ABBA for the rope(k)+cache-store fusion (KV_ROPE_FUSED), one tree, one flag.
#
# The 3+3 arms are separate processes, so a cross-time comparison of two of them attributes a thermal
# or level shift to the change. Each round runs A,B,B,A; the two cross pairs share a thermal window and
# their ratios cancel the drift.
#
#   A = kvrope on  (the fused kernel)
#   B = kvrope off (apply_rope(k) + Tensor.stack + _update_cache)
#
# Both arms: 128-token prompt, 63 decode intervals, context 512, 3 warm-ups + 3 measured trials.
set -u
ROOT=/home/orangepi/pr/tinygrad
OUT=$ROOT/docs/rknpu/results/abba-kvrope
CKPT=/home/orangepi/vlm-bench/baseline-20261021/checkpoints/TinyLlama-1.1B/tinyllama-1.1b-chat-v1.0.Q8_0.gguf
mkdir -p "$OUT"

run_arm() {  # $1 = label, $2 = on|off
  local d="$OUT/$1"
  rm -rf "$d"
  local flag=""
  [ "$2" = off ] && flag="--nokvrope"
  ( cd "$ROOT" && PARALLEL=0 DEV=CPU timeout 1800 .venv/bin/python -u extra/rockchip/bench_replay_c.py \
      --ckpt "$CKPT" --name "$1" --out "$d" --npu --prompt 128 --gen 63 --context 512 \
      --warmups 3 --runs 3 $flag > "$d.log" 2>&1 )
  [ -f "$d/report.json" ] && cp "$d/report.json" "$OUT/$1.json"
}

for r in 1 2; do
  for arm in A B B A; do
    n=$(( $(ls "$OUT"/round-$r-*.json 2>/dev/null | wc -l) + 1 ))
    label="round-$r-$n-$arm"
    echo "== $label $(date -Is)"
    if [ "$arm" = A ]; then run_arm "$label" on; else run_arm "$label" off; fi
    python3 - "$OUT/$label.json" "$label" <<'PY'
import json, sys, pathlib
p, label = pathlib.Path(sys.argv[1]), sys.argv[2]
if not p.exists():
    print(f"{label}: MISSING"); raise SystemExit(0)
r = json.load(open(p))
print(f"{label}: {r['median_decode_tokens_per_second']:.4f} tok/s  {r['median_ttft_ms']:.2f} ms  "
      f"trials ttft {[round(x,2) for x in r['ttft_ms']]} dec {[round(x,4) for x in r['decode_tokens_per_second']]} "
      f"T {r['trial_temperature_c']['start']}")
PY
  done
done
echo "== summary"
python3 - "$OUT" <<'PY'
import json, pathlib, sys, statistics as st
out = pathlib.Path(sys.argv[1])
for r in (1, 2):
    arms = {}
    for n in (1, 2, 3, 4):
        arm = "A" if n in (1, 4) else "B"
        p = out / f"round-{r}-{n}-{arm}.json"
        if not p.exists(): print(f"round {r}: missing {p.name}"); arms = None; break
        d = json.load(open(p))
        arms.setdefault(arm, []).append((d["median_ttft_ms"], d["median_decode_tokens_per_second"]))
    if not arms: continue
    # cross pairs: A1 vs B1 and B2 vs A2 -- A/B ratio < 1 means A is faster (ttft) / slower (decode)
    pairs_ttft = [arms["A"][0][0] / arms["B"][0][0], arms["A"][1][0] / arms["B"][1][0]]
    pairs_dec = [arms["A"][0][1] / arms["B"][0][1], arms["A"][1][1] / arms["B"][1][1]]
    print(f"round {r}: ttft A/B {pairs_ttft[0]:.4f} {pairs_ttft[1]:.4f}  "
          f"decode A/B {pairs_dec[0]:.4f} {pairs_dec[1]:.4f}  "
          f"(decode>1 means the fused arm is faster)")
PY
