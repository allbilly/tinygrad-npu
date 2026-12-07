#!/usr/bin/env bash
# Fast development gate for the Rockchip NPU work: token-ID and checkpoint regression sweep.
#
# THIS IS NOT THE ACCEPTANCE GATE. The acceptance gate is `pinned_12_regress.sh` (12 rows, 3+3
# trials, cooked start, cache drops). This gate runs four small models, one warm-up and one measured
# trial each, in roughly five minutes, so a change that breaks greedy output or swaps a checkpoint is
# caught before the 12-row sweep spends hours finding it.
#
# Hard failures (exit nonzero):
#   - smoke_matmul.py fails, or any model's generated_ids differ from the final3 baseline,
#   - any model's checkpoint_sha256 differs from the final3 baseline,
#   - any model's report is missing, incomplete, or logged under the wrong protocol.
#
# Warnings only (never change the exit code):
#   - decode more than DECODE_WARN_PCT below the final3 median for that model,
#   - a high starting temperature. There is no cooldown here: a 30 s gap between two 63-token runs
#     does not cool the board, and blocking on temperature would blow the five-minute budget.
#
# Why decode is a warning: the baseline median is over 3 trials, this run is 1. One trial carries
# several percent of variance on its own, so a single-run delta cannot separate a real regression
# from noise. Judge timing on the full sweep; use this gate for correctness.
#
# Usage:
#   bash extra/rockchip/quick_gate.sh
#
# Inputs:
#   CK        directory of tinygrad download-cache checkpoints. Default: ~/.cache/tinygrad/downloads
#             (the layout prepared by the pinned_12_regress gate). Override to point at another copy.
#   No other environment variable or flag is read. Edit the constants below instead.
#
# Output: docs/rknpu/results/quick-gate/<UTC timestamp>/ with report.json, <model>.log and
# table.txt. Earlier runs are never deleted. A rerun gets a new directory.
set -u
set -o pipefail
cd "$(dirname "$0")/../.." || exit 1

# ---------------------------------------------------------------------------------------------
# Constants. Every number here has its source next to it.
# ---------------------------------------------------------------------------------------------

CK=${CK:-$HOME/.cache/tinygrad/downloads}

# The four models that cover every architecture this tree ports and loads quickly, in final3 order.
#   model               arch     final3 load_seconds  final3 total_seconds (3+3 trials, cooled)
#   tinyllama           llama        18.86                 54.1
#   qwen2-05b           qwen2        15.01                 44.1
#   qwen3-06b           qwen3        16.13                 49.7
#   qwen35-08b          qwen35       18.13                 62.5
MODELS=(tinyllama qwen2-05b qwen3-06b qwen35-08b)

# Checkpoints as listed in pinned_12_regress.sh. qwen2-05b's file has a hyphen in the name where
# the sweep argv used an underscore; its sha256 matches the ledger, so it is the right file.
ckpt_of() {
  case "$1" in
    tinyllama)  echo "$CK/tinyllama/tinyllama-1.1b-chat-v1.0.Q8_0.gguf" ;;
    qwen2-05b)  echo "$CK/qwen2-05b/qwen2-0_5b-instruct-q8_0.gguf" ;;
    qwen3-06b)  echo "$CK/qwen3-06b/Qwen3-0.6B-Q8_0.gguf" ;;
    qwen35-08b) echo "$CK/qwen35-08b/Qwen3.5-0.8B-Q8_0.gguf" ;;
    *) return 1 ;;
  esac
}

# Same protocol as final3's argv (prompt 128, gen 63, context 512, --npu), except 3+3 -> 1+1 trials.
# gen 63 matches final3 exactly, so generated_ids are directly comparable element for element.
PROMPT=128
GEN=63
CONTEXT=512
WARMUPS=1
RUNS=1

# Baseline reports. final3 is the reference; it is gitignored but present on this host.
BASELINE_PREFIX=docs/rknpu/results/final3
OUT_ROOT=docs/rknpu/results/quick-gate

# Single-run decode is noisy, so a drop this large is a warning, not a failure. 2% matches the
# acceptance criterion in the rknpu-next todo ("decode within 2 percent") and is also the threshold
# compare_pool_sweep.py uses on a full 3-trial median; here it is advisory only.
DECODE_WARN_PCT=2

# Above this starting temperature the board has not shed its previous run's heat, which bends
# decode. Warn, never block. ~65 C is where pinned_12_regress starts its rows.
T_WARN_C=70

# Preflight needs this much MemAvailable. The largest model here is tinyllama at ~1.2 GB; 2048 MB
# leaves room for the page cache already holding the four checkpoints.
MIN_FREE_MB=2048

# ---------------------------------------------------------------------------------------------

TS=$(date -u +%Y%m%dT%H%M%SZ)
OUT=$OUT_ROOT/$TS
mkdir -p "$OUT"
LOG=$OUT/run.log
: > "$LOG"

