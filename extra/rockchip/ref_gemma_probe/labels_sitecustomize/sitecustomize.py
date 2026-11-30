"""Injected into the reference worker: the exact per-call label list of each native replay.

The reference compiles a C replay for the prefill graph and submits through libc, so neither a
Python ioctl hook nor `exec_kernel` sees the calls. `NativeReplay` does hold `self.labels`, built
from the captured calls' kernel names, which carry the INT8 geometry (`rockchip_int8_{m}_{n}_{k}`).
Recording it names every prefill projection and its order, which is the port spec.

Also records `exec_kernel` names in case the path falls back to the ordinary captured JIT.

Dumps to $LABELS_OUT on SIGUSR2/SIGTERM/exit.
"""
import atexit
import json
import os
import signal
import sys
import traceback

_replays = []
_kernels = {}
_live = []
_done = [False]


def _install():
    from tinygrad.engine import realize
    orig_exec = realize.exec_kernel

    def exec_kernel(ctx, call, ast, devices=None):
        name = str(getattr(ast.arg, "name", "?"))
        _kernels[name] = _kernels.get(name, 0) + 1
        return orig_exec(ctx, call, ast, devices)

    realize.exec_kernel = exec_kernel

    from tinygrad.llm.kernels import rockchip_replay as rr
    orig_init = rr.NativeReplay.__init__

    def init(self, *a, **kw):
        orig_init(self, *a, **kw)
        try:
            labels = list(getattr(self, "labels", []))
        except Exception:  # noqa: BLE001
            labels = []
        _live.append(self)
        _replays.append({"labels": labels, "submits": int(getattr(self, "submits", 0)),
                         "calls": len(getattr(self, "calls", []))})
        # Per-label host ns, filled by __call__ only when ONPU_REPLAY_PROFILE=1.
        try:
            self._probe_ref = True
        except Exception:  # noqa: BLE001
            pass

    rr.NativeReplay.__init__ = init


try:
    _install()
except Exception:  # noqa: BLE001
    _kernels["__probe_error__"] = traceback.format_exc(limit=4)


def _profile_of(obj):
    ns = getattr(obj, "profile_ns", None)
    counts = getattr(obj, "profile_counts", None)
    if not ns or not counts:
        return None
    return {label: [int(counts[label]), int(ns[label])] for label in counts}


def _dump():
    base = os.environ.get("LABELS_OUT")
    if not base or not (_replays or _kernels):
        return
    out = f"{base}.{os.getpid()}"
    prof = {}
    for obj in _live:
        part = _profile_of(obj)
        if part:
            for label, (n, ns) in part.items():
                slot = prof.setdefault(label, [0, 0])
                slot[0] += n
                slot[1] += ns
    with open(out, "w") as fh:
        json.dump({"replays": _replays, "exec_kernels": _kernels, "profile": prof}, fh, indent=1)


def _term(signum, frame):
    _dump()
    os._exit(0)


atexit.register(_dump)
signal.signal(signal.SIGUSR2, lambda s, f: _dump())
signal.signal(signal.SIGTERM, _term)
if os.environ.get("PROBE_LOG"):
    sys.stderr.write("label probe installed\n")
