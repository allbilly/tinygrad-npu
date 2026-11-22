#!/usr/bin/env python3
"""Drive the reference worker directly for a short decode; no server, no archive writes.

Runs `onpu.worker` from the read-only archive with PYTHONPATH + a writable cwd and data dir, applies
the Qwen3.5-4B profile environment from `rockchip_options`, sends one `generate` command, and prints
the `done` metrics (which carry the worker's own decode ms/token).
"""
from __future__ import annotations

import json
import os
import pathlib
import subprocess
import sys

import time

CHECKSUM = "10cc391b403021dd11c614679d2fd92f611c3681d29e29651b717316965d61e1"
MODEL = "/home/orangepi/vlm-bench/baseline-20261021/checkpoints/Qwen3.5-4B/Qwen3.5-4B-Q8_0.gguf"
ARCHIVE = pathlib.Path("/home/orangepi/oNPU")
HERE = pathlib.Path(__file__).resolve().parent
PY = ARCHIVE / ".venv/bin/python"


def profile_env() -> dict:
    sys.path.insert(0, str(ARCHIVE))
    from onpu import rockchip_options
    prof = rockchip_options.text_execution_profile(CHECKSUM, 512, "ROCKCHIP", "on")
    return dict(prof.get("environment", {})), prof


def main() -> int:
    env_extra, prof = profile_env()
    env = dict(os.environ)
    env.update({
        "PYTHONPATH": f"{ARCHIVE}:/home/orangepi/tinygrad",
        "PYTHONDONTWRITEBYTECODE": "1",
        "ONPU_PROFILE": "ROCKCHIP",
        "ONPU_NPU_PREFILL": "on",
        "ONPU_NPU_DECODE": "on",
    })
    env.update(env_extra)
    print("profile keys", sorted(prof)[:8], "| env vars", len(env_extra), flush=True)

    log = open(HERE / "worker.stderr.log", "w")
    proc = subprocess.Popen(
        [str(PY), "-m", "onpu.worker", "--model", MODEL, "--context", "512", "--realize", "1"],
        stdin=subprocess.PIPE, stdout=subprocess.PIPE, stderr=log, text=True, env=env, cwd=HERE)

    prompt = ("Explain, in one short paragraph, why a memory-bound matrix multiplication on a "
              "small NPU is limited by DRAM bandwidth rather than by arithmetic throughput. ") * 3
    cmd = {"op": "generate", "id": "probe", "body": {
        "model": "qwen35-4b", "messages": [{"role": "user", "content": prompt}],
        "max_tokens": 16, "temperature": 0.0, "stream": False, "cache_prompt": False}}
    proc.stdin.write(json.dumps(cmd) + "\n")
    proc.stdin.flush()

    t0 = time.time()
    done = None
    for line in proc.stdout:
        line = line.strip()
        if not line:
            continue
        try:
            ev = json.loads(line)
        except json.JSONDecodeError:
            continue
        if ev.get("event") in ("state", "error", "done"):
            print("EVENT", ev.get("event"), {k: v for k, v in ev.items() if k in ("state", "message", "status")}, flush=True)
        if ev.get("event") == "done":
            done = ev
            break
        if ev.get("event") == "error":
            print("WORKER ERROR", ev.get("message"), flush=True)
            break
    elapsed = time.time() - t0
    proc.stdin.close()
    proc.terminate()
    try:
        proc.wait(timeout=30)
    except subprocess.TimeoutExpired:
        proc.kill()
    if done is None:
        print(f"NO DONE after {elapsed:.1f}s; see {HERE/'worker.stderr.log'}", flush=True)
        return 1
    print(json.dumps({"wall_s": round(elapsed, 1), "metrics": done.get("metrics")}, indent=1), flush=True)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
