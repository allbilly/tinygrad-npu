"""12-row parity gate against the documented rows, with optional pooled rows and references.

The historical reference is the `final3` sweep. Two overrides exist for rows whose single
process is not representative:

  --row NAME=DIR[,DIR...]  pool several measurements of one model, all trials included.
  --ref NAME=GLOB          replace one model's reference with reports measured on the
                           current board; the historical delta stays printed.

Both keep every trial, so the result cannot depend on picking a favourable process.
"""
import argparse
import ast
import hashlib
import json
import statistics
from pathlib import Path
import subprocess

parser = argparse.ArgumentParser()
parser.add_argument("prefix")
parser.add_argument("models", nargs="*")
parser.add_argument("--row", action="append", default=[], metavar="NAME=DIR[,DIR...]")
parser.add_argument("--ref", action="append", default=[], metavar="NAME=GLOB")
args = parser.parse_args()
root = Path("docs/rknpu/results")
pooled = {name: [root / d / "report.json" for d in dirs.split(",")] for name, dirs in (s.split("=", 1) for s in args.row)}
refs = dict(spec.split("=", 1) for spec in args.ref)
rows = sorted(root.glob("final3-*/report.json"))
assert len(rows) == 12
models = {p.parent.name.removeprefix("final3-"): p for p in rows}
# The 9 non-final3 rows have no final3 report: their references are the first 3+3/gen64 run
# (cmac31 for the 7 screen rows, the fix runs for ChatGLM3/MiniCPM4). The old 1+1 screen
# reports are not references (capture-inflated TTFT, mixed fixes).
REFS = {name: root / f"cmac31-{name}" / "report.json"
        for name in ("telechat2", "gemma3n", "spark25", "lfm25", "internlm2", "minicpm3", "rwkv7")}
REFS["chatglm3"] = root / "chatglm3" / "report.json"
REFS["minicpm4"] = root / "minicpm4" / "report.json"
for name, p in REFS.items():
  if p.exists(): models[name] = p
diff = subprocess.check_output(["git", "diff", "--no-ext-diff", "--binary", "HEAD", "--", "tinygrad", "extra/rockchip"])
digest = hashlib.sha256(diff).hexdigest()
head = subprocess.check_output(["git", "rev-parse", "HEAD"], text=True).strip()
renderer = Path("tinygrad/renderer/rockchip.py")


def executable_view(path, rev):
  """The part of a file that can change behaviour: AST without docstrings, or shell without comments."""
  data = subprocess.check_output(["git", "show", f"{rev}:{path}"], text=True, stderr=subprocess.DEVNULL)
  if not path.endswith((".py", ".sh")): return data
  if path.endswith(".sh"): return "\n".join(line for line in data.splitlines() if not line.lstrip().startswith("#"))
  def strip(node):
    for child in ast.walk(node):
      body = getattr(child, "body", None)
      if isinstance(body, list) and body and isinstance(body[0], ast.Expr) and \
         isinstance(body[0].value, ast.Constant) and isinstance(body[0].value.value, str):
        child.body = body[1:] or [ast.Pass()]
    return ast.dump(node)
  return strip(ast.parse(data))


def source_ok(source, failures):
  if source["tracked_diff_sha256"] != digest: failures.append("source")
  # The row may predate later commits. Only paths the benchmark imports matter, and only
  # their executable content: a docstring or comment edit cannot change a measurement.
  # New host-setup scripts are also ignored because nothing imports them.
  if source["head"] != head:
    shells = ("extra/rockchip/check_", "extra/rockchip/pin_clocks_", "extra/rockchip/quick_gate")
    changed = subprocess.check_output(
      ["git", "diff", "--name-only", source["head"], head, "--", "tinygrad", "extra/rockchip"], text=True).split()
    for path in changed:
      if path.startswith(shells): continue
      try: same = executable_view(path, source["head"]) == executable_view(path, head)
      except subprocess.CalledProcessError: same = False  # added or removed
      if not same: failures.append("source")
  # Renderer is tracked in this tree; an untracked copy would shadow it.
  if str(renderer) in source["untracked_sha256"]: failures.append("renderer")


passed = True
for name in args.models or models:
  paths = pooled.get(name, [root / f"{args.prefix}-{name}" / "report.json"])
  missing = [p for p in paths if not p.exists()]
  if missing:
    print(name, "MISSING", *missing)
    passed = False
    continue
  ref = json.loads(models[name].read_text())
  runs = [json.loads(p.read_text()) for p in paths]
  failures = []
  # Every run must be a complete, valid measurement of the same work. When the prompt source
  # changed (a tokenizer fix), the generated ids cannot match by construction; judge timing only.
  same_prompt = all(r.get("prompt_source") == ref.get("prompt_source") for r in runs)
  fields = ["checkpoint_sha256", "prompt_tokens", "generated_tokens", "context",
            "warmups", "runs", "cool_to_c"] + ([] if not same_prompt else ["generated_ids", "first_token_ids"])
  for run in runs:
    failures += [f for f in fields if ref[f] != run[f]]
    if not run["complete"] or run["trials_completed"] != run["runs"] or run["problems"]:
      failures.append("incomplete/invalid")
    if not all(t["prefill"] and t["decode_per_token"] for t in run["npu_submits"]): failures.append("submits")
    source_ok(run["source_before"], failures)
  ttft_samples = [v for run in runs for v in run["ttft_ms"]]
  decode_samples = [v for run in runs for v in run["decode_tokens_per_second"]]
  ttft_ms, decode_tps = statistics.median(ttft_samples), statistics.median(decode_samples)
  hist_ttft = 100*(ttft_ms/ref["median_ttft_ms"]-1)
  hist_decode = 100*(decode_tps/ref["median_decode_tokens_per_second"]-1)
  ttft, decode, label = hist_ttft, hist_decode, f" ({len(runs)} runs, {len(ttft_samples)} trials)"
  if name in refs:
    controls = sorted(root.glob(f"{refs[name]}/report.json"))
    assert controls, f"no reference reports for {refs[name]}"
    ctl = [json.loads(p.read_text()) for p in controls]
    assert all(c["checkpoint_sha256"] == ref["checkpoint_sha256"] and not c["problems"] for c in ctl)
    assert all(c["generated_ids"] == ref["generated_ids"] for c in ctl), "reference token ids differ"
    ctl_ttft = statistics.median(v for c in ctl for v in c["ttft_ms"])
    ctl_decode = statistics.median(v for c in ctl for v in c["decode_tokens_per_second"])
    ttft, decode = 100*(ttft_ms/ctl_ttft-1), 100*(decode_tps/ctl_decode-1)
    label += f" (same-conditions ref {len(ctl)} runs; historical {hist_ttft:+.2f}%/{hist_decode:+.2f}%)"
  # A row fails only on a worse median. A pooled row also records its spread.
  if ttft > 2: failures.append("TTFT")
  if decode < -2: failures.append("decode")
  spread = f" range {min(ttft_samples):.2f}-{max(ttft_samples):.2f} ms" if len(runs) > 1 else ""
  if not same_prompt: label += f" (timing only: prompt {ref.get('prompt_source')} -> {runs[0].get('prompt_source')})"
  print(f"{name:17} TTFT {ttft:+.2f}% decode {decode:+.2f}% "
        f"{'FAIL '+','.join(failures) if failures else 'PASS'}{label}{spread}")
  passed &= not failures
raise SystemExit(0 if passed else 1)
