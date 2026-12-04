"""Reference gemma4-e2b, same board, with its recipe: where does its prefill time sit?

Runs `python -m onpu` on the archive backend (`--backend ~/tinygrad`, read-only) with the
reference's own checksum-selected recipe applied by the app, loads the gemma4 checkpoint on
ROCKCHIP at context 512, and sends 128-uncached-token requests:

  max_tokens=1  -> prefill through the first output token
  max_tokens=2  -> prefill followed by one decode step
  max_tokens=64 -> the published workload, for TTFT and decode rate

SIGUSR2 snapshots the native submit probe. It separates driver busy time, blocking
ioctl wall time and the intervals between ioctl return and the next entry.
Use --out-dir NEW_DIR to keep the original artifacts.

The checkpoint sha256 is asserted against ours before the run, so a pass cannot be an
artefact of a different file.
"""
from __future__ import annotations

import argparse
import hashlib
import json
import os
import pathlib
import signal
import statistics
import subprocess
import sys
import time
import urllib.error
import urllib.request

A = pathlib.Path("/home/orangepi/oNPU")
R = pathlib.Path("/home/orangepi/tinygrad")
PROBE = pathlib.Path("/home/orangepi/pr/tinygrad/extra/rockchip/ref_gemma_probe")
HERE = pathlib.Path(__file__).resolve().parent
CK = "/home/orangepi/vlm-bench/baseline-20261021/checkpoints/Gemma4-E2B/google_gemma-4-E2B-it-Q8_0.gguf"
CK_SHA = "bb145c0e8c2ede3b6992b881f7eefe6b33275eeb9998f450b5c72f4eb1d78732"
PORT = 8094
BASE = f"http://127.0.0.1:{PORT}"
PROFILE = os.environ.get("REF_PROFILE") == "1"
PROMPT128 = (HERE / "prompt128.txt").read_text()
TARGET_PROMPT = 128
# samples-prefill+{1,2}.json and samples-measured-*.json, checked against report.json.
PREFILL_SUBMITS, DECODE_SUBMITS = 379, 277
IOCTL_SO = pathlib.Path("/home/orangepi/pr/tinygrad/extra/rockchip/ref_gemma_probe/ioctl_probe.so")


def sha256_file(path: str) -> str:
    h = hashlib.sha256()
    with open(path, "rb") as f:
        for block in iter(lambda: f.read(1 << 20), b""):
            h.update(block)
    return h.hexdigest()


def temp() -> float:
    return int(pathlib.Path("/sys/class/thermal/thermal_zone0/temp").read_text()) / 1000


def clocks() -> dict:
    def rd(p: str) -> str:
        try:
            return pathlib.Path(p).read_text().strip()
        except OSError:
            return "?"
    return {"npu_cur": rd("/sys/class/devfreq/fdab0000.npu/cur_freq"),
            "npu_min": rd("/sys/class/devfreq/fdab0000.npu/min_freq"),
            "ddr": rd("/sys/class/devfreq/dmc/cur_freq"),
            "cpu6_cur": rd("/sys/devices/system/cpu/cpufreq/policy6/scaling_cur_freq"),
            "cpu6_gov": rd("/sys/devices/system/cpu/cpufreq/policy6/scaling_governor")}


opener = urllib.request.build_opener(urllib.request.ProxyHandler({}))


def req(route: str, data=None, timeout=900):
    r = urllib.request.Request(BASE + route, data=None if data is None else json.dumps(data).encode(),
                               headers={"Content-Type": "application/json"})
    try:
        with opener.open(r, timeout=timeout) as res:
            return json.load(res)
    except urllib.error.HTTPError as e:  # noqa: BLE001
        raise RuntimeError(f"HTTP{e.code} {route}: {e.read().decode()[:400]}") from e


def snapshot(pid: int, path: pathlib.Path) -> dict:
    path.unlink(missing_ok=True)
    os.kill(pid, signal.SIGUSR1)
    for _ in range(200):
        if path.exists():
            try:
                return json.loads(path.read_text())
            except json.JSONDecodeError:
                pass
        time.sleep(0.01)
    raise RuntimeError("probe snapshot did not appear")


def delta(a: dict, b: dict) -> dict:
    return {k: b[k] - a[k] for k in ("hw_ns", "ioctl_wall_ns", "submits", "tasks")}


