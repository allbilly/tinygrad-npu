"""Run the reference worker with its recipe and dump the native replay's per-call labels.

Unlike `run_ref.py`, this does NOT set any ONPU_* recipe override: the worker looks the recipe up
by checkpoint checksum itself (`onpu.rockchip_options`), so this is the configuration the app ran
when it measured 405-445 ms. The only additions are the probe on PYTHONPATH and LABELS_OUT.

The prompt is built through the checkpoint's tokenizer to exactly 128 tokens, cache disabled, so
the replay is the 128-row prefill.
"""
from __future__ import annotations

import json
import os
import pathlib
import signal
import subprocess
import sys
import time

A = pathlib.Path("/home/orangepi/oNPU")
R = pathlib.Path("/home/orangepi/tinygrad")
PROBE = pathlib.Path("/home/orangepi/pr/tinygrad/extra/rockchip/ref_gemma_probe/labels_sitecustomize")
HERE = pathlib.Path(__file__).resolve().parent
CK = "/home/orangepi/vlm-bench/baseline-20261021/checkpoints/Gemma4-E2B/google_gemma-4-E2B-it-Q8_0.gguf"
LABELS = HERE / "labels.json"
ERR = (HERE / "worker.err").open("w")


def prompt_128() -> str:
    # The exact prompt the row's own live run sent (provenance.prompt of onpu-gemma4-live), which
    # the reference tokenizer maps to 128 tokens. Re-deriving it from text produced 50 tokens once
    # and invalidated a measurement (M519), so the fixture is a file.
    text = (HERE / "prompt128.txt").read_text()
    assert len(text) == 470, len(text)
    return text


def main() -> int:
    text = prompt_128()
    env = {**os.environ,
           "PYTHONPATH": f"{PROBE}:{R}:{A}",
           "ONPU_PROFILE": "ROCKCHIP", "ONPU_NPU_PREFILL": "auto", "ONPU_NPU_DECODE": "on",
           "ONPU_VISION_GPU": "0", "DEV": "CPU", "HALF": "1", "REALIZE": "1", "DEBUG": "0",
           "LABELS_OUT": str(LABELS), "PROBE_LOG": "1", "ONPU_REPLAY_PROFILE": "1"}
    LABELS.unlink(missing_ok=True)
    for stale in HERE.glob("labels.json.*"):
        stale.unlink()
    proc = subprocess.Popen(
        [str(R / ".venv/bin/python"), "-m", "onpu.worker", "--model", CK, "--context", "512",
         "--realize", "1", "--speculation", "off", "--draft-path", ""],
        cwd=str(R), env=env, stdin=subprocess.PIPE, stdout=subprocess.PIPE, stderr=ERR, text=True, bufsize=1)
    started = time.perf_counter()
    sent = 0
    try:
        for line in proc.stdout:
            if time.perf_counter() - started > 1800:
                print("timeout", flush=True)
                return 1
            try:
                event = json.loads(line)
            except json.JSONDecodeError:
                continue
            if event.get("event") == "ready" and sent == 0:
                print(f"ready after {time.perf_counter()-started:.0f}s", flush=True)
                body = {"model": pathlib.Path(CK).stem,
                        "messages": [{"role": "user", "content": text}], "max_tokens": 2,
                        "temperature": 0.0, "cache_prompt": False}
                proc.stdin.write(json.dumps({"op": "generate", "id": "t0", "body": body}) + "\n")
                proc.stdin.flush()
                sent = 1
            elif event.get("event") == "error":
                print("error:", event.get("message"), flush=True)
                return 1
            elif "ttft_ms" in (event.get("metrics") or {}):
                m = event["metrics"]
                print(f"ttft {m['ttft_ms']:.2f} prompt {m.get('prompt_tokens')} submits {m.get('npu_submissions')}", flush=True)
                if sent == 1:
                    body = {"model": pathlib.Path(CK).stem,
                            "messages": [{"role": "user", "content": text}], "max_tokens": 2,
                            "temperature": 0.0, "cache_prompt": False}
                    proc.stdin.write(json.dumps({"op": "generate", "id": "t1", "body": body}) + "\n")
                    proc.stdin.flush()
                    sent = 2
                else:
                    break
        time.sleep(0.5)
        proc.send_signal(signal.SIGTERM)
        try:
            proc.wait(timeout=60)
        except subprocess.TimeoutExpired:
            proc.kill()
            proc.wait()
        merged = {"replays": [], "exec_kernels": {}, "profile": {}}
        for path in sorted(HERE.glob("labels.json.*")):
            part = json.loads(path.read_text())
            merged["replays"] += part.get("replays", [])
            for k, v in part.get("exec_kernels", {}).items():
                merged["exec_kernels"][k] = merged["exec_kernels"].get(k, 0) + v
            for k, v in part.get("profile", {}).items():
                slot = merged["profile"].setdefault(k, [0, 0])
                slot[0] += v[0]
                slot[1] += v[1]
        LABELS.write_text(json.dumps(merged, indent=1))
        d = merged
        print(f"replays {len(d['replays'])}, exec kernels {len(d['exec_kernels'])}, profile labels {len(d['profile'])}")
        top = sorted(d["profile"].items(), key=lambda kv: -kv[1][1])[:14]
        for label, (n, ns) in top:
            print(f"   {n:6}  {ns/1e6:9.2f} ms  {label}")
        for i, rep in enumerate(d["replays"][:4]):
            print(f"--- replay {i}: calls {rep['calls']} submits {rep['submits']} labels {len(rep['labels'])}")
            for label in rep["labels"][:12]:
                print("   ", label)
        return 0
    finally:
        proc.send_signal(signal.SIGTERM)
        try:
            proc.wait(timeout=20)
        except subprocess.TimeoutExpired:
            proc.kill()
            proc.wait()


if __name__ == "__main__":
    sys.exit(main())
