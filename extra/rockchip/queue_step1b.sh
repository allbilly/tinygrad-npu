#!/bin/bash
# Step 1b of plan.md: the fp16-direct quantiser (`qz_row_h`), measured.
#
# `packed_matmul_int8_fused` no longer casts an fp16 activation to fp32. The kernel reads the half buffer
# with its own pointer type, which removes one cast kernel per call (96 per decode token, measured
# 5.3 ms of CPU). Host parity of the new quantiser is checked separately and needs no device:
#   python extra/rockchip/check_qz_half.py     -> 405 row cases, all identical
set -u
cd "$(dirname "$0")/../.." || exit 1
OUT=docs/rknpu/results/step1b
mkdir -p "$OUT"
# Single NPU owner: wait for any other worker to release the submit lock, then take it ourselves.
for _ in $(seq 1 360); do fuser /tmp/rk3588_npu_submit.lock >/dev/null 2>&1 || break; sleep 5; done
PY=.venv/bin/python
CKPT=/home/orangepi/vlm-bench/baseline-20261021/checkpoints/Qwen3.5-4B/Qwen3.5-4B-Q8_0.gguf

arm() {
  local name=$1; shift
  [ -s "$OUT/$name.log" ] && { echo "skip $name (already ran)"; return; }
  echo "== $name =="
  PARALLEL=0 DEV=CPU:CLANG timeout 2400 "$@" > "$OUT/$name.log" 2>&1
  echo "   exit=$?" | tee -a "$OUT/$name.log" | tail -1
}

arm gate-fused "$PY" extra/rockchip/logits_gate.py --tokens 32 --dir "$OUT/gate"
arm wall-fused "$PY" extra/rockchip/reconcile_wall.py 8
arm kernels-fused "$PY" extra/rockchip/decode_kernels_by_name.py 5
arm greedy-fused "$PY" extra/rockchip/decode_gate.py --greedy --steps 16 --tokens 64 --dir "$OUT/gate"
echo "queue step1b done"
