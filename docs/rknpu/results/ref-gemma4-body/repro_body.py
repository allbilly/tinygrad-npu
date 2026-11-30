"""Reference gemma4-e2b, same board, with its recipe: where does its prefill time sit?

Runs `python -m onpu` on the archive backend (`--backend ~/tinygrad`, read-only) with the
reference's own checksum-selected recipe applied by the app, loads the gemma4 checkpoint on
ROCKCHIP at context 512, and sends 128-uncached-token requests:

  max_tokens=1  -> prefill + one decode token
  max_tokens=2  -> prefill + two decode tokens   => submissions(2)-submissions(1) = decode/token
  max_tokens=64 -> the published workload, for TTFT and decode rate

Each request is bracketed by a SIGUSR1 snapshot of the probe (`ref_gemma_probe/sitecustomize.py`),
which accumulates the driver's own `hw_elapse_time` per submit. That gives, per request,
**NPU-busy ns** and **submit count** from the reference itself, to compare against our
`prefill_npu_ms` / prefill submits at the same geometry.

The checkpoint sha256 is asserted against ours before the run, so a pass cannot be an
artefact of a different file.
"""
from __future__ import annotations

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
CALLS_OUT = HERE / "calls.jsonl"
PROMPT128 = (HERE / "prompt128.txt").read_text()
TARGET_PROMPT = 128
PROBE_OUT = HERE / "probe.json"
IOCTL_OUT = HERE / "ioctl.json"
IOCTL_SO = pathlib.Path("/home/orangepi/pr/tinygrad/extra/rockchip/ref_gemma_probe/ioctl_probe.so")
RAW = HERE / "report.json"
APILOG = (HERE / "api.log").open("w")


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


def snapshot(pid: int) -> dict:
    PROBE_OUT.unlink(missing_ok=True)
    os.kill(pid, signal.SIGUSR1)
    for _ in range(200):
        if PROBE_OUT.exists():
            try:
                return json.loads(PROBE_OUT.read_text())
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


def ioctl_snapshot(pid: int) -> dict:
    IOCTL_OUT.unlink(missing_ok=True)
    os.kill(pid, signal.SIGUSR2)
    for _ in range(400):
        if IOCTL_OUT.exists():
            try:
                return json.loads(IOCTL_OUT.read_text())
            except json.JSONDecodeError:
                pass
        time.sleep(0.01)
    raise RuntimeError("ioctl probe snapshot did not appear")


def ioctl_summary(d: dict, since_ts: int | None = None) -> dict:
    samples = d.get("samples") or []
    if since_ts is not None:
        # Only this request's submits: the dump is cumulative over the process, and the
        # reference warms a cached prefix at load, so a raw total is not a request.
        samples = [s for s in samples if s[0] > since_ts]
    hist: dict[str, list[float]] = {}
    for ts, hw, tasks, cores in samples:
        key = f"{tasks}tasks/{hw // 100000}00us"
        slot = hist.setdefault(key, [0, 0.0])
        slot[0] += 1
        slot[1] += hw / 1e6
    return {"n": len(samples), "hw_ms": sum(sample[1] for sample in samples) / 1e6,
            "first_ts_ns": samples[0][0] if samples else None,
            "last_ts_ns": samples[-1][0] if samples else None,
            "syncs": d.get("syncs", 0), "sync_ms": d.get("sync_ns", 0) / 1e6,
            "hist": {k: [v[0], round(v[1], 2)] for k, v in sorted(hist.items(), key=lambda kv: -kv[1][1])[:14]}}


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


