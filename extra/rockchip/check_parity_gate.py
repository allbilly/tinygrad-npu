"""12-row parity gate against the documented rows, with an optional same-conditions reference.

The historical reference is the `final3` sweep. `--ref NAME=GLOB` replaces one model's
reference with reports measured on the current board, pooling every trial and taking the
median. Use it only for a row whose historical number is not reproducible by the identical
pre-change code; the printed historical delta is kept so the substitution stays visible.
"""
import argparse
import hashlib
import json
import statistics
from pathlib import Path
import subprocess

parser = argparse.ArgumentParser()
parser.add_argument("prefix")
parser.add_argument("models", nargs="*")
parser.add_argument("--ref", action="append", default=[], metavar="NAME=GLOB")
args = parser.parse_args()
root = Path("docs/rknpu/results")
refs = dict(spec.split("=", 1) for spec in args.ref)
rows = sorted(root.glob("final3-*/report.json"))
assert len(rows) == 12
models = {p.parent.name.removeprefix("final3-"): p for p in rows}
diff = subprocess.check_output(["git", "diff", "--no-ext-diff", "--binary", "HEAD", "--", "tinygrad", "extra/rockchip"])
digest = hashlib.sha256(diff).hexdigest()
head = subprocess.check_output(["git", "rev-parse", "HEAD"], text=True).strip()
renderer = Path("tinygrad/renderer/rockchip.py")
passed = True
for name in args.models or models:
  path = root / f"{args.prefix}-{name}" / "report.json"
  if not path.exists():
    print(name, "MISSING")
    passed = False
    continue
  ref, row = [json.loads(f.read_text()) for f in (models[name], path)]
  fields = ["checkpoint_sha256", "prompt_tokens", "generated_tokens", "context", "generated_ids",
            "first_token_ids", "warmups", "runs", "cool_to_c"]
  failures = [f for f in fields if ref[f] != row[f]]
  if not row["complete"] or row["trials_completed"] != 3 or row["problems"]: failures.append("incomplete/invalid")
  if not all(t["prefill"] and t["decode_per_token"] for t in row["npu_submits"]): failures.append("submits")
  source = row["source_before"]
  if source["tracked_diff_sha256"] != digest: failures.append("source")
  # The row may predate later commits. Only imported paths matter: a change under
  # tinygrad or extra/rockchip invalidates it, except for the check_*.py gates that the
  # benchmark never imports.
  if source["head"] != head:
    changed = subprocess.check_output(
      ["git", "diff", "--name-only", source["head"], head, "--", "tinygrad", "extra/rockchip"], text=True).split()
    if [p for p in changed if not p.startswith("extra/rockchip/check_")]: failures.append("source")
  # Renderer is tracked in this tree; an untracked copy would shadow it.
  if str(renderer) in source["untracked_sha256"]: failures.append("renderer")
  hist_ttft = 100*(row["median_ttft_ms"]/ref["median_ttft_ms"]-1)
  hist_decode = 100*(row["median_decode_tokens_per_second"]/ref["median_decode_tokens_per_second"]-1)
  ttft, decode, label = hist_ttft, hist_decode, ""
  if name in refs:
    controls = sorted(root.glob(f"{refs[name]}/report.json"))
    assert controls, f"no reference reports for {refs[name]}"
    ctl = [json.loads(p.read_text()) for p in controls]
    assert all(c["checkpoint_sha256"] == row["checkpoint_sha256"] and not c["problems"] for c in ctl)
    assert all(c["generated_ids"] == row["generated_ids"] for c in ctl), "reference token ids differ"
    ctl_ttft = statistics.median(v for c in ctl for v in c["ttft_ms"])
    ctl_decode = statistics.median(v for c in ctl for v in c["decode_tokens_per_second"])
    ttft, decode = 100*(row["median_ttft_ms"]/ctl_ttft-1), 100*(row["median_decode_tokens_per_second"]/ctl_decode-1)
    label = f" (same-conditions ref {len(ctl)} reports; historical {hist_ttft:+.2f}%/{hist_decode:+.2f}%)"
  if ttft > 2: failures.append("TTFT")
  if decode < -2: failures.append("decode")
  print(f"{name:17} TTFT {ttft:+.2f}% decode {decode:+.2f}% "
        f"{'FAIL '+','.join(failures) if failures else 'PASS'}{label}")
  passed &= not failures
raise SystemExit(0 if passed else 1)
