#!/bin/bash
# Step 1c: measure the instrument, then measure the wall — at a known temperature.
#
# `ab_null.py` ran twelve IDENTICAL arms at 68-70 C and got min 174.66 / median 209.46 / max 244.56 ms:
# a 33% spread, pstdev 19.35 ms, worst consecutive ratio 1.40. So 175.45 vs 170.76 is not a measurable
# difference, and neither is any other few-ms claim taken at 65-70 C. The pre-fix 170.76 was taken at
# 53.6 C, which is a different regime, not a different tree.
#
# This queue waits for the board to cool into the 52-56 C band the reference gate uses, then measures
# the null again and the wall in that band. Nothing is compared across bands.
set -u
cd "$(dirname "$0")/../.." || exit 1
OUT=docs/rknpu/results/step1c
mkdir -p "$OUT"
PY=.venv/bin/python
ZONE=/sys/class/thermal/thermal_zone0/temp

temp() { echo $(( $(cat $ZONE) / 1000 )); }
echo "start temp $(temp) C"
for _ in $(seq 1 60); do
  t=$(temp)
  [ "$t" -le 56 ] && break
  sleep 20
done
echo "cooled to $(temp) C after waiting"

arm() {
  local name=$1; shift
  [ -s "$OUT/$name.log" ] && { echo "skip $name (already ran)"; return; }
  echo "== $name (temp before $(temp) C) =="
  PARALLEL=0 DEV=CPU:CLANG timeout 2400 "$@" > "$OUT/$name.log" 2>&1
  echo "   exit=$? temp after $(temp) C" | tee -a "$OUT/$name.log" | tail -1
}

arm null-cool "$PY" extra/rockchip/ab_null.py 2 8
arm wall-cool "$PY" extra/rockchip/reconcile_wall.py 8
echo "queue step1c done"
