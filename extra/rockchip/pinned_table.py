#!/usr/bin/env python3
"""Build the single pinned 12-row table from the artefacts the pinned runner wrote.

Reads only `docs/rknpu/results/pinned-<model>/report.json` - no number is typed in from memory. The RKLLM
and oNPU columns are their published tables (`~/rkllm/benchmark.md:9-32`, and the oNPU per-model rows used
throughout `supported-models.md`), which are quoted, not reproduced: RKLLM's toolkit is x86_64-only and
there is no `.rkllm` for these models, and oNPU's published prefill has been shown to disagree with its own
engine in both directions.

  .venv/bin/python extra/rockchip/pinned_table.py
"""
from __future__ import annotations

import json
import pathlib
import sys

ROOT = pathlib.Path(__file__).resolve().parents[2] / "docs/rknpu/results"

# name -> (rkllm prefill ms, rkllm decode tok/s, onpu prefill ms, onpu decode tok/s)
REF = {
  "qwen35-4b":        (2068.88,  6.22, 1263.09,  6.48),
  "qwen35-08b":       ( 587.74, 27.05,  427.96, 30.94),
  "qwen35-2b":        ( 776.95, 13.59,  544.88, 14.39),
  "qwen25-15b":       ( 378.31, 16.69,  355.97, 17.42),
  "gemma2-2b":        ( 598.41, 10.37,  543.21, 10.68),
  "phi3-38b":         (1017.28,  7.45,  748.45,  7.68),
  "qwen3-vl-2b":      ( 383.62, 14.98,  361.86, 16.08),
  "qwen3-06b":        ( 199.09, 32.91,  184.83, 40.48),
  "qwen2-05b":        ( 145.90, 41.58,  141.62, 48.78),
  "tinyllama":        ( 243.93, 24.43,  235.18, 27.04),
  "gemma4-e2b":       ( 599.06, 11.12,  479.08, 11.37),
  "deepseekocr-3b":   ( 701.21, 31.60,  617.63, 37.24),
}


def median(xs: list[float]) -> float:
  return sorted(xs)[len(xs) // 2]


def main() -> int:
  print(f"{'model':17}{'pre':>9}{'RKLLM':>9}{'vs R':>7}{'oNPU':>9}{'vs O':>7}"
        f"{'dec':>9}{'RKLLM':>8}{'vs R':>7}{'oNPU':>8}{'vs O':>7}  trials")
  rows = 0
  both_r = both_o = 0
  missing = []
  for name, (rp, rd, op, od) in REF.items():
    f = ROOT / f"pinned-{name}" / "report.json"
    if not f.exists():
      missing.append(name); continue
    d = json.loads(f.read_text())
    pre, dec = median(d["ttft_ms"]), median(d["decode_tokens_per_second"])
    if len(d["ttft_ms"]) != 3:
      missing.append(f"{name}({len(d['ttft_ms'])} trials)"); continue
    rows += 1
    wr = pre < rp and dec > rd
    wo = pre < op and dec > od
    both_r += wr
    both_o += wo
    clk = "pinned" if (d.get("clocks_end") or {}).get("cpu6_governor") == "performance" else "?"
    print(f"{name:17}{pre:9.1f}{rp:9.1f}{100*(pre/rp-1):+6.1f}%{op:9.1f}{100*(pre/op-1):+6.1f}%"
          f"{dec:9.2f}{rd:8.2f}{100*(dec/rd-1):+6.1f}%{od:8.2f}{100*(dec/od-1):+6.1f}%  {len(d['ttft_ms'])}/{clk}")
  print(f"\nrows measured {rows}/12   ahead of RKLLM on both {both_r}/{rows}   ahead of oNPU on both {both_o}/{rows}")
  if missing:
    print(f"missing or incomplete: {', '.join(missing)}")
  return 0 if not missing else 1


if __name__ == "__main__":
  sys.exit(main())
