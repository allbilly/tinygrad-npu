#!/usr/bin/env python3
"""CPU-only checks of the ABBA harness gates. No model, checkpoint, or NPU submit.

Each gate in `ab_fused_host.py` exists because a run could otherwise be accepted on evidence that
does not describe the timed program. This drives the real `main()` with a mock model, so the gates
are exercised through the same code path a hardware run uses:

  * an identical arm pair is accepted, and one changed logit rejects it;
  * an NPU clock that moves between trials rejects the run;
  * a failed submit status raises instead of being read as a fast arm;
  * each capture keeps the plan objects its generated program points at;
  * a process that is not pinned to the four big cores is refused before timing;
  * a compiled native replay that falls back is refused.

Run: DEV=CPU .venv/bin/python extra/rockchip/test_abba_gates.py
"""
from __future__ import annotations

import contextlib
import ctypes
import importlib
import io
import itertools
import pathlib
import sys
import time
from types import SimpleNamespace
from unittest.mock import patch

import numpy as np

HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
ab = importlib.import_module("ab_fused_host")

CLOCKS = {"npu_cur_hz": 1000000000, "npu_min_hz": 1000000000, "cpu6_hz": 2256000,
          "cpu6_gov": "performance", "ddr_hz": 2112000000}
SUBMITS, TASKS = 297, 1302


class FakePlan:
  def __init__(self, gelu_up: bool) -> None:
    self.key = SimpleNamespace(gelu_up=gelu_up)
    self.status = ctypes.c_int(0)


class FakeModel:
  """Counters and plan ownership behave like the real forward; nothing is compiled."""

  def __init__(self, npu, logits_offset) -> None:
    self.npu, self.logits_offset = npu, logits_offset

  def _step(self) -> None:
    pass

  def __call__(self, *args):
    return self

  def _work(self) -> None:
    if not ab.NL._FUSED_PLANS:
      # The wide GELU arm owns 60 down plans that fuse the activation; every other arm owns one.
      for index in range(60 if ab.NL.FFN_GELU_QUANT else 1):
        ab.NL._FUSED_PLANS[index] = FakePlan(bool(ab.NL.FFN_GELU_QUANT))
    self.npu.submit_count += SUBMITS
    self.npu.task_count += TASKS
    self.npu.submit_seconds += 0.001

  def realize(self):
    self._work()
    return self

  def logits(self, *args):
    # `model.logits` runs the same forward, so it must own the same plans and issue the same work.
    self._work()
    logits = np.zeros(262144, dtype=np.float32)
    # The injected error exists only on the candidate arm, as a numerics change would.
    logits[-1] = self.logits_offset if ab.NL.FFN_GELU_QUANT else 0.0
    return SimpleNamespace(realize=lambda: None, numpy=lambda: logits)


class NullProgress:
  def __init__(self, path) -> None:
    pass

  @staticmethod
  def stage(name):
    return contextlib.nullcontext()


def run(which: str, *, moved_clock=False, changed_logits=False, pin_error=None, affinity=(4, 5, 6, 7),
        submit_error=0):
  npu = SimpleNamespace(submit_count=0, task_count=0, submit_seconds=0.0)
  reports: list[dict] = []
  ticks = iter({**CLOCKS, "npu_cur_hz": 800000000 if moved_clock and i == 4 else 1000000000}
               for i in range(40))
  timer = itertools.count(step=0.5)
  replay = itertools.count(step=0.25)
  model = FakeModel(npu, 1.0 if changed_logits else 0.0)
  ab.NL._FUSED_PLANS.clear()
  with contextlib.ExitStack() as stack:
    stack.enter_context(patch.object(sys, "argv", ["ab_fused_host.py", "--which", which]))
    for module, keys in (
        (ab, {"Device": {"ROCKCHIP": npu}, "Progress": NullProgress, "PIN_ERROR": pin_error,
              "clocks": lambda: next(ticks), "temp_c": lambda: 65.0, "provenance": dict,
              "_install_norm_hook": lambda: None,
              "TinyJit": lambda fn: fn,
              "replay_counters": lambda: (next(replay), 0),
              "time": SimpleNamespace(perf_counter=lambda: next(timer), monotonic=time.monotonic)}),
        (ab.DM, {"BIG_CORES": (4, 5, 6, 7)}),
        (ab._G4, {"Gemma4Transformer": FakeModel}),
        (ab.Transformer, {"from_gguf": lambda *a, **kw: (model, {})}),
        (ab.NL, {"fuse_linears": lambda m: 0, "replace_linears": lambda m: 212, "prepare_linears": lambda m: 0}),
        (ab.pathlib.Path, {"mkdir": lambda *a, **kw: None,
                           "write_text": lambda p, s: reports.append(ab.json.loads(s))})):
      for name, value in keys.items():
        stack.enter_context(patch.object(module, name, value))
    stack.enter_context(patch.object(ab.os, "sched_getaffinity", lambda _pid: set(affinity)))
    stack.enter_context(contextlib.redirect_stdout(io.StringIO()))
    # The submit-status gate is per plan; a nonzero status must abort the trial.
    if submit_error:
      original = ab.check_submit_status
      failing = SimpleNamespace(status=ctypes.c_int(submit_error), key="failing")
      stack.enter_context(patch.object(ab, "check_submit_status",
                                       lambda plans, stage: original((failing,), stage)))
    rc = ab.main()
  ab.NL._FUSED_PLANS.clear()
  return rc, reports[-1]