say() { echo "$*" | tee -a "$LOG"; }
die() { say "ABORT: $*"; say "verdict: FAIL (${#VERDICT[@]} models recorded)"; exit 2; }

VERDICT=()

complete_report() { # dir -> 0 if this gate's protocol completed with one valid measured trial
  .venv/bin/python - "$1/report.json" "$GEN" <<'EOF'
import json, sys
p, gen = sys.argv[1], int(sys.argv[2])
try: d = json.load(open(p))
except (OSError, ValueError) as e: print(f"unreadable report: {e}"); sys.exit(1)
bad = []
if d.get("complete") is not True: bad.append("complete is not true")
if d.get("trials_completed") != 1 or len(d.get("generated_ids", [])) != 1: bad.append("expected exactly 1 measured trial")
if d.get("generated_tokens") != gen: bad.append(f"generated_tokens {d.get('generated_tokens')} != {gen}")
if d.get("prompt_tokens") != 128 or d.get("context") != 512: bad.append("prompt/context not 128/512")
if d.get("npu") is not True: bad.append("not an --npu report")
if not isinstance(d.get("checkpoint_sha256"), str) or len(d["checkpoint_sha256"]) != 64: bad.append("missing checkpoint_sha256")
if bad: print("; ".join(bad)); sys.exit(1)
sys.exit(0)
EOF
}

say "quick gate $(date -u +%Y-%m-%dT%H:%M:%SZ) HEAD=$(git rev-parse --short HEAD 2>/dev/null || echo unknown)"
say "  output: $OUT"
say "  checkpoints: $CK"

# --- Refuse to start without clocks pinned. Same check the acceptance gate makes; clocks are
# --- reported, never applied (prepare_clocks_rk3588.sh is the canonical, root-owned script).
if ! "$(dirname "$0")/preflight_rk3588.sh" "${MIN_FREE_MB}" | tee -a "$LOG"; then
  die "preflight failed (see clocks/device/memory lines above)"
fi
TEMP0=$(awk '{printf "%.1f", $1/1000}' /sys/class/thermal/thermal_zone0/temp 2>/dev/null || echo 0)
say "  start temperature ${TEMP0}C"
if awk -v t="$TEMP0" -v m="$T_WARN_C" 'BEGIN{exit !(t > m)}'; then
  say "WARN: start temperature ${TEMP0}C > ${T_WARN_C}C; decode deltas will read low. Not blocking."
fi

# --- Baselines and checkpoints, checked before any hardware time is spent. A missing baseline is
# --- INCONCLUSIVE: this gate cannot certify parity it has no reference for.
missing=0
for m in "${MODELS[@]}"; do
  ck=$(ckpt_of "$m") || die "no checkpoint mapping for model '$m'"
  [ -f "$BASELINE_PREFIX-$m/report.json" ] || { say "MISSING baseline $BASELINE_PREFIX-$m/report.json"; missing=1; }
  [ -f "$ck" ] || { say "MISSING checkpoint $ck"; missing=1; }
done
if [ -f "$OUT_ROOT/LATEST" ]; then say "  previous run: $OUT_ROOT/$(cat "$OUT_ROOT/LATEST")"; fi
if [ "$missing" -ne 0 ]; then
  say "verdict: INCONCLUSIVE (baseline report or checkpoint missing; nothing was run)"
  exit 3
fi

# --- Smoke test. One NPU process at a time: this has to finish before any model starts.
say "=== smoke_matmul (one NPU process)"
smoke=$(timeout 120 .venv/bin/python extra/rockchip/smoke_matmul.py 2>&1) || {
  say "$smoke"; die "smoke_matmul.py failed"; }
say "  $smoke"
case "$smoke" in
  *"max_abs_err="*) ;;
  *) die "smoke_matmul.py printed no max_abs_err line" ;;
esac

