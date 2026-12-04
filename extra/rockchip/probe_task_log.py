#!/usr/bin/env python3
"""Name the prefill task composition: record (m, n, k, tasks) per `int8_task_plan` call.

qwen2-05b's certified report records 453 prefill tasks for 121 submits; today the same run records 741. This logs
every plan built during one warm prefill and aggregates by shape, so the extra 288 tasks are named instead of
inferred.

  DEV=CPU HALF=1 JIT=1 CAPTURING=1 PARALLEL=0 .venv/bin/python extra/rockchip/probe_task_log.py <ckpt>
"""
import sys, pathlib, collections
HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import decode_measure as dm  # noqa: E402
import thread_split  # noqa: E402
thread_split.install()
from tinygrad.llm.kernels import replay_c as RC  # noqa: E402
RC.install()
from tinygrad import Tensor  # noqa: E402
from tinygrad.llm.model import Transformer  # noqa: E402
from tinygrad.uop.ops import UOp  # noqa: E402
import numpy as np  # noqa: E402
from kernels.npu import npu_linear as NL  # noqa: E402
import tinygrad.runtime.ops_rockchip as R  # noqa: E402

CKPT = sys.argv[1]
ids = list(dm.Workload.read(HERE / "oracle-prompt.json").prompt_ids)[:128]
model, _ = Transformer.from_gguf(CKPT, max_context=dm.CONTEXT)
NL.fuse_linears(model); NL.replace_linears(model); NL.prepare_linears(model)
tp, var = Tensor([0.0]), UOp.variable("start_pos", 0, dm.CONTEXT - 1)
PRE = Tensor(ids, dtype="int32").reshape(1, len(ids))
model(PRE, (var.bind(0),), tp).realize()          # build
# the plans are cached after the first prefill, so a logged run has to rebuild them
NL._FUSED_PLANS.clear(); NL._FUSED_PROGRAMS.clear()
model.prefill_jit.reset()
R.TASK_LOG = []
model(PRE, (var.bind(0),), tp).realize()          # one logged prefill, plans rebuilt
log = R.TASK_LOG
R.TASK_LOG = None
agg = collections.Counter()
tasks = collections.Counter()
for m, n, k, t, parts in log:
  agg[(m, n, k)] += 1
  tasks[(m, n, k)] = t
print(f"{len(log)} plans, {sum(t for _, _, _, t, _ in log)} tasks")
for key, calls in agg.most_common(12):
  print(f"  m={key[0]:4d} n={key[1]:6d} k={key[2]:5d}  plans {calls:4d}  tasks/plan {tasks[key]}  "
        f"parts {log[[ (m,n,k) for m,n,k,_,_ in log].index(key)][4]}")
