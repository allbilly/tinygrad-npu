#!/usr/bin/env python3
"""Diff a fresh 12-row sweep against the rows `pinned_table.py` treats as each model's baseline.

`pinned_table.py` prints absolute values against the published columns. This answers the other
question: did a change to the tree move any row. Baselines come from the same map, so a row compares
against the same artefact the table quotes, and a row whose baseline is missing is reported, not
silently skipped.

  .venv/bin/python extra/rockchip/compare_regress.py [--prefix regress] [--prefill-tol 2.0] [--decode-tol 2.0]
"""
from __future__ import annotations

import json
import pathlib
import sys

ROOT = pathlib.Path(__file__).resolve().parents[2] / "docs/rknpu/results"

#: Same baseline map as `pinned_table.py`; keep the two in step or the comparison drifts from the table.
BASELINE = {
  "deepseekocr-3b": "dsocr-split-clean2",
  "phi3-38b": "cert-wdma-phi3",
  "qwen3-06b": "qwen3-06b-rmsbaked-cert",
  "qwen2-05b": "qwen2-05b-attnhoist3-replay",
  "tinyllama": "tinyllama-attn-arms",
  "gemma4-e2b": "gemma4-pv8",
  "qwen25-15b": "qwen25-15b-clean",
  "qwen3-vl-2b": "qwen3vl-2b-f16",
}
MODELS = ("qwen35-4b", "qwen35-08b", "qwen35-2b", "qwen25-15b", "gemma2-2b", "phi3-38b",
          "qwen3-vl-2b", "qwen3-06b", "qwen2-05b", "tinyllama", "gemma4-e2b", "deepseekocr-3b")


def median(xs: list[float]) -> float:
  s = sorted(xs)
  return s[len(s) // 2]


def load(name: str) -> dict | None:
  f = ROOT / name / "report.json"
  return json.loads(f.read_text()) if f.exists() else None


def main() -> int:
  argv = sys.argv[1:]
  prefix = "regress"
  ptol = dtol = 2.0
  for i, a in enumerate(argv):
    if a == "--prefix":
      prefix = argv[i + 1]
    elif a == "--prefill-tol":
      ptol = float(argv[i + 1])
    elif a == "--decode-tol":
      dtol = float(argv[i + 1])

  print(f"{'model':17}{'base pre':>9}{'new pre':>9}{'delta':>8}{'base dec':>9}{'new dec':>9}"
        f"{'delta':>8}  {'base band':>10}{'new band':>10}  verdict")
  regressed, missing, rows = [], [], 0
  for name in MODELS:
    base = load(BASELINE.get(name, f"pinned-{name}"))
    new = load(f"{prefix}-{name}")
    if base is None:
      missing.append(f"{name}: no baseline"); continue
    if new is None:
      missing.append(f"{name}: no {prefix} row"); continue
    if len(new.get("ttft_ms", [])) < 3:
      missing.append(f"{name}: {len(new.get('ttft_ms', []))} trials"); continue
    rows += 1
    bp, np_ = median(base["ttft_ms"]), median(new["ttft_ms"])
    bd, nd = median(base["decode_tokens_per_second"]), median(new["decode_tokens_per_second"])
    dp, dd = 100 * (np_ / bp - 1), 100 * (nd / bd - 1)
    bband = "%d-%dC" % (min(base["trial_temperature_c"]["start"]), max(base["trial_temperature_c"]["start"])) \
      if base.get("trial_temperature_c") else "?"
    nband = "%d-%dC" % (min(new["trial_temperature_c"]["start"]), max(new["trial_temperature_c"]["start"])) \
      if new.get("trial_temperature_c") else "?"
    spread = 100 * (max(new["ttft_ms"]) / min(new["ttft_ms"]) - 1)
    bad = []
    if dp > ptol:
      bad.append(f"prefill +{dp:.1f}%")
    if dd < -dtol:
      bad.append(f"decode {dd:.1f}%")
    if spread > 20:
      bad.append(f"spread {spread:.0f}%")
    verdict = ", ".join(bad) if bad else "ok"
    if bad:
      regressed.append(f"{name}: {verdict}")
    print(f"{name:17}{bp:9.1f}{np_:9.1f}{dp:+7.1f}%{bd:9.2f}{nd:9.2f}{dd:+7.1f}%"
          f"{bband:>10}{nband:>10}  {verdict}")
  print(f"\nrows compared {rows}/12")
  if missing:
    print("not compared: " + "; ".join(missing))
  if regressed:
    print("REGRESSIONS: " + "; ".join(regressed))
  return 0 if not regressed and not missing else 1


if __name__ == "__main__":
  raise SystemExit(main())
