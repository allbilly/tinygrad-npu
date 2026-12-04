#!/bin/bash
# Step 1d: re-dump the kernel sources and per-kernel timing on the corrected path, then measure the
# two numbers the plan is waiting on:
#   - `probe_down_cores.py`: is the 2560x4096 submit 402 us because we split n across three cores?
#     Device-only, so it is stable at any temperature.
#   - `reconcile_wall.py`: quantise / dequantise / syncs / other CPU as four buckets that sum to the
#     wall, instead of one 35 ms "host CPU" line.
#
# The pre-fix MANIFEST is moved aside rather than overwritten: the docs cite its device table, and an
# artefact that disappears from under a quoted number is how a retraction becomes a contradiction.
set -u
cd "$(dirname "$0")/../.." || exit 1
OUT=docs/rknpu/results/step1d
mkdir -p "$OUT"
PY=.venv/bin/python

for _ in $(seq 1 360); do fuser /tmp/rk3588_npu_submit.lock >/dev/null 2>&1 || break; sleep 5; done
fuser /tmp/rk3588_npu_submit.lock >/dev/null 2>&1 && { echo "NPU still owned; aborting"; exit 1; }

arm() {
  local name=$1; shift
  [ -s "$OUT/$name.log" ] && { echo "skip $name (already ran)"; return; }
  echo "== $name =="
  PARALLEL=0 DEV=CPU:CLANG timeout 3000 "$@" > "$OUT/$name.log" 2>&1
  echo "   exit=$?" | tee -a "$OUT/$name.log" | tail -1
}

if [ ! -d docs/rknpu/results/superseded/decode-kernels-prefix ]; then
  mkdir -p docs/rknpu/results/superseded
  mv docs/rknpu/results/decode-kernels docs/rknpu/results/superseded/decode-kernels-prefix
fi
arm dump-kernels "$PY" extra/rockchip/dump_decode_kernels.py
arm down-cores   "$PY" extra/rockchip/probe_down_cores.py 60
arm phases       "$PY" extra/rockchip/reconcile_wall.py 8
echo "queue step1d done"
