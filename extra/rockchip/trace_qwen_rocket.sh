#!/usr/bin/env bash
# Capture the last decode window from a full benchmark. Only tracefs operations
# need sudo; the model, compiler, and result files run under the calling user.
set -euo pipefail
cd "$(dirname "$0")/../.."
if (( EUID == 0 )); then echo "Run as your benchmark user (without sudo)." >&2; exit 1; fi
ckpt=${1:?Usage: bash extra/rockchip/trace_qwen_rocket.sh checkpoint.gguf}
[[ -r $ckpt ]]
out=$(mktemp -d docs/rknpu/results/rocket-qwen2-05b-parallel/trace-XXXXXXXX)
instance=/sys/kernel/tracing/instances/rocket-qwen-$$
sudo mkdir "$instance"
cleanup() {
  sudo sh -c 'echo 0 > "$1/tracing_on"; rmdir "$1"' sh "$instance"
}
trap cleanup EXIT
sudo sh -eu -c '
  cd "$1"
  echo 0 > tracing_on
  echo mono > trace_clock
  echo 2048 > buffer_size_kb
  for event in drm_sched_job_queue drm_sched_job_run drm_sched_job_done; do
    echo 1 > "events/gpu_scheduler/$event/enable"
  done
  echo "irq == 85 || irq == 86 || irq == 87" > events/irq/irq_handler_entry/filter
  echo 1 > events/irq/irq_handler_entry/enable
  echo 1 > tracing_on
' sh "$instance"
export PATH="/tmp/opencode/clang/root/usr/bin:$PATH"
export LD_LIBRARY_PATH="/tmp/opencode/clang/root/usr/lib/aarch64-linux-gnu${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}"
DEV=CPU .venv/bin/python -u - --ckpt "$ckpt" --name rocket-trace --out "$out" --npu \
  --prompt 128 --gen 63 --context 512 --warmups 3 --runs 3 > "$out/bench.log" 2>&1 <<'PY'
import runpy, time
from tinygrad import helpers

original = helpers.profile_marker
def marker(name, *args, **kwargs):
  if name in ("decode_start", "decode_end"):
    print(name, time.monotonic_ns(), flush=True)
  return original(name, *args, **kwargs)

helpers.profile_marker = marker
runpy.run_path("extra/rockchip/bench_replay_c.py", run_name="__main__")
PY
sudo sh -ec 'echo 0 > "$1/tracing_on"; cat "$1/trace"' sh "$instance" | gzip -1 > "$out/trace.gz"
echo "$out"
