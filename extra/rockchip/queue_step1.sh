#!/bin/bash
# Step 1 of plan.md: correctness, then the first honest timing numbers.
#
# Runs, in order:
#   1. prefill logits, STOCK Linears (the numeric reference, plain executor)
#   2. prefill logits, FUSED path (ships with replay_c, as the benchmark runs it) -> compares to 1
#   3. decode wall reconciliation on the corrected fused path
#   4. per-kernel itemiser (submit counts + the class table) on the same path
#
# Every arm appends to docs/rknpu/results/step1/, so a reboot costs one arm, not the queue.
# Clocks are NOT pinned here: `sudo -n` needs a password on this host. The clock state is recorded
# before and after each arm so the numbers can be bucketed rather than silently mixed.
set -u
cd "$(dirname "$0")/../.." || exit 1
OUT=docs/rknpu/results/step1
mkdir -p "$OUT"
PY=.venv/bin/python
clocks() {
  printf 'npu=%s ddr=%s cpu6=%s gov6=%s temp=%s\n' \
    "$(cat /sys/class/devfreq/fdab0000.npu/cur_freq 2>/dev/null)" \
    "$(cat /sys/class/devfreq/dmc/cur_freq 2>/dev/null)" \
    "$(cat /sys/devices/system/cpu/cpufreq/policy6/scaling_cur_freq 2>/dev/null)" \
    "$(cat /sys/devices/system/cpu/cpufreq/policy6/scaling_governor 2>/dev/null)" \
    "$(cat /sys/class/thermal/thermal_zone0/temp 2>/dev/null)"
}

arm() {  # name, then the command
  local name=$1; shift
  [ -s "$OUT/$name.log" ] && { echo "skip $name (already ran)"; return; }
  echo "== $name =="
  clocks > "$OUT/$name.clocks"
  PARALLEL=0 DEV=CPU:CLANG timeout 2400 "$@" > "$OUT/$name.log" 2>&1
  echo "   exit=$? $(clocks)" | tee -a "$OUT/$name.log" | tail -1
}

arm gate-stock "$PY" extra/rockchip/logits_gate.py --stock --no-replay --tokens 32 --dir "$OUT/gate"
arm gate-fused "$PY" extra/rockchip/logits_gate.py --tokens 32 --dir "$OUT/gate"
arm wall-fused "$PY" extra/rockchip/reconcile_wall.py 8
arm kernels-fused "$PY" extra/rockchip/decode_kernels_by_name.py 5
echo "queue done"
