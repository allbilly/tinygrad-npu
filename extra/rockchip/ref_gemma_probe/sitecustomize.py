"""Injected into a reference (onpu) run: total driver NPU-busy time and submit wall.

Why this exists: the published 479.08 ms cell and our 539.46 ms control both run on this
board. Whether the difference is the device body or the host cannot be read from the
cell, so it has to be measured on the reference's own submits. `hw_elapse_time` is the
driver's own NPU-busy figure, the same field our `fused_stats[7]` accumulates.

Records, in this process:
  * every `DRM_IOCTL_RKNPU_SUBMIT`: hw_elapse_time ns, ioctl wall ns, task number,
  * every `realize.exec_kernel` boundary (when the path calls it): program name, wall,
    and the hw ns accumulated inside that call.

PYTHONPATH must list this directory before `~/oNPU` and the backend tree. Output goes to
ELAPSE_OUT as JSON on a clean exit, on SIGTERM, and on SIGINT.

Read-only with respect to the reference: nothing is written into the archive.
"""
import atexit
import json
import os
import signal
import sys
import time
import traceback

_hw_ns = 0
_ioctl_wall_ns = 0
_submits = 0
_tasks = 0
_epoch = 0            # bumped on every submit so a kernel boundary can claim its own submits
_by_size = {}         # (task_number, round(hw/100us)) -> [count, hw_ns, wall_ns]
_by_name = {}         # program name -> [count, wall_ns, hw_ns, submits]
_errors = []


def _install_submit():
    from tinygrad.runtime.autogen import rockchip as rk
    orig = rk.DRM_IOCTL_RKNPU_SUBMIT

    def wrapped(*a, **kw):
        global _hw_ns, _ioctl_wall_ns, _submits, _tasks, _epoch
        t0 = time.perf_counter_ns()
        made = orig(*a, **kw)
        dt = time.perf_counter_ns() - t0
        hw = int(getattr(made, "hw_elapse_time", 0) or 0)
        tasks = int(getattr(made, "task_number", 0) or 0)
        _hw_ns += hw
        _ioctl_wall_ns += dt
        _submits += 1
        _tasks += tasks
        _epoch += 1
        slot = _by_size.setdefault((tasks, hw // 100_000), [0, 0, 0])
        slot[0] += 1
        slot[1] += hw
        slot[2] += dt
        return made

    rk.DRM_IOCTL_RKNPU_SUBMIT = wrapped


def _install_exec_kernel():
    from tinygrad.engine import realize

    orig = realize.exec_kernel

    def wrapped(ctx, call, ast, devices=None):
        global _epoch
        name = getattr(ast.arg, "name", None) or type(ast.arg).__name__
        hw0, sub0, ep0 = _hw_ns, _submits, _epoch
        t0 = time.perf_counter_ns()
        try:
            return orig(ctx, call, ast, devices)
        finally:
            slot = _by_name.setdefault(str(name), [0, 0, 0, 0])
            slot[0] += 1
            slot[1] += time.perf_counter_ns() - t0
            slot[2] += _hw_ns - hw0
            slot[3] += _submits - sub0

    realize.exec_kernel = wrapped


for _fn in (_install_submit, _install_exec_kernel):
    try:
        _fn()
    except Exception:  # noqa: BLE001 - a probe must never break the run it observes
        _errors.append(f"{_fn.__name__}: {traceback.format_exc(limit=3)}")


def _dump():
    out = os.environ.get("ELAPSE_OUT")
    if not out:
        return
    try:
        payload = {
            "hw_ns": _hw_ns,
            "ioctl_wall_ns": _ioctl_wall_ns,
            "submits": _submits,
            "tasks": _tasks,
            "by_size": {f"{k[0]}tasks/{k[1] * 0.1:.1f}us": v for k, v in sorted(_by_size.items())},
            "by_kernel": _by_name,
            "probe_errors": _errors,
            "pid": os.getpid(),
        }
        with open(out, "w") as fh:
            json.dump(payload, fh, indent=1)
    except Exception:  # noqa: BLE001
        pass


def _term(signum, frame):
    _dump()
    os._exit(0)


def _snapshot(signum, frame):
    # SIGUSR1: dump cumulative counters and keep running, so a request boundary can be
    # read without restarting the process (weight load dominates a run's wall time).
    _dump()


atexit.register(_dump)
for _sig in (signal.SIGTERM, signal.SIGINT):
    try:
        signal.signal(_sig, _term)
    except Exception:  # noqa: BLE001
        pass
try:
    signal.signal(signal.SIGUSR1, _snapshot)
except Exception:  # noqa: BLE001
    pass

# The C dump rides on this file: a worker imports only the first `sitecustomize` on its path.
try:
    import c_dump_hook
    _errors.append("c_dump") if os.environ.get("PROBE_LOG") and c_dump_hook.OUT else None
except Exception as _exc:  # noqa: BLE001
    _errors.append(f"c_dump: {type(_exc).__name__}")

if os.environ.get("PROBE_LOG"):
    sys.stderr.write(f"ref probe installed: {_errors or 'ok'}\n")