def find_worker(app_pid: int) -> int:
    """The app forks `python -m onpu.worker`; the NPU lives in that child, not the app."""
    for _ in range(600):
        for entry in pathlib.Path("/proc").iterdir():
            if not entry.name.isdigit():
                continue
            try:
                stat = (entry / "stat").read_text()
                cmd = (entry / "cmdline").read_bytes().replace(b"\0", b" ").decode(errors="replace")
            except OSError:
                continue
            ppid = int(stat.rsplit(")", 1)[1].split()[1])
            if ppid == app_pid and "onpu.worker" in cmd:
                return int(entry.name)
        time.sleep(0.5)
    raise RuntimeError("onpu.worker process not found")


def ioctl_snapshot(pid: int, path: pathlib.Path) -> dict:
    path.unlink(missing_ok=True)
    os.kill(pid, signal.SIGUSR2)
    for _ in range(400):
        if path.exists():
            try:
                return json.loads(path.read_text())
            except json.JSONDecodeError:
                pass
        time.sleep(0.01)
    raise RuntimeError("ioctl probe snapshot did not appear")


def submit_timing(samples: list[list[int]]) -> tuple[dict, list[int]]:
    """Return interval totals and per-gap ns. Four-field receipts have only driver-based proxies."""
    widths = {len(s) for s in samples}
    if widths not in ({4}, {6}):
        raise ValueError(f"expected nonempty, uniformly four- or six-field submit samples; got {sorted(widths)}")
    measured = widths == {6}
    elapsed = [s[4 if measured else 1] for s in samples]
    gaps_ns = [b[0] - a[0] - ns for a, b, ns in zip(samples, samples[1:], elapsed)]
    if measured and (min(elapsed) < 0 or min(gaps_ns, default=0) < 0):
        raise ValueError("negative or overlapping ioctl intervals are not a serial submit trace")
    entry_span = samples[-1][0] - samples[0][0]
    span = (entry_span + elapsed[-1]) / 1e6
    gaps = sum(gaps_ns) / 1e6
    return {"submits": len(samples), "hw_ms": sum(s[1] for s in samples) / 1e6,
            "failed_submits": sum(s[5] != 0 for s in samples) if measured else None,
            "ioctl_wall_ms": sum(elapsed) / 1e6 if measured else None,
            "entry_to_entry_ms": entry_span / 1e6,
            "entry_to_return_ms": span if measured else None,
            "inter_submit_gap_ms": gaps if measured else None,
            "driver_span_proxy_ms": None if measured else span,
            "driver_gap_proxy_ms": None if measured else gaps}, gaps_ns


def ioctl_hist(samples: list[list[int]]) -> dict:
    hist: dict[str, list[float]] = {}
    for _, hw, tasks, *_ in samples:
        key = f"{tasks}tasks/{hw // 100000}00us"
        slot = hist.setdefault(key, [0, 0.0])
        slot[0] += 1
        slot[1] += hw / 1e6
    return {k: [v[0], round(v[1], 2)] for k, v in sorted(hist.items(), key=lambda kv: -kv[1][1])[:14]}


def first_token_timing(metrics: dict, max_tokens: int, samples: list[list[int]]) -> dict:
    expected = PREFILL_SUBMITS + (max_tokens - 1) * DECODE_SUBMITS
    assert metrics["prompt_tokens"] == TARGET_PROMPT and metrics["cached_tokens"] == 0, "wrong prompt geometry"
    assert metrics["completion_tokens"] == max_tokens, f"expected {max_tokens} output tokens"
    assert len(samples) == metrics["npu_submissions"] == expected, (
        f"expected {expected} submits, got {len(samples)} samples and {metrics['npu_submissions']} reported")
    timing, _ = submit_timing(samples[:PREFILL_SUBMITS])
    ttft = metrics["ttft_ms"]
    return {**timing, "ttft_ms": ttft,
            "ttft_minus_ioctl_wall_ms": None if timing["ioctl_wall_ms"] is None else ttft - timing["ioctl_wall_ms"],
            "ttft_outside_submit_span_ms": None if timing["entry_to_return_ms"] is None else ttft - timing["entry_to_return_ms"],
            "ttft_outside_driver_span_proxy_ms": None if timing["driver_span_proxy_ms"] is None
            else ttft - timing["driver_span_proxy_ms"]}


def decomposition(one: dict, two: dict, two_samples: list[list[int]]) -> dict:
    prefill = one["first_token"]
    decode, _ = submit_timing(two_samples[prefill["submits"]:])
    return {"submits_one_token_req": prefill["submits"], "submits_two_token_req": two["ioctl"]["submits"],
            "submits_decode_per_token": decode["submits"], "submits_prefill": prefill["submits"],
            "hw_one_token_req_ms": prefill["hw_ms"], "hw_decode_per_token_ms": decode["hw_ms"],
            "hw_prefill_ms": prefill["hw_ms"], "ttft_one_token_ms": prefill["ttft_ms"],
            "ioctl_wall_prefill_ms": prefill["ioctl_wall_ms"], "ioctl_wall_decode_per_token_ms": decode["ioctl_wall_ms"]}


