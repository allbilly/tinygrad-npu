#!/usr/bin/env python3
"""One-prefill probe: per-shape INT8 task/submit counts, no timing claims.

`int8_task_plan` already has a probe-only `TASK_LOG`; this wrapper turns it on
before the model runs, then aggregates the entries by `(m, n, k)`. Prefill rows
use m=128 (or m=64 for the down), decode uses m=1, so the two are separated in
the output.

The point is to locate the mainline's 519 prefill tasks against cmac25's 450
without another 1 GHz experiment. Run it at the stable 600 MHz point:

  DEV=CPU .venv/bin/python -u extra/rockchip/probe_task_counts.py \
    --ckpt ~/models/qwen2-05b/qwen2-0_5b-instruct-q8_0.gguf \
    --out /tmp/opencode/task-counts --prompt 128 --gen 1 --context 512 \
    --warmups 0 --runs 1

The report is a probe, not a benchmark: the task counts are exact, the timings
are not a target verdict (one run, gen 1, no cool-to).
"""
from __future__ import annotations

import collections, json, pathlib, sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))

import thread_split  # noqa: E402

thread_split.install()

from tinygrad.llm.kernels import replay_c  # noqa: E402

replay_c.install()

import tinygrad.runtime.ops_rockchip as rk  # noqa: E402
import kernels.npu.npu_linear as npu_linear  # noqa: E402

rk.TASK_LOG = []
npu_linear.FUSED_TASK_LOG = []

from bench_llm import main  # noqa: E402
import bench_llm  # noqa: E402

try:
  bench_llm.PROCESS_START_TEMP_C = float(pathlib.Path("/sys/class/thermal/thermal_zone0/temp").read_text()) / 1000
except OSError:
  bench_llm.PROCESS_START_TEMP_C = None

# The benchmark's own args, with --npu forced and the probe's short protocol.
args = [
  "--ckpt", str(pathlib.Path(sys.argv[1]).expanduser()) if len(sys.argv) > 1 else
            str(pathlib.Path("~/models/qwen2-05b/qwen2-0_5b-instruct-q8_0.gguf").expanduser()),
  "--name", "task-counts",
  "--out", str(pathlib.Path(sys.argv[2]) if len(sys.argv) > 2 else pathlib.Path("/tmp/opencode/task-counts")),
  "--npu", "--prompt", "128", "--gen", "1", "--context", "512", "--warmups", "0", "--runs", "1",
]
sys.argv = [sys.argv[0]] + args

rc = main(replay_installed=True)

agg = collections.defaultdict(lambda: {
  "plans": 0, "submits": 0, "tasks": 0, "split_k": 0, "k2": 0, "m_rows": 0, "cols": 0,
})
for m, n, k, tasks, split_k, k2, m_rows, ncols in npu_linear.FUSED_TASK_LOG:
  row = agg[(m, n, k)]
  chains = 2 if split_k else 1
  row["plans"] += 1
  row["submits"] += chains
  row["tasks"] += tasks * chains
  row["split_k"] += bool(split_k)
  row["k2"] += bool(k2)
  row["m_rows"] += bool(m_rows)
  row["cols"] += bool(ncols)

prefill = {f"{m}x{n}x{k}": v for (m, n, k), v in agg.items() if m >= 64}
decode = {f"{m}x{n}x{k}": v for (m, n, k), v in agg.items() if m == 1}
out = {
  "kind": "task-count-probe",
  "prefill": prefill,
  "decode": decode,
  "prefill_plans": sum(v["plans"] for v in prefill.values()),
  "prefill_submits": sum(v["submits"] for v in prefill.values()),
  "prefill_tasks": sum(v["tasks"] for v in prefill.values()),
  "decode_plans": sum(v["plans"] for v in decode.values()),
  "decode_submits": sum(v["submits"] for v in decode.values()),
  "decode_tasks": sum(v["tasks"] for v in decode.values()),
  "task_log_entries": len(rk.TASK_LOG),
  "task_log_tasks": sum(t for _, _, _, t, _ in rk.TASK_LOG),
}
print("[task-counts] " + json.dumps(out, sort_keys=True), flush=True)
raise SystemExit(rc)
