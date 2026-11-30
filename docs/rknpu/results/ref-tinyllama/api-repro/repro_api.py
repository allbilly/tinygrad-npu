"""Reproduce the published tinyllama cell by its own path: onpu HTTP API on backend ~/tinygrad.

Target cell: **235.18 ms TTFT / 27.04 tok/s decode** (the row `pinned_table.py` uses). Protocol is byte-for-byte
the same as the qwen2-05b reproduction in `ref-qwen2/api-repro/` — 3 warm-ups + 10 measured `/v1/chat/completions`
requests, 128 in / 64 out, temperature 0 — so the two cells are reproduced by the same instrument.

What is already known and why this run matters: `ref-tinyllama/report-3warm.json` is a *reference* run on this
board (pinned clocks, same backend) and reads **median_decode_tps 24.998**, i.e. 7.5% below the published 27.04.
That artifact is the CLI/bench route, not this API route, and for qwen2-05b the CLI route was the wrong one (22.65
against a published 48.78 that the API route reproduced exactly at 48.863). So tinyllama's published cell is not
yet known to be reachable here, and this script is the measurement that decides it.

Our tree currently reads 26.40 — already 5.6% ahead of that CLI reference number, and 2.4% behind the cell.

Clock basis: this board is pinned at DDR 2112 / NPU 1 GHz, which can only make the run faster than a stock-governor
publication; a result well below 27.04 is therefore a configuration difference, not a clock artefact.
"""
import json, os, statistics, subprocess, time, urllib.request, urllib.error
from pathlib import Path

A = Path("/home/orangepi/oNPU")
R = Path("/home/orangepi/tinygrad")
HERE = Path(__file__).resolve().parent
PORT = 8093
CK = "/home/orangepi/vlm-bench/baseline-20261021/tinyllama-1.1b-chat-v1.0.Q8_0.gguf"
CK_SHA = "a4c9bb1dbaa372f6381a035fa5c02ef087aaa1ff1f843a56a22328114f03fc59"
FIXTURE = Path("/home/orangepi/vlm-bench/baseline-20261021/main-task-20261023/staged/"
               "tinyllama-generic-api-v1/tiny-128.json")
OUT = HERE / "report.json"
log = (HERE / "api.log").open("w")
raw = {"complete": False, "trials": [], "source": {"backend": str(R), "fixture": str(FIXTURE), "port": PORT}}

opener = urllib.request.build_opener(urllib.request.ProxyHandler({}))


def req(route, data=None, timeout=900):
  r = urllib.request.Request(f"http://127.0.0.1:{PORT}" + route,
                             data=None if data is None else json.dumps(data).encode(),
                             headers={"Content-Type": "application/json"})
  try:
    with opener.open(r, timeout=timeout) as res:
      return json.load(res)
  except urllib.error.HTTPError as e:
    raise RuntimeError(f"HTTP{e.code} {route}: {e.read().decode()[:400]}") from e


def temp():
  return int(Path("/sys/class/thermal/thermal_zone0/temp").read_text()) / 1000


def save():
  OUT.write_text(json.dumps(raw, indent=2) + "\n")


def wait_cool(limit=58.0, timeout=1800):
  t0 = time.time()
  while temp() > limit:
    if time.time() - t0 > timeout:
      raise TimeoutError(f"board did not cool below {limit}C in {timeout}s")
    time.sleep(15)
  return temp()


def idle(timeout=120):
  deadline = time.monotonic() + timeout
  while True:
    row = req("/api/status")["runtime"]["sessions"][0]
    if row["state"] == "ready" and not row.get("active_request"):
      return row
    if time.monotonic() > deadline:
      raise TimeoutError("session never idle")
    time.sleep(0.05)


child = None
try:
  fx = json.loads(FIXTURE.read_text())
  assert len(fx["input_ids"]) == 128, len(fx["input_ids"])
  assert fx.get("checkpoint_sha256_expected") == CK_SHA, "fixture is for a different checkpoint"
  raw["start_temp_c"] = wait_cool(float(os.environ.get("START_MAX_C", 58.0)))
  env = {**os.environ, "PYTHONPATH": f"{R}:{A}", "PYTHONUNBUFFERED": "1"}
  child = subprocess.Popen(
    ["taskset", "-c", "0-7", str(A / ".venv/bin/python"), "-m", "onpu",
     "--host", "127.0.0.1", "--port", str(PORT), "--backend", str(R),
     "--data-dir", str(HERE / "data")],
    cwd=str(A), env=env, stdout=log, stderr=subprocess.STDOUT)
  deadline = time.monotonic() + 120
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
  raw["registered_model"] = model
  req(f"/api/models/{mid}/load", {"profile": "ROCKCHIP", "context": 512, "realize": True,
                                 "npu_prefill": "auto", "npu_decode": "auto", "vision_gpu": False})
  deadline = time.monotonic() + 1800
  while True:
    rows = req("/api/status")["runtime"]["sessions"]
    assert len(rows) == 1 and rows[0]["model_id"] == mid
    assert rows[0]["state"] != "error", rows[0]
    if rows[0]["state"] == "ready":
      break
    assert time.monotonic() < deadline, "load timeout"
    time.sleep(2)
  raw["placement"] = rows[0].get("placement")
  save()


  def chat(phase):
    before = (idle().get("last_metrics") or {}).get("id")
    body = {"model": mid, "messages": fx["messages"], "max_tokens": 64, "temperature": 0,
            "speculation": "off", "cache_prompt": False, "stream": False, "enable_thinking": False}
    rec = {"phase": phase, "temp_before_c": temp()}
    t0 = time.perf_counter()
    resp = req("/v1/chat/completions", body)
    rec["wall_s"] = time.perf_counter() - t0
    m = idle()["last_metrics"]
    assert m["id"] != before and m["prompt_tokens"] == 128 and m["completion_tokens"] == 64
    rec["metrics"] = m
    rec["temp_after_c"] = temp()
    return rec


  for i in range(3):
    raw["trials"].append(chat(f"warmup-{i}"))
    save()
  for i in range(10):
    time.sleep(0.2)
    raw["trials"].append(chat(f"measured-{i}"))
    save()
  meas = [t for t in raw["trials"] if t["phase"].startswith("measured")]
  raw["summary"] = {
    "measured": len(meas),
    "ttft_ms": statistics.median(t["metrics"]["ttft_ms"] for t in meas),
    "decode_tps": statistics.median(t["metrics"]["decode_tps"] for t in meas),
    "npu_submissions": sorted({t["metrics"]["npu_submissions"] for t in meas}),
    "step_ms_from_total": statistics.median(
      (t["metrics"]["total_seconds"] * 1000 - t["metrics"]["ttft_ms"]) / 64 for t in meas),
    "temp_range_c": [min(t["temp_before_c"] for t in meas), max(t["temp_after_c"] for t in meas)],
  }
  raw["complete"] = True
  save()
  print(json.dumps(raw["summary"], indent=2))
except BaseException as e:
  raw["error"] = {"type": type(e).__name__, "message": str(e)}
  save()
  raise
finally:
  if child:
    child.terminate()
    try:
      child.wait(timeout=25)
    except subprocess.TimeoutExpired:
      child.kill()
      child.wait()