def main() -> int:
    raw: dict = {"complete": False, "checkpoint_sha256": sha256_file(CK), "trials": []}
    assert raw["checkpoint_sha256"] == CK_SHA, raw["checkpoint_sha256"]
    raw["start_temp_c"] = temp()
    raw["clocks_before"] = clocks()

    env = {**os.environ, "PYTHONPATH": f"{PROBE}:{R}:{A}", "PYTHONUNBUFFERED": "1",
           "ELAPSE_OUT": str(PROBE_OUT), "PROBE_LOG": "1",
           "LD_PRELOAD": str(IOCTL_SO), "PROBE_IOCTL_OUT": str(IOCTL_OUT)}
    if PROFILE:
        # ONPU_REPLAY_PROFILE only adds per-call timestamps around the same replay; the
        # labels are the kernel names, i.e. the task geometry. Never quote a rate from it.
        CALLS_OUT.unlink(missing_ok=True)
        env["ONPU_REPLAY_PROFILE"] = "1"
        env["ONPU_REPLAY_CALLS_OUT"] = str(CALLS_OUT)
    child = subprocess.Popen(
        ["taskset", "-c", "0-7", str(A / ".venv/bin/python"), "-m", "onpu", "--host", "127.0.0.1",
         "--port", str(PORT), "--backend", str(R), "--data-dir", str(HERE / "data")],
        cwd=str(A), env=env, stdout=APILOG, stderr=subprocess.STDOUT)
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

        def chat(max_tokens: int, tag: str) -> dict:
            before = (idle().get("last_metrics") or {}).get("id")
            s0 = snapshot(child.pid)
            i0 = ioctl_summary(ioctl_snapshot(worker_pid))
            t0 = time.perf_counter()
            resp = req("/v1/chat/completions", {
                "model": mid,
                "messages": [{"role": "user", "content": PROMPT128}],
                "max_tokens": max_tokens, "temperature": 0, "speculation": "off",
                "cache_prompt": False, "stream": False, "enable_thinking": False})
            wall = time.perf_counter() - t0
            s1 = snapshot(child.pid)
            dump = ioctl_snapshot(worker_pid)
            if i0["last_ts_ns"]:
                # Keep this request's raw submits with timestamps: paired with the label order from
                # NativeReplay.labels, the gap before each submit is the host work of the kernels
                # between them, i.e. the reference's host split by class.
                (HERE / f"samples-{tag}.json").write_text(json.dumps(
                    [s for s in (dump.get("samples") or []) if s[0] > i0["last_ts_ns"]]))
            i1 = ioctl_summary(dump, since_ts=i0["last_ts_ns"])
            m = idle()["last_metrics"]
            assert m["id"] != before, "metrics did not advance"
            # Fail closed: a shorter prompt changes the row geometry, so a submit count from it
            # is not the row (measured once already: a 50-token prompt read 102 prefill submits).
            assert m["prompt_tokens"] == TARGET_PROMPT, f"prompt {m['prompt_tokens']} != {TARGET_PROMPT}"
            assert m["cached_tokens"] == 0, f"cached {m['cached_tokens']}"
            rec = {"tag": tag, "max_tokens": max_tokens, "wall_s": wall,
                   "temp_before_c": temp(), "metrics": m,
                   "probe": delta(s0, s1),
                   "ioctl": {"submits": i1["n"], "hw_ms": round(i1["hw_ms"], 2),
                             "span_ms": (round((i1["last_ts_ns"] - i0["last_ts_ns"]) / 1e6, 2)
                                         if i0["last_ts_ns"] and i1["last_ts_ns"] else None),
                             "sync_ms": round(i1["sync_ms"] - i0["sync_ms"], 2),
                             "hist": i1["hist"]},
                   "usage": resp.get("usage"),
                   "text": (resp.get("choices") or [{}])[0].get("message", {}).get("content", "")[:80]}
            raw["trials"].append(rec)
            RAW.write_text(json.dumps(raw, indent=2) + "\n")
            return rec

        # prefill-only decomposition: 1 token, then 2, then the published workload.
        # submissions/prefill = submissions(1 token) - one decode token's worth, where one
        # decode token is exactly submissions(2 tokens) - submissions(1 token).
        r1 = chat(1, "prefill+1")
        r2 = chat(2, "prefill+2")
        a, b = r1["ioctl"], r2["ioctl"]
        dec_sub, dec_hw = b["submits"] - a["submits"], b["hw_ms"] - a["hw_ms"]
        raw["decomposition"] = {
            "submits_one_token_req": a["submits"],
            "submits_two_token_req": b["submits"],
            "submits_decode_per_token": dec_sub,
            "submits_prefill": a["submits"] - dec_sub,
            "hw_one_token_req_ms": a["hw_ms"],
            "hw_decode_per_token_ms": round(dec_hw, 2),
            "hw_prefill_ms": round(a["hw_ms"] - dec_hw, 2),
            "ttft_one_token_ms": round(r1["metrics"]["ttft_ms"], 2),
        }
        if PROFILE:
            raw["complete"] = True
            raw["calls_out"] = str(CALLS_OUT)
            RAW.write_text(json.dumps(raw, indent=2) + "\n")
            print(json.dumps({"profile_only": True, "calls_out": str(CALLS_OUT)}, indent=2))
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
        RAW.write_text(json.dumps(raw, indent=2) + "\n")
        print(json.dumps(raw["summary"], indent=2))
        print(json.dumps(raw["decomposition"], indent=2))
        return 0
    except BaseException as e:  # noqa: BLE001
        raw["error"] = {"type": type(e).__name__, "message": str(e)}
        RAW.write_text(json.dumps(raw, indent=2) + "\n")
        raise
    finally:
        child.send_signal(signal.SIGTERM)
        try:
            child.wait(timeout=30)
        except subprocess.TimeoutExpired:
            child.kill()
            child.wait()


if __name__ == "__main__":
    sys.exit(main())