def check_arm_lifetime() -> None:
  """The timed replay keeps each plan's address, so clearing the cache must not free it.

  `build_arm` clears the shared caches between arms. This builds both arms the way `main()` does
  and checks that the first arm's plans are still the live objects its generated program points at.
  """
  npu = SimpleNamespace(submit_count=0, task_count=0, submit_seconds=0.0)
  model = FakeModel(npu, 0.0)
  ab.NL._FUSED_PLANS.clear()
  ab._PROG = NullProgress(None)
  prompt, temperature, pos_zero = object(), object(), object()
  with contextlib.ExitStack() as stack:
    stack.enter_context(patch.object(ab, "TinyJit", lambda fn: fn))
    stack.enter_context(contextlib.redirect_stdout(io.StringIO()))
    for module, keys in ((ab.NL, {"fuse_linears": lambda m: 0}),):
      for name, value in keys.items():
        stack.enter_context(patch.object(module, name, value))
    off = ab.build_arm("off", lambda: None, model, prompt, temperature, pos_zero, [])
    first = off.plans
    assert len(first) == 1, len(first)
    on = ab.build_arm("on", lambda: None, model, prompt, temperature, pos_zero, [])
  assert on.plans and on.plans != first, "the second capture did not build its own plans"
  assert isinstance(first[0].status, ctypes.c_int), "the first capture's plan was freed"
  ab.NL._FUSED_PLANS.clear()
  print(f"captures keep their own plans across the cache clear: {len(first)} off, {len(on.plans)} on")


def main() -> int:
  # 1. A correct run of the control is accepted.
  rc, report = run("none")
  assert rc == 0 and report["problems"] == [], report["problems"]
  assert len(report["trials"]) == 12
  assert all(t["submits"] == SUBMITS and t["tasks"] == TASKS for t in report["trials"])
  print(f"control accepted: rc={rc}, {len(report['trials'])} trials, {report['problems']=}")
  check_arm_lifetime()

  # 2. The same run with one changed logit is rejected by the logits gate.
  rc, report = run("geluq", changed_logits=True)
  assert rc == 1 and "logits gate" in " ".join(report["problems"]), report["problems"]
  print(f"changed logits rejected: rc={rc}, problems={report['problems']}")

  # 3. A bitwise logits pair still passes the candidate's mechanism gate.
  rc, report = run("geluq")
  assert rc == 0, report["problems"]
  assert report["logits_gate"]["bitwise"] and report["logits_gate"]["values"] == 262144
  print(f"bitwise logits accepted: {report['logits_gate']['sha256_16']}")

  # 4. An NPU clock that moves between trials invalidates the run.
  rc, report = run("none", moved_clock=True)
  assert rc == 1 and "NPU clock" in " ".join(report["problems"]), report["problems"]
  print(f"moved NPU clock rejected: rc={rc}, problems={report['problems']}")

  # 5. A failed device status aborts instead of timing.
  try:
    run("none", submit_error=-1)
  except RuntimeError as e:
    assert "submit failed" in str(e), e
    print(f"failed submit rejected: {e}")
  else:
    raise AssertionError("a failed submit was accepted")

  # 6. A process outside the big-core set is refused before any timing.
  for pin_error, affinity in ((None, (0, 1, 2, 3)), ("affinity failed", (4, 5, 6, 7))):
    try:
      run("none", pin_error=pin_error, affinity=affinity)
    except SystemExit as e:
      assert "affinity" in str(e), e
      print(f"unpinned process refused: {e}")
    else:
      raise AssertionError("an unpinned process was accepted")

  # 7. The native-replay gate accepts a compiled run and refuses a fallback.
  # `replay_counters` is replaced so the gate itself is tested, not the state of this process.
  with patch.object(ab, "replay_counters", lambda: (0.5, 0)):
    ab.check_native_replay((0.0, 0), "compiled")
  with patch.object(ab, "replay_counters", lambda: (0.5, 0)):
    try:
      ab.check_native_replay((1.0, 0), "no replay")
    except RuntimeError as e:
      assert "did not run" in str(e), e
      print(f"missing native replay refused: {e}")
    else:
      raise AssertionError("a run without native replay was accepted")
  with patch.object(ab, "replay_counters", lambda: (1.0, 1)):
    try:
      ab.check_native_replay((0.0, 0), "fallback")
    except RuntimeError as e:
      assert "did not run" in str(e), e
      print(f"native-replay fallback refused: {e}")
    else:
      raise AssertionError("a replay fallback was accepted")

  print("\nall ABBA gates behave as specified on CPU; no checkpoint loaded and no submit issued")
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
