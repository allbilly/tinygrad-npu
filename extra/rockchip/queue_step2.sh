#!/bin/bash
# Step 2 of plan.md: the artifacts half, regenerated on the corrected path, plus the prefill gate.
#
# The committed MANIFEST and kernel sources were dumped from a pipeline that read fp16 as fp32
# (mistake.md M99), so their per-kernel times describe work that produced zeros. Re-dump from the fixed
# path. Then measure prefill with the frozen protocol, because the fix adds one fp32 cast per fp16
# activation and the submit/timing work must not pay for it later.
set -u
cd "$(dirname "$0")/../.." || exit 1
OUT=docs/rknpu/results/step1
mkdir -p "$OUT"
PY=.venv/bin/python
CKPT=/home/orangepi/vlm-bench/baseline-20261021/checkpoints/Qwen3.5-4B/Qwen3.5-4B-Q8_0.gguf

arm() {
  local name=$1; shift
  [ -s "$OUT/$name.log" ] && { echo "skip $name (already ran)"; return; }
  echo "== $name =="
  PARALLEL=0 DEV=CPU:CLANG timeout 2400 "$@" > "$OUT/$name.log" 2>&1
  echo "   exit=$?" | tee -a "$OUT/$name.log" | tail -1
}

arm dump-kernels "$PY" extra/rockchip/dump_decode_kernels.py
arm shape-device "$PY" extra/rockchip/shape_device_ab.py 12
arm prefill-3plus3 "$PY" extra/rockchip/bench_llm.py --ckpt "$CKPT" --npu \
    --name plan-postfix-ctx512 --out "$OUT/bench" --prompt 128 --gen 64 --warmups 3 --runs 3 --context 512
# Same run with the hoisted embedding row, so the 1.59 ms gather is measured on a shipped path rather
# than a probe (plan.md item 3).
arm prefill-embd "$PY" extra/rockchip/bench_llm.py --ckpt "$CKPT" --npu --embd \
    --name plan-postfix-embd-ctx512 --out "$OUT/bench" --prompt 128 --gen 64 --warmups 3 --runs 3 --context 512
# Does the corrected INT8 path decode the same text as the stock weights? Logits can agree to 8%
# cosine and still pick a different token, so this compares the emitted ids (greedy, argmax in numpy
# for both arms). Fused first: it is the fast arm and the stock arm is the slow CPU reference.
arm greedy-fused "$PY" extra/rockchip/decode_gate.py --greedy --steps 16 --tokens 64 --dir "$OUT/gate"
arm greedy-stock "$PY" extra/rockchip/decode_gate.py --stock --greedy --steps 16 --tokens 64 --dir "$OUT/gate"
echo "queue step2 done"