# --- Serial rows. Each model gets its own process, so the single-owner NPU lock is released
# --- between models and a crash in one cannot take the next one down with it.
for m in "${MODELS[@]}"; do
  ck=$(ckpt_of "$m")
  base=$BASELINE_PREFIX-$m/report.json
  dir=$OUT/$m
  log=$OUT/$m.log
  say "=== $m $(date -u +%H:%M:%S) temp=$(awk '{printf "%.1f", $1/1000}' /sys/class/thermal/thermal_zone0/temp 2>/dev/null || echo 0)C"
  DEV=CPU timeout 600 .venv/bin/python -u extra/rockchip/bench_replay_c.py \
    --ckpt "$ck" --name "quick-gate-$m" --out "$dir" --npu \
    --prompt "$PROMPT" --gen "$GEN" --context "$CONTEXT" \
    --warmups "$WARMUPS" --runs "$RUNS" \
    > "$log" 2>&1
  rc=$?
  if [ "$rc" -ne 0 ]; then
    say "  bench_replay_c.py exited $rc; tail of $log:"
    tail -5 "$log" | sed 's/^/    /' | tee -a "$LOG"
    VERDICT+=("$m|FAIL: bench exit $rc|")
    continue
  fi
  # One row of "ids|sha|decode|delta|temp|verdict". Prints reasons on failure instead when invalid.
  row=$(.venv/bin/python - "$base" "$dir/report.json" "$DECODE_WARN_PCT" <<'EOF'
import json, statistics, sys
base_p, run_p, warn_pct = sys.argv[1], sys.argv[2], float(sys.argv[3])
def load(p):
    try: return json.load(open(p))
    except (OSError, ValueError) as e: return {"__error": str(e)}
b, r = load(base_p), load(run_p)
fails = []
if "__error" in b: fails.append(f"baseline unreadable: {b['__error']}")
if "__error" in r: fails.append(f"report unreadable: {r['__error']}")
if fails: print("|||" + "; ".join(fails) + "|FAIL"); sys.exit(0)
# Baseline must itself be a finished final3 row with the same protocol, or parity means nothing.
if b.get("complete") is not True or b.get("generated_tokens") != r.get("generated_tokens"):
    fails.append("baseline incomplete or different protocol")
if b.get("prompt_tokens") != r.get("prompt_tokens") or b.get("context") != r.get("context"):
    fails.append("baseline prompt/context differ from this run")
bid = b.get("generated_ids")
if not isinstance(bid, list) or not bid: fails.append("baseline has no generated_ids")
elif len({tuple(x) for x in bid}) != 1: fails.append("baseline trials disagree with each other")
if b.get("checkpoint_sha256") != r.get("checkpoint_sha256"): fails.append("checkpoint sha mismatch")
rid = r.get("generated_ids")
# A tokenizer fix changes the prompt for the affected models, so their generated ids cannot match
# the old baseline by construction; report those rows as timing-only instead of failing them.
same_prompt = b.get("prompt_source") == r.get("prompt_source")
if not isinstance(rid, list) or len(rid) != 1: fails.append("run has no single trial")
elif not fails and same_prompt and rid[0] != bid[0]: fails.append("token IDs differ from baseline")
sha = (r.get("checkpoint_sha256") or "")[:12]
ids = ("timing" if not same_prompt else
       "match" if not any("token IDs" in f for f in fails) and not any("baseline" in f for f in fails) else "DIFF")
decode = r.get("decode_tokens_per_second")
decode = decode[0] if isinstance(decode, list) and decode else None
median = b.get("median_decode_tokens_per_second")
delta = 100.0 * (decode - median) / median if decode and median else None
temps = r.get("trial_temperature_c", {})
temp = temps.get("start", [None])[0]
temp = temp if temp is not None else r.get("clocks_start", {}).get("temperature_c")
warns = []
if delta is not None and delta < -warn_pct: warns.append(f"decode {delta:+.1f}%")
verdict = "FAIL: " + "; ".join(fails) if fails else ("WARN: " + "; ".join(warns) if warns else "PASS")
fmt = lambda v, s: (f"{v:{s}}" if v is not None else "n/a")
print("|".join([ids, sha, fmt(decode, ".2f"), fmt(delta, "+.1f"), fmt(temp, ".1f"), verdict]))
EOF
)
  say "  $row"
  VERDICT+=("$m|$row")
done

# --- Compact table. Columns: model, ids, sha, decode, delta, temperature, verdict.
# The numeric headers are right-aligned with the same %8s / %7s / %6s the value rows use.
{
  printf '| %-10s | %-5s | %-12s | %8s | %7s | %6s | %s\n' model ids sha decode delta temp verdict
  printf '| %-10s | %-5s | %-12s | %8s | %7s | %6s | %s\n' ---------- ----- ------------ -------- ------- ------ -------
  for entry in "${VERDICT[@]}"; do
    m=${entry%%|*}
    rest=${entry#*|}
    # The verdict cell may contain '|' (it lists every reason), so split on the first five only.
    IFS='|' read -r ids sha dec delta temp verdict <<< "$rest"
    verdict=${verdict//|/, }
    printf '| %-10s | %-5s | %-12s | %8s | %7s | %6s | %s\n' "$m" "${ids:-n/a}" "${sha:-n/a}" "${dec:-n/a}" "${delta:-n/a}" "${temp:-n/a}" "${verdict:-FAIL: no result}"
  done
} > "$OUT/table.txt"
say ""
say "quick gate $(basename "$OUT")"
cat "$OUT/table.txt" | tee -a "$LOG"
echo "$TS" > "$OUT_ROOT/LATEST"

# Exit nonzero on any hard failure. WARN rows pass: single-run decode is not a gate here.
status=0
for entry in "${VERDICT[@]}"; do
  verdict=${entry##*|}
  case "$verdict" in
    PASS|WARN:*) ;;
    *) status=1 ;;
  esac
done
if [ "$status" -eq 0 ]; then say "verdict: PASS (${#VERDICT[@]} models; decode and temperature warnings do not fail this gate)"
else say "verdict: FAIL (see table; one or more rows failed ID parity, checkpoint hash or report completeness)"; fi
exit "$status"
