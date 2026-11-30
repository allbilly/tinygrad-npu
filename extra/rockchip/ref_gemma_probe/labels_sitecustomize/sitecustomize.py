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
        _replays.append({"labels": labels, "submits": int(getattr(self, "submits", 0)),
                         "calls": len(getattr(self, "calls", []))})

    rr.NativeReplay.__init__ = init


try:
    _install()
except Exception:  # noqa: BLE001
    _kernels["__probe_error__"] = traceback.format_exc(limit=4)


def _dump():
    base = os.environ.get("LABELS_OUT")
    if not base or not (_replays or _kernels):
        return
    out = f"{base}.{os.getpid()}"
    with open(out, "w") as fh:
        json.dump({"replays": _replays, "exec_kernels": _kernels}, fh, indent=1)


def _term(signum, frame):
    _dump()
    os._exit(0)


atexit.register(_dump)
signal.signal(signal.SIGUSR2, lambda s, f: _dump())
signal.signal(signal.SIGTERM, _term)
if os.environ.get("PROBE_LOG"):
    sys.stderr.write("label probe installed\n")
