#!/usr/bin/env python3
"""Size-aware downloader for the 12-model Q8_0 checkpoint set of the RK3588 gate.

The reference `final3` gate used the Q8_0 files under
`~/vlm-bench/baseline-20261021/checkpoints/<model>/` on the reference board.
This board has a 29 GiB eMMC (9.3 GiB free at the time of writing), while the
full Q8_0 set is roughly 25 GiB, so this script:

  * queries the HuggingFace API for each repo's Q8_0 .gguf files,
  * sums their byte sizes with a HEAD request,
  * downloads smallest-first and skips any model whose files do not fit,
  * resumes partial files with `curl -C -` (the `.part` suffix), and
  * logs the plan and every transfer to stdout (redirect to
    ~/models/download.log when running in the background).

No NPU submit is performed here. Qwen2-0.5B is already local at
~/models/qwen2-05b/qwen2-0_5b-instruct-q8_0.gguf (sha256 834f4115...), so its
matching file is skipped.
"""
from __future__ import annotations

import json
import os
import shutil
import subprocess
import urllib.request

MODELS = [
    ("qwen35-4b", "unsloth/Qwen3.5-4B-GGUF"),
    ("qwen25-15b", "Qwen/Qwen2.5-1.5B-Instruct-GGUF"),
    ("qwen35-2b", "unsloth/Qwen3.5-2B-GGUF"),
    ("qwen35-08b", "unsloth/Qwen3.5-0.8B-GGUF"),
    ("qwen3vl-2b", "Qwen/Qwen3-VL-2B-Instruct-GGUF"),
    ("qwen3-06b", "Qwen/Qwen3-0.6B-GGUF"),
    ("gemma2-2b", "bartowski/gemma-2-2b-it-GGUF"),
    ("tinyllama", "TheBloke/TinyLlama-1.1B-Chat-v1.0-GGUF"),
    ("gemma4-e2b", "bartowski/google_gemma-4-E2B-it-GGUF"),
    ("phi3-38b", "bartowski/Phi-3-mini-4k-instruct-GGUF"),
    ("deepseekocr-3b", "ggml-org/DeepSeek-OCR-GGUF"),
    ("qwen2-05b", "bartowski/Qwen2-0.5B-Instruct-GGUF"),
]
BASE = os.path.abspath(os.environ.get("MODELS_DIR", os.path.expanduser("~/models")))
UA = {"User-Agent": "tinygrad-rk3588-model-fetch/1.0"}
API = "https://huggingface.co/api/models/{}"
RESOLVE = "https://huggingface.co/{}/resolve/main/{}"


def q8_files(repo: str) -> list[str]:
  req = urllib.request.Request(API.format(repo), headers=UA)
  with urllib.request.urlopen(req, timeout=60) as r:
    data = json.load(r)
  return [s["rfilename"] for s in data.get("siblings", [])
          if s["rfilename"].lower().endswith(".gguf") and "q8_0" in s["rfilename"].lower()]


def head_size(url: str) -> int:
  try:
    req = urllib.request.Request(url, method="HEAD", headers=UA)
    with urllib.request.urlopen(req, timeout=60) as r:
      return int(r.headers.get("Content-Length") or 0)
  except Exception:
    return 0


def fetch(url: str, out: str) -> bool:
  if os.path.exists(out) and os.path.getsize(out) > 0:
    return True
  part = out + ".part"
  print(f"[get] {url}", flush=True)
  rc = subprocess.run(["curl", "-fL", "--retry", "3", "--retry-delay", "5", "-C", "-",
                       "-sS", "-o", part, url]).returncode
  if rc != 0:
    print(f"[fail] curl {rc} {url}", flush=True)
    return False
  os.replace(part, out)
  print(f"[done] {out} {os.path.getsize(out)} bytes", flush=True)
  return True


def main() -> None:
  os.makedirs(BASE, exist_ok=True)
  plan = []
  for name, repo in MODELS:
    if name == "qwen2-05b":
      local = os.path.join(BASE, "qwen2-05b", "qwen2-0_5b-instruct-q8_0.gguf")
      state = f"[have] qwen2-05b (local reference {local})" if os.path.exists(local) else "[skip] qwen2-05b: local reference missing"
      print(state, flush=True)
      continue
    try:
      files = q8_files(repo)
    except Exception as exc:
      print(f"[api] {name} {repo}: {exc}", flush=True)
      continue
    if not files:
      print(f"[skip] {name}: no Q8_0 .gguf in {repo}", flush=True)
      continue
    total = sum(head_size(RESOLVE.format(repo, f)) for f in files)
    if not total:
      print(f"[size] {name}: size lookup failed; skipped to protect the disk", flush=True)
      continue
    plan.append((total, name, repo, files))
  plan.sort()
  free = shutil.disk_usage(BASE).free
  print(f"[plan] {len(plan)} repos, {sum(p[0] for p in plan) / 2**30:.1f} GiB Q8_0, "
        f"{free / 2**30:.1f} GiB free under {BASE}", flush=True)
  for total, name, repo, files in plan:
    dirpath = os.path.join(BASE, name)
    os.makedirs(dirpath, exist_ok=True)
    outs = [os.path.join(dirpath, os.path.basename(f)) for f in files]
    if all(os.path.exists(o) and os.path.getsize(o) > 0 for o in outs):
      print(f"[have] {name}", flush=True)
      continue
    free = shutil.disk_usage(BASE).free
    if total and total > free:
      print(f"[space] {name}: {total / 2**30:.1f} GiB needed, {free / 2**30:.1f} GiB free; skipped", flush=True)
      continue
    for f, out in zip(files, outs):
      if not fetch(RESOLVE.format(repo, f), out):
        break
  print("[end]", flush=True)


if __name__ == "__main__":
  main()
