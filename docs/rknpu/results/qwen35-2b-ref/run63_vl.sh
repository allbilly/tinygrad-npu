#!/usr/bin/env bash
# Same command as run.sh with ONE change: --tokens 8 -> 63, so the reference's decode window is
# 62 intervals like ours instead of 7. Its decode_tps = (len(ids)-1)/(stamps[-1]-stamps[0]) is a mean
# over that window, so a 7-interval window and a 63-interval window are not the same statistic.
#
# The command and environment below are copied verbatim from
# docs/rknpu/results/ref-warmed-4b/receipt.json (.command and .effective_environment),
# which is the run that reproduced the archive's pattern. Do not retype flags: five
# were silently dropped once and made prefill run eager (mistake.md M22).
#
# Only two things differ from the receipt:
#   --runs 5   instead of 3, to get more samples of the bimodal prefill behaviour
#   the wrapper is trial_phase_probe.py, which splits each window into host CPU time
#   and time blocked in the blocking NPU ioctl
#
# Usage: bash docs/rknpu/results/ref-profile/run.sh [runs]
set -euo pipefail

RUNS="${1:-5}"
OUT=/home/orangepi/pr/tinygrad/docs/rknpu/results/qwen3vl-ref63
TREE=/home/orangepi/tg-qwen35-pack-signature-fix
PY=/home/orangepi/tinygrad/.venv/bin/python
PROBE=/home/orangepi/pr/tinygrad/.venv/bin/python

export ONPU_REPLAY_PROFILE=1
export DEV=CPU HALF=1 JIT=1 CAPTURING=1 PARALLEL=0 PROFILE=0 VIZ=0 DEBUG=0
export PYTHONDONTWRITEBYTECODE=1
export PYTHONPATH="$TREE"
export ONPU_BENCHMARK_CHECKPOINT_SHA256=1e8db19207c8ce0733ddd78c2eff8a9e22c27c82f4443df94c25792ed8fe04f2
export ONPU_CPU_DECODE_POOL=0 ONPU_CPU_GQA_PREFILL=0 ONPU_CPU_PREFILL_LAYOUT=1
export ONPU_CPU_TOKEN_INPUTS=1 ONPU_EXP2_FAST_PATH=1 ONPU_FFN_PACKED_UPLOAD=1
export ONPU_GDN_DECODE_PREP_POOL=1 ONPU_GDN_DECODE_SPIN=1 ONPU_GDN_DIRECT_DECODE=1
export ONPU_GDN_PREP_POOL=1 ONPU_HOST_POOL_WFE=1 ONPU_INT8_DECODE_NARROW_CBUF=1
export ONPU_INT8_EXPERT_DEPTHS=0 ONPU_INT8_NATURAL2304=1 ONPU_INT8_SDK_PREFILL=0
export ONPU_NPU_DOMAINS=3 ONPU_NPU_DOMAIN_BYTES=3221225472 ONPU_PREFILL_CPU_TUNING=1
export ONPU_REPLAY_BORROW_BATCH=1 ONPU_REPLAY_BORROW_OUTPUTS=1 ONPU_REPLAY_DEDUP_GUARDS=1
export ONPU_REPLAY_NATIVE_FROM=1 ONPU_REPLAY_NATIVE_FROM_LARGE=1 ONPU_REPLAY_SCALAR_COPY=1
export ONPU_SHARED_HOST_POOL=1 ONPU_SWIGLU_PACK_STATIC_LAYOUT=1 ONPU_SWIGLU_PREFILL_ROWS=4
export ONPU_ZERO_PAD_VIEWS=1

# `python -m` puts the cwd first on sys.path, ahead of PYTHONPATH. Run from the
# archive tree or the import resolves to this checkout and fails on a missing symbol.
cd "$TREE"

exec taskset -c 4-7 "$PY" -u -m extra.rockchip.benchmark_inference \
  --checkpoint /home/orangepi/vlm-bench/baseline-20261021/checkpoints/Qwen3-VL-2B/Qwen3VL-2B-Instruct-Q8_0.gguf \
  --input /home/orangepi/vlm-bench/baseline-20261021/main-task-20261023/staged/w8a8-sweep-v1/inputs/qwen35-4b.txt \
  --device CPU --precision int8 --prefill on --decode on \
  --context 512 --tokens 63 --warmups 2 --runs "$RUNS" --chunk-size 128 --tile-columns 24384 \
  --fuse-projections --cpu-attention --native-replay --fused-ffn --split-down --fused-qkv \
  --cpu-norm --cpu-fast-softmax --cache-cleaning --wake-helper --cpu-pool --cpu-prefill-pool \
  --share-projection-weights --cpu-recurrent-scan --fused-swiglu-ffn --fused-swiglu-decode \
  --fused-qkv-without-norm --fused-recurrent-projections --cpu-q8-embedding --scalar-decode-loop \
  --trim-preparation-cache --file-backed-cpu-weights --defer-weight-realization \
  --report "$OUT/report.json"
