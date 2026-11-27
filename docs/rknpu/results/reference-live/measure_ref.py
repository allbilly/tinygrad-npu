#!/usr/bin/env python3
"""Measure a model in the *live* oNPU server with the protocol its published rows used.

The published table came from a staged probe that no longer exists; the server that produced it does.
This drives it directly: 128-token prompt, 64 new tokens, `temperature 0`, `cache_prompt false`
(with caching on, later trials measure a cached prefix and TTFT collapses - that is not a prefill),
warm-ups then measured trials, reading the server's own `last_metrics` (`ttft_ms`, `decode_tps`).

  # server: cd ~/oNPU && .venv/bin/python -m onpu --backend ~/tinygrad --data-dir ~/oNPU/.data
  python docs/rknpu/results/reference-live/measure_ref.py <model-key> [prompt_tokens] [warmups] [runs]

Model keys come from `curl -s 127.0.0.1:8080/v1/models`; a GGUF is registered with
`POST /api/models/import {"path": ...}` and loaded with
`POST /api/models/<key>/load {"profile":"ROCKCHIP","context":512,"npu_prefill":"auto","npu_decode":"auto"}`.
"""
from __future__ import annotations

import json, statistics as st, sys, urllib.request

BASE = "http://127.0.0.1:8080"
KEY = sys.argv[1]
WANT = int(sys.argv[2]) if len(sys.argv) > 2 else 128
WARM = int(sys.argv[3]) if len(sys.argv) > 3 else 3
RUNS = int(sys.argv[4]) if len(sys.argv) > 4 else 10

S = "The history of the printing press begins with movable type in East Asia."


def post(path: str, body: dict, timeout: float = 240) -> dict:
  req = urllib.request.Request(BASE + path, data=json.dumps(body).encode(),
                               headers={"content-type": "application/json"})
  return json.load(urllib.request.urlopen(req, timeout=timeout))


def runtime() -> dict:
  return json.load(urllib.request.urlopen(BASE + "/api/status", timeout=10))["runtime"]


def ask(text: str, nt: int) -> tuple[int, dict]:
  d = post("/v1/chat/completions", {"model": KEY, "messages": [{"role": "user", "content": text}],
                                    "max_tokens": nt, "temperature": 0.0, "cache_prompt": False})
  return d["usage"]["prompt_tokens"], runtime().get("last_metrics") or {}


def main() -> int:
  name = runtime().get("model_name")
  if name is None: raise SystemExit("no model loaded in the server")
  best = None
  for reps in range(6, 14):
    for trim in (0, 1, 2, 3, 4):
      words = (S * reps).split()
      text = " ".join(words[:len(words) - trim])
      n, _ = ask(text, 1)
      if best is None or abs(n - WANT) < abs(best[0] - WANT): best = (n, text)
      if n == WANT: break
    if best[0] == WANT: break
  n, text = best
  print(f"model {name}: calibrated prompt {n} tokens (target {WANT})", flush=True)
  for _ in range(WARM): ask(text, 64)
  ttft, dec = [], []
  for i in range(RUNS):
    _, m = ask(text, 64)
    ttft.append(m["ttft_ms"]); dec.append(m["decode_tps"])
    print(f"  trial {i+1}: ttft {m['ttft_ms']:.2f} ms  decode {m['decode_tps']:.3f} tok/s  "
          f"npu_submits {m.get('npu_submissions')}", flush=True)
  print(f"MEDIAN ttft {st.median(ttft):.2f} ms  decode {st.median(dec):.3f} tok/s "
        f"(spread ttft {min(ttft):.1f}-{max(ttft):.1f}, decode {min(dec):.2f}-{max(dec):.2f})")
  return 0


if __name__ == "__main__":
  sys.exit(main())
