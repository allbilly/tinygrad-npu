#!/usr/bin/env python3
"""Compare the two pinned-clock decode arms and print the decomposition table.

Reads only recorded artefacts:
  ours      docs/rknpu/results/comparable-7step-512/report.json
  reference docs/rknpu/results/ref-profile-pinned/report.json

Both are the matched protocol: 128-token prompt, 7 decode steps (8 outputs with the first in
TTFT), context 512, 2 warm-ups + 5 measured trials. The reference counts 7 intervals, so ours
must show 1,421 decode submits (203 x 7) or the row is not comparable.
"""
from __future__ import annotations

import json, pathlib, statistics as st, sys

ROOT = pathlib.Path(__file__).resolve().parents[2]
OURS = ROOT / "docs/rknpu/results/comparable-7step-512/report.json"
REF = ROOT / "docs/rknpu/results/ref-profile-pinned/report.json"
SUBMITS_PER_STEP = 203


def ours() -> dict:
  j = json.loads(OURS.read_text())
  tps = j["decode_tokens_per_second"]
  steps = [s for t in j["step_ms"] for s in t]
  per_trial = [1e3 / v for v in tps]
  return {"wall": st.median(per_trial), "tps": st.median(tps),
          "submit": st.median(x["decode_npu_ms_per_token"] for x in j["npu_submits"]),
          "submits": "x".join(sorted({str(round(x["decode_per_token"] * j["generated_tokens"])) for x in j["npu_submits"]})),
          "context": j.get("context"), "gen": j["generated_tokens"], "embd": j.get("decode_embd"),
          "step_ms": steps, "tmp": (min(j["trial_temperature_c"]["end"]), max(j["trial_temperature_c"]["end"])),
          "argv": j.get("argv")}


def ref() -> dict:
  j = json.loads(REF.read_text())
  trials = [t for t in j["trials"] if "decode_tps" in t]
  # The harness appends a median row; the measured trials are the first `runs` after the warm-ups.
  measured = trials[j["warmups"]:j["warmups"] + j["runs"]] or trials[:j["runs"]]
  tps = [t["decode_tps"] for t in measured]
  return {"wall": st.median(1e3 / v for v in tps), "tps": st.median(tps),
          "submit": st.median(t["decode"]["submit_ms"] for t in measured) / 7,
          "submits": str(measured[0]["decode_submits"]), "context": j["context"],
          "gen": 7, "embd": None, "step_ms": None,
          "tmp": (None, None), "argv": j.get("argv")}


def main() -> int:
  if not (OURS.is_file() and REF.is_file()):
    missing = [str(p) for p in (OURS, REF) if not p.is_file()]
    print("missing artefacts:", *missing, sep="\n  ")
    return 2
  a, b = ours(), ref()
  print(f"ours      wall {a['wall']:.3f} ms/token  {a['tps']:.4f} tok/s  submit {a['submit']:.3f}  "
        f"submits/trial {a['submits']}  ctx {a['context']}  gen {a['gen']}  embd {a['embd']}")
  print(f"reference wall {b['wall']:.3f} ms/token  {b['tps']:.4f} tok/s  submit {b['submit']:.3f}  "
        f"submits/trial {b['submits']}  ctx {b['context']}  gen {b['gen']}")
  if a["submits"] != b["submits"]:
    print(f"NOT COMPARABLE: ours {a['submits']} decode submits vs reference {b['submits']}")
    return 1
  if (a["context"], b["context"]) != (512, 512):
    print(f"NOT COMPARABLE: contexts {a['context']} vs {b['context']}")
    return 1
  print()
  print("| class | ours | reference | delta |")
  print("| --- | --: | --: | --: |")
  print(f"| wall ms/token | {a['wall']:.3f} | {b['wall']:.3f} | {a['wall'] - b['wall']:+.3f} |")
  print(f"| submit ms/token | {a['submit']:.3f} | {b['submit']:.3f} | {a['submit'] - b['submit']:+.3f} |")
  print(f"| host residual | {a['wall'] - a['submit']:.3f} | {b['wall'] - b['submit']:.3f} | "
        f"{(a['wall'] - a['submit']) - (b['wall'] - b['submit']):+.3f} |")
  if a["step_ms"]:
    print()
    print("ours per-step ms (all trials):", [round(v, 1) for v in a["step_ms"]])
    print(f"step0 median {st.median(a['step_ms'][0::7]):.1f}  "
          f"steps1-6 median {st.median([v for i, v in enumerate(a['step_ms']) if i % 7]):.1f}")
  return 0


if __name__ == "__main__":
  sys.exit(main())
