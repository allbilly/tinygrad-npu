#!/usr/bin/env python3
"""The reference's per-model option recipe, straight out of its own registry.

A rerun of an oNPU published row is not one command line: the worker applies a per-model profile
(`onpu/rockchip_options.py`, keyed on the **checkpoint sha256**), which sets both worker knobs and
`ONPU_` environment variables. Reconstructing that by reading session logs is lossy, and the logs
store the profile *name* (`entry.profile`, e.g. `qwen2-0.5b-context512`) rather than the expansion.

This prints the expansion, and checks the checksum gate: each profile only applies when the model
file is byte-identical to the one the reference measured. Two of the twelve are not, and both are
rows this tree still trails (see the output), so a "rerun" on our file would not be the same cell.

  python extra/rockchip/onpu_profiles.py            # all twelve
  python extra/rockchip/onpu_profiles.py tinyllama  # one

The registry module is stdlib-only (`inspect`, `collections.abc`), so it is imported by path and no
part of `~/oNPU` is put on `sys.path`. `~/oNPU` is an archive: read, never written.
"""
from __future__ import annotations

import importlib.util
import json
import pathlib
import sys

REGISTRY = pathlib.Path("/home/orangepi/oNPU/onpu/rockchip_options.py")
ROOT = pathlib.Path(__file__).resolve().parents[2] / "docs/rknpu/results"

# Where the reference's own record says each published cell was measured. `qwen3-06b` is the f16
# `matched-roofline` export, not the Q8_0 file in `checkpoints/`; `qwen2-05b` is a top-level file
# with the same byte length as ours but a different hash.
REF_SHA = {
  "qwen2-05b": "a07bd33b0e52babc1083e97d9bb6018197d7af25697552cc4d0b751e035158ff",
  "qwen3-06b": "6782193cfc9dc18b3ab1db4479893ef2d554650df7b33b460aeefe349e4ce035",
}
REF_CKPT = {
  "qwen2-05b": "/home/orangepi/vlm-bench/baseline-20261021/Qwen2-0.5B-Instruct-Q8_0.gguf",
  "tinyllama": "/home/orangepi/vlm-bench/baseline-20261021/tinyllama-1.1b-chat-v1.0.Q8_0.gguf",
  "qwen3-06b": "/home/orangepi/qwen3-bench/matched/roofline/gpu/Qwen3-0.6B-matched-f16.gguf",
  "qwen3-vl-2b": "checkpoints/Qwen3-VL-2B (registry match)",
  "qwen25-15b": "/home/orangepi/vlm-bench/baseline-20261021/qwen2.5-1.5b-instruct-q8_0.gguf",
  "gemma4-e2b": "/home/orangepi/vlm-bench/baseline-20261021/checkpoints/Gemma4-E2B/"
                "google_gemma-4-E2B-it-Q8_0.gguf",
}

# Profile knob -> the CLI flag that expresses the same thing (from the reference's
# `benchmark_inference.py` argparse). A knob with no entry is applied by the worker itself and has no
# `benchmark_inference.py` flag, so a rerun through that harness cannot reproduce it by URL alone.
KNOB_FLAG = {
  "prefill_chunk": "--chunk-size",  # same flag as fixed_prefill_chunk, deduped below
  "fixed_prefill_chunk": "--chunk-size",
  "tile_columns": "--tile-columns",
  "scalar_decode_loop": "--scalar-decode-loop",
  "mapped_cpu": "--file-backed-cpu-weights",
  "share_projection_weights": "--share-projection-weights",
  "cpu_q8_embedding": "--cpu-q8-embedding",
  "cpu_q8_side_embedding": "--cpu-q8-side-embedding",
  "exact_rows_only": "--cpu-exact-rows",
  "trim_preparation_cache": "--trim-preparation-cache",
  "sdk_gelu_prefill": "--fused-gelu-sdk-prefill",
}


def registry():
  spec = importlib.util.spec_from_file_location("rkopts", REGISTRY)
  mod = importlib.util.module_from_spec(spec)
  spec.loader.exec_module(mod)
  return mod


def ours(model: str) -> str | None:
  p = ROOT / f"pinned-{model}" / "report.json"
  return json.loads(p.read_text())["checkpoint_sha256"] if p.exists() else None


def recipe(mod, checksum: str) -> dict:
  """The profile for this checkpoint at the published cell: context 512, ROCKCHIP, prefill+decode on."""
  prof = mod.text_execution_profile(checksum, 512, "ROCKCHIP", "on", decode="on")
  if not prof:
    prof = mod.qwen3_prefill_profile(checksum, 512, "ROCKCHIP", "on", "on")
  return prof


def flags(knobs: dict) -> list[str]:
  out: list[str] = []
  for k, v in sorted(knobs.items()):
    if k == "prefill_profile" or v in (None, False):
      continue
    if k in KNOB_FLAG:
      text = KNOB_FLAG[k] if v is True else f"{KNOB_FLAG[k]} {v}"
    else:
      continue
    if text not in out:
      out.append(text)
  return out


def main(argv: list[str]) -> int:
  mod = registry()
  want = argv[1:] or sorted(p.name[len("pinned-"):] for p in ROOT.glob("pinned-*"))
  for model in want:
    sha = ours(model)
    if sha is None:
      print(f"\n### {model}: no pinned report")
      continue
    prof = recipe(mod, sha)
    print(f"\n### {model}")
    print(f"  our checkpoint sha256 : {sha}")
    print(f"  reference checkpoint  : {REF_CKPT.get(model, '(see docs)')}")
    if not prof and (ref := REF_SHA.get(model)):
      prof = recipe(mod, ref)
      print(f"  reference sha256      : {ref}")
      print("  registry keys on it   : NO for our file; the recipe below is the reference's own file")
    else:
      print(f"  registry keys on it   : {'YES' if prof else 'NO - no profile for this checkpoint'}")
    if not prof:
      continue
    knobs = {k: v for k, v in prof.items() if k != "environment"}
    env = prof.get("environment", {})
    print(f"  profile               : {knobs.get('prefill_profile', '(qwen3_prefill_profile)')}")
    print(f"  knobs                 : {json.dumps(knobs, sort_keys=True)}")
    print(f"  flags implied         : {' '.join(flags(knobs)) or '(none)'}")
    only = sorted(k for k in knobs if k != "prefill_profile" and k not in KNOB_FLAG
                  and knobs[k] not in (None, False))
    print(f"  profile-only (no flag): {' '.join(only)}")
    print(f"  environment           : {len(env)} vars")
    for k, v in sorted(env.items()):
      print(f"    {k}={v}")
  return 0


if __name__ == "__main__":
  raise SystemExit(main(sys.argv))
