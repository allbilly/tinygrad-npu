"""Injected into the reference benchmark run: record the driver's hw_elapse_time per submit.

PYTHONPATH is prepended with this directory, so `site` imports it before the benchmark. It wraps
`rk.DRM_IOCTL_RKNPU_SUBMIT` at module level (the reference calls it as `rk.DRM_IOCTL_RKNPU_SUBMIT`)
and writes (hw_ns, domain, tasks) tuples to ELAPSE_OUT at exit.
"""
import atexit
import json
import os

_stats = []
try:
    from tinygrad.runtime.autogen import rockchip as rk
    _orig = rk.DRM_IOCTL_RKNPU_SUBMIT

    def _wrap(*a, **kw):
        made = _orig(*a, **kw)
        _stats.append((int(getattr(made, "hw_elapse_time", 0) or 0),
                       int(getattr(made, "iommu_domain_id", -1)),
                       int(getattr(made, "task_number", 0))))
        return made

    rk.DRM_IOCTL_RKNPU_SUBMIT = _wrap
except Exception as exc:  # noqa: BLE001
    _stats.append(("import_error", repr(exc)))


def _page_sizes():
    import re
    counts = {}
    cur = None
    for line in open("/proc/self/smaps"):
        head = line.split()
        if head and head[0].count("-") == 1:
            try:
                lo, hi = (int(x, 16) for x in head[0].split("-"))
            except ValueError:
                cur = None
                continue
            cur = [hi - lo, 0, 0]
        elif cur is not None:
            m = re.match(r"KernelPageSize:\s+(\d+) kB", line)
            if m:
                cur[1] = int(m.group(1))
            m = re.match(r"MMUPageSize:\s+(\d+) kB", line)
            if m:
                cur[2] = int(m.group(1))
                key = f"{cur[1]}/{cur[2]}"
                slot = counts.setdefault(key, [0, 0])
                slot[0] += 1
                if cur[0] >= 1 << 20:
                    slot[1] += 1
    return counts


@atexit.register
def _dump():
    out = os.environ.get("ELAPSE_OUT")
    if out:
        with open(out, "w") as fh:
            json.dump(_stats, fh)
        smaps = os.environ.get("SMAPS_OUT")
        if smaps:
            with open(smaps, "w") as fh:
                json.dump(_page_sizes(), fh)