def idle(timeout=300):
    deadline = time.monotonic() + timeout
    while True:
        row = req("/api/status")["runtime"]["sessions"][0]
        if row["state"] == "ready" and not row.get("active_request"):
            return row
        if time.monotonic() > deadline:
            raise TimeoutError("session never idle")
        time.sleep(0.05)


def wait_ready(base_limit=1800):
    deadline = time.monotonic() + base_limit
    while time.monotonic() < deadline:
        rows = req("/api/status")["runtime"]["sessions"]
        if rows and rows[0]["state"] == "ready":
            return rows[0]
        if rows and rows[0]["state"] == "error":
            raise RuntimeError(rows[0])
        time.sleep(2)
    raise TimeoutError("load timeout")


def main(out_dir: pathlib.Path | None = None) -> int:
    out = HERE if out_dir is None else out_dir.resolve()
    if out_dir is not None:
        out.mkdir(parents=True, exist_ok=False)
    raw_path, calls_out = out / "report.json", out / "calls.jsonl"
    probe_out, ioctl_out = out / "probe.json", out / "ioctl.json"
    raw: dict = {"complete": False, "checkpoint_sha256": sha256_file(CK), "trials": [],
                 "ioctl_probe_sha256": sha256_file(str(IOCTL_SO)), "replay_profile": PROFILE}
    assert raw["checkpoint_sha256"] == CK_SHA, raw["checkpoint_sha256"]
    raw["start_temp_c"] = temp()
    raw["clocks_before"] = clocks()

    # REF_DUMP_C names a directory for the reference's own emitted C (`ref_gemma_probe/c_dump`).
    # It has to precede the app's paths so its `sitecustomize` runs in the worker.
    dump_c = os.environ.get("REF_DUMP_C")
    # An extra preload is merged rather than replaced: the exec-env shim has to be in the app to
    # rewrite the worker's PYTHONPATH, and the ioctl probe has to stay for the submit trace.
    preload = [p for p in (os.environ.get("REF_PRELOAD_EXTRA"), str(IOCTL_SO)) if p]
    env = {**os.environ, "PYTHONPATH": f"{PROBE}:{R}:{A}", "PYTHONUNBUFFERED": "1", "PYTHONDONTWRITEBYTECODE": "1",
           "ELAPSE_OUT": str(probe_out), "PROBE_LOG": "1", "PROBE_C_OUT": dump_c or "",
           "LD_PRELOAD": ":".join(preload), "PROBE_IOCTL_OUT": str(ioctl_out)}
    if PROFILE:
        # ONPU_REPLAY_PROFILE only adds per-call timestamps around the same replay; the
        # labels are the kernel names, i.e. the task geometry. Never quote a rate from it.
        calls_out.unlink(missing_ok=True)
        env["ONPU_REPLAY_PROFILE"] = "1"
        env["ONPU_REPLAY_CALLS_OUT"] = str(calls_out)
    else:
        env.pop("ONPU_REPLAY_PROFILE", None)
    with (out / "api.log").open("w") as api_log:
        child = subprocess.Popen(
            ["taskset", "-c", "0-7", str(A / ".venv/bin/python"), "-m", "onpu", "--host", "127.0.0.1",
             "--port", str(PORT), "--backend", str(R), "--data-dir", str(out / "data")],
            cwd=str(A), env=env, stdout=api_log, stderr=subprocess.STDOUT)
    try:
        deadline = time.monotonic() + 180
        while True:
            try:
                st = req("/api/status", timeout=3)
                if all(st["profiles"][p].get("available") is not None for p in ("CPU", "CL", "ROCKCHIP")):
                    break
            except (OSError, RuntimeError, KeyError):
                pass
            assert child.poll() is None, "server died"
            assert time.monotonic() < deadline, "server did not come up"
            time.sleep(0.5)

        model = req("/api/models/import", {"path": CK})
        mid = model["id"]
        req(f"/api/models/{mid}/load", {"profile": "ROCKCHIP", "context": 512, "realize": True,
                                        "npu_prefill": "auto", "npu_decode": "auto", "vision_gpu": True})
        row = wait_ready()
        raw["placement"] = row.get("placement")
        raw["load_temp_c"] = temp()
        worker_pid = find_worker(child.pid)
        raw["worker_pid"] = worker_pid

        prefill_geometry: list[list[int]] = []
        decode_geometry: list[list[int]] = []

        def chat(max_tokens: int, tag: str) -> tuple[dict, list[list[int]]]:
            before = (idle().get("last_metrics") or {}).get("id")
            s0 = snapshot(child.pid, probe_out)
            i0 = ioctl_snapshot(worker_pid, ioctl_out)
            start_temp = temp()
            t0 = time.perf_counter()
            resp = req("/v1/chat/completions", {
                "model": mid,
                "messages": [{"role": "user", "content": PROMPT128}],
                "max_tokens": max_tokens, "temperature": 0, "speculation": "off",
                "cache_prompt": False, "stream": False, "enable_thinking": False})
            wall = time.perf_counter() - t0
            s1 = snapshot(child.pid, probe_out)
            i1 = ioctl_snapshot(worker_pid, ioctl_out)
            last_entry = i0["samples"][-1][0]
            samples = [s for s in i1["samples"] if s[0] > last_entry]
            (out / f"samples-{tag}.json").write_text(json.dumps(samples))
            m = idle()["last_metrics"]
            assert m["id"] != before, "metrics did not advance"
            timing, _ = submit_timing(samples)
            assert not timing["failed_submits"], f"{timing['failed_submits']} failed submit ioctls in {tag}"
            first = first_token_timing(m, max_tokens, samples)
            if prefill_geometry:
                assert [s[2:4] for s in samples[:PREFILL_SUBMITS]] == prefill_geometry, f"{tag}: prefill geometry mismatch"
            if decode_geometry:
                first_decode = samples[PREFILL_SUBMITS:PREFILL_SUBMITS + DECODE_SUBMITS]
                assert [s[2:4] for s in first_decode] == decode_geometry, f"{tag}: first decode step geometry mismatch"
            rec = {"tag": tag, "max_tokens": max_tokens, "wall_s": wall,
                   "temp_before_c": start_temp, "metrics": m,
                   "probe": delta(s0, s1),
                   "first_token": first,
                   "ioctl": {**timing, "sync_ms": (i1["sync_ns"] - i0["sync_ns"]) / 1e6, "hist": ioctl_hist(samples)},
                   "usage": resp.get("usage"),
                   "text": (resp.get("choices") or [{}])[0].get("message", {}).get("content", "")[:80]}
            raw["trials"].append(rec)
            raw_path.write_text(json.dumps(raw, indent=2) + "\n")
            return rec, samples

        r1, one = chat(1, "prefill+1")
        prefill_geometry = [s[2:4] for s in one]
        r2, two = chat(2, "prefill+2")
        decode_geometry = [s[2:4] for s in two[PREFILL_SUBMITS:]]
        raw["decomposition"] = decomposition(r1, r2, two)
        if PROFILE:
            raw["complete"] = True
            raw["calls_out"] = str(calls_out)
            raw_path.write_text(json.dumps(raw, indent=2) + "\n")
            print(json.dumps({"profile_only": True, "calls_out": str(calls_out)}, indent=2))
            return 0
        for i in range(2):
            chat(64, f"warmup-{i}")
        for i in range(3):
            chat(64, f"measured-{i}")

        meas = [t for t in raw["trials"] if t["tag"].startswith("measured")]
        raw["summary"] = {
            "ttft_ms": [round(t["metrics"]["ttft_ms"], 2) for t in meas],
            "ttft_ms_median": round(statistics.median(t["metrics"]["ttft_ms"] for t in meas), 2),
            "decode_tps_median": round(statistics.median(t["metrics"]["decode_tps"] for t in meas), 4),
            "npu_submissions": sorted({t["metrics"]["npu_submissions"] for t in meas}),
            "ioctl_hw_ms_median": round(statistics.median(t["ioctl"]["hw_ms"] for t in meas), 2),
            "ioctl_submits": sorted({t["ioctl"]["submits"] for t in meas}),
            "ioctl_sync_ms_median": round(statistics.median(t["ioctl"]["sync_ms"] for t in meas), 2),
        }
        raw["temp_end_c"] = temp()
        raw["clocks_after"] = clocks()
        raw["complete"] = True
        raw_path.write_text(json.dumps(raw, indent=2) + "\n")
        print(json.dumps(raw["summary"], indent=2))
        print(json.dumps(raw["decomposition"], indent=2))
        return 0
    except BaseException as e:  # noqa: BLE001
        raw["error"] = {"type": type(e).__name__, "message": str(e)}
        raw_path.write_text(json.dumps(raw, indent=2) + "\n")
        raise
    finally:
        child.send_signal(signal.SIGTERM)
        try:
            child.wait(timeout=30)
        except subprocess.TimeoutExpired:
            child.kill()
            child.wait()


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("--out-dir", type=pathlib.Path, help="new directory for all run artifacts")
    sys.exit(main(parser.parse_args().out_dir))
