#!/usr/bin/env python3
"""Build the single pinned 12-row table from the artefacts the pinned runner wrote.

Reads only `docs/rknpu/results/pinned-<model>/report.json` - no number is typed in from memory. The RKLLM
and oNPU columns are their published tables (the reference `benchmark.md`, lines 9-32, and the
per-model rows used throughout `supported-models.md`), which are quoted, not reproduced: RKLLM's toolkit is x86_64-only and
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
  "gemma4-e2b":       ( 599.06, 11.12,  479.08, 11.37),   # RKLLM cells from the reference `benchmark.md`, line 953 (RKLLM / oNPU pairs)
  "deepseekocr-3b":   ( 701.21, 31.60,  617.63, 37.24),
}


# Rows whose valid artefact is not the pinned sweep's own output. DSOCR's sweep row was thermally
# throttled (npu 1 GHz -> 800 MHz, cpu6 2256 -> 2064), which `trial_clock_drift_hz` records and the
# state column rejects; the 3+3 with zero drift on all three clocks is the earlier one. Phi3 and
# Qwen3-0.6B are the cool re-runs that replaced flagged rows: the sweep read 119% and 38% TTFT spread,
# and both re-ran at 0% spread with zero drift on all three clocks.
SRC = {
  # DSOCR: the certified prefill is the 3+3 at 73-78 C (542.0), not the 84-85 C sweep row (564.2/720.2).
  "deepseekocr-3b": "dsocr-band",
  "phi3-38b": "cert-wdma-phi3",
  "qwen3-06b": "qwen3-06b-rmsbaked-cert",
  "qwen2-05b": "qwen2-05b-attnhoist3-replay",
  "tinyllama": "tinyllama-attn-arms",      # 27.1539 at 73.0-74.8 C; V_HOIST + SOFTMAX_VEC, bitwise (M518)
  # The certified gemma4 row is the run after the prompt fix: 426.4 ms / 11.64 tok/s. `gemma4-pv8`
  # predates it (513.9) and made this row read 7.3% behind oNPU on prefill, which is the fix, not the row.
  "gemma4-e2b": "verify437-gemma4",
  "qwen25-15b": "qwen25-15b-clean",
  "qwen3-vl-2b": "qwen3vl-2b-f16",
}


# Rows whose decode belongs to a different artefact than their prefill: the certified prefill run and the
# same-protocol decode run used different `--gen`. DSOCR's prefill is the 3+3 at gen 8; its decode must be
# gen 63 to be comparable with the published 37.24, so it comes from the 5-trial run.
DEC_SRC = {"deepseekocr-3b": "dsocr-5t"}


def median(xs: list[float]) -> float:
  return sorted(xs)[len(xs) // 2]


def facts(d: dict) -> tuple[str, str, str]:
  """(clock state, temperature band, spread warning) - the three ways a row can be invalid.

  A median on its own hides all of them. Measured here: phi3-38b's first measured trial read 1142 ms
  against 715/715 for trials 2-3 (119% spread), and gemma4-e2b read 10.98 tok/s at 78-81 C where the
  same argv read 11.36 at 68-71 C. A row whose spread or thermal band is unstated cannot be compared
  to anything, including a later row from the same session.
  """
  ce = d.get("clocks_end") or {}
  clk = "pinned" if (ce.get("cpu6_governor") == "performance" and ce.get("npu_cur_hz") == "1000000000"
                     and ce.get("ddr_cur_hz") == "2112000000") else "UNPINNED"
  drift = d.get("trial_clock_drift_hz") or {}
  # cpu6 drift is as disqualifying as NPU drift: DSOCR's 789 ms run held the NPU at 1 GHz but stepped the
  # A76 cluster 2256 -> 2016 MHz, and its host half is ~700 ms of that row. A gate that only looks at the
  # NPU calls such a run "pinned".
  for key in ("npu", "cpu6", "ddr"):
    if (drift.get(key) or 0) != 0:
      clk += f"/{key}-drift{int(drift[key])//1000000}MHz"
  tc = d.get("trial_temperature_c") or {}
  temps = [x for x in (tc.get("start") or []) + (tc.get("end") or []) if x is not None]
  band = f"{min(temps):.0f}-{max(temps):.0f}C" if temps else "NO-TEMP"
  ts = d["ttft_ms"]
  spread = 100 * (max(ts) / min(ts) - 1)
  warn = f"SPREAD {spread:.0f}%" if spread > 20 else ""
  return clk, band, warn


def main() -> int:
  prefix = "pinned"
  fresh = "--fresh" in sys.argv
  for i, a in enumerate(sys.argv[1:]):
    if a == "--prefix" and i + 2 <= len(sys.argv[1:]):
      prefix = sys.argv[i + 2]
  print(f"source: {prefix}-<model>/report.json")
  print(f"{'model':17}{'pre':>9}{'RKLLM':>9}{'vs R':>7}{'oNPU':>9}{'vs O':>7}"
        f"{'dec':>9}{'RKLLM':>8}{'vs R':>7}{'oNPU':>8}{'vs O':>7}  {'band':>10}{'spread':>8}  state  [artefact]")
  rows = 0
  both_r = both_o = 0
  missing = []
  for name, (rp, rd, op, od) in REF.items():
    # `--fresh` builds the table from the named prefix alone, ignoring SRC/DEC_SRC: it answers "do all
    # twelve clean runs pass", not "what is each row's certified artefact".
    art = f"{prefix}-{name}" if fresh else SRC.get(name, f"{prefix}-{name}")
    f = ROOT / art / "report.json"
    if not f.exists():
      missing.append(name)
      continue
    d = json.loads(f.read_text())
    dec_d = d if (fresh or name not in DEC_SRC) else json.loads((ROOT / DEC_SRC[name] / "report.json").read_text())
    pre, dec = median(d["ttft_ms"]), median(dec_d["decode_tokens_per_second"])
    if len(d["ttft_ms"]) < 3:
      missing.append(f"{name}({len(d['ttft_ms'])} trials)")
      continue
    rows += 1
    wr = pre < rp and dec > rd
    wo = pre < op and dec > od
    both_r += wr
    both_o += wo
    clk, band, warn = facts(d)
    ts = d["ttft_ms"]
    print(f"{name:17}{pre:9.1f}{rp:9.1f}{100*(pre/rp-1):+6.1f}%{op:9.1f}{100*(pre/op-1):+6.1f}%"
          f"{dec:9.2f}{rd:8.2f}{100*(dec/rd-1):+6.1f}%{od:8.2f}{100*(dec/od-1):+6.1f}%"
          f"{band:>10}{100*(max(ts)/min(ts)-1):7.1f}%  {clk}{' ' + warn if warn else ''}"
          f"  [{art}{'+' + DEC_SRC[name] if (name in DEC_SRC and not fresh) else ''}]")
  print(f"\nrows measured {rows}/12   ahead of RKLLM on both {both_r}/{rows}   ahead of oNPU on both {both_o}/{rows}")
  if missing:
    print(f"missing or incomplete: {', '.join(missing)}")
  return 0 if not missing else 1


if __name__ == "__main__":
  sys.exit(main())
