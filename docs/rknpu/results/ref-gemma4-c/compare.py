#!/usr/bin/env python3
"""Compare the reference's emitted C and submit timing against our certified cell.

Inputs, all produced without editing the reference tree:
  ref-gemma4-c/replay-*.c,json      the reference's own `NativeReplay.source`, one file per replay,
                                    copied out by `ref_gemma_probe/c_dump` during a reference run
  gemma4-ref-timing/report.json     that run's trials, including blocking ioctl wall per submit
  gemma4-pv8/report.json            our certified row harness receipt

The point is to put both engines' submit intervals on the same timer before ranking anything:
ours is `submit_seconds` (blocking ioctl), and the reference's new probe records the same quantity
next to the driver's `hw_elapse_time`. Only then does "our host is X ms" mean something.

  .venv/bin/python docs/rknpu/results/ref-gemma4-c/compare.py
"""
from __future__ import annotations

import collections
import json
import pathlib
import re
import sys

HERE = pathlib.Path(__file__).resolve().parent
ROOT = HERE.parents[2]
REF_C = HERE
REF_RUN = HERE.parent / "gemma4-ref-timing"
OURS = HERE.parent / "gemma4-pv8"


def family(label: str) -> str:
  name = label.split(":", 1)[1]
  m = re.match(r"rockchip_int8_(\d+)_(\d+)_(\d+)", name)
  return f"linear m={m.group(1)} n={m.group(2)} k={m.group(3)}" if m else name


def replay_files() -> list[tuple[pathlib.Path, dict]]:
  out = []
  for path in sorted(REF_C.glob("replay-*.c")):
    meta = path.with_suffix(".json")
    out.append((path, json.loads(meta.read_text()) if meta.exists() else {}))
  return out


def c_profile(source: str) -> dict:
  """Structural counters that can be read off the emitted C, per engine."""
  return {
    "bytes": len(source),
    "statements": source.count(";"),
    "submits": source.count("struct Submit") - 1,       # minus the typedef line
    "syncs": source.count("RKNPU_MEM_SYNC") + source.count("struct Sync"),
    "ioctl_calls": source.count("ioctl("),
    "function_calls": len(re.findall(r"\(\(void\(\*\)\(void \*\)\)", source)),
    "exp2": source.count("exp2"),
    "half_converts": source.count("float2half") + source.count("half2float"),
    "loops": len(re.findall(r"\bfor\s*\(", source)),
    "memcpy": source.count("memcpy("),
  }


def kernel_sources(directory: pathlib.Path) -> dict[str, list[pathlib.Path]]:
  """Group kernel C by name. Accepts `name.hash.c` (ours) and `kernel-name-hash.c` (the dump hook)."""
  out: dict[str, list[pathlib.Path]] = collections.defaultdict(list)
  for path in directory.glob("*.c"):
    stem = path.stem
    if stem.startswith("kernel-"):
      stem = stem[len("kernel-"):].rsplit("-", 1)[0]
    else:
      stem = stem.rsplit(".", 1)[0] if "." in stem else stem
    out[stem].append(path)
  return out


def source_shape(text: str) -> dict:
  """What the C itself can say: vector width, divides, transcendentals, unrolled accumulators."""
  return {
    "bytes": len(text),
    "f4": text.count("F4 ") - text.count("typedef"),
    "h8": text.count("H8 ") - text.count("typedef"),
    "div": len(re.findall(r"[^/*]/[^/*=]", text)),
    "exp2": text.count("exp2"),
    "tanh": text.count("tanh"),
    "for": len(re.findall(r"\bfor\s*\(", text)),
  }


def compare_kernels() -> int:
  ours_dir = HERE.parent / "gemma4-src3"
  ref_dir = REF_C
  mine, theirs = kernel_sources(ours_dir), kernel_sources(ref_dir)
  shared = sorted(set(mine) & set(theirs))
  print(f"\nper-kernel C: ours {len(mine)} names in {ours_dir.name}, "
        f"reference {len(theirs)} in {ref_dir.name}, shared {len(shared)}")
  if not shared:
    print("  no shared names yet: the reference dump hook writes kernel-<name>-<hash>.c")
    return 0
  print(f"  {'kernel':30}{'ours B':>8}{'ref B':>8}  {'ours F4/div/exp2':>18}  {'ref F4/div/exp2':>18}")
  for name in shared[:24]:
    a = source_shape(max(mine[name], key=lambda p: p.stat().st_size).read_text())
    b = source_shape(max(theirs[name], key=lambda p: p.stat().st_size).read_text())
    print(f"  {name[:30]:30}{a['bytes']:8}{b['bytes']:8}  "
          f"{a['f4']:>6}/{a['div']:>4}/{a['exp2']:>4}  {b['f4']:>6}/{b['div']:>4}/{b['exp2']:>4}")
  only_ours = sorted(set(mine) - set(theirs))
  only_ref = sorted(set(theirs) - set(mine))
  if only_ref:
    print(f"  reference-only kernels ({len(only_ref)}): {', '.join(only_ref[:10])}")
  if only_ours:
    print(f"  ours-only kernels ({len(only_ours)}): {', '.join(only_ours[:10])}")
  return 0


def ours() -> dict | None:
  path = OURS / "report.json"
  if not path.exists():
    return None
  report = json.loads(path.read_text())
  wall = report["ttft_ms"][1] if len(report["ttft_ms"]) > 1 else report["median_ttft_ms"]
  npu = report["npu_submits"][1]
  return {"wall": wall, "submits": npu["prefill"], "ioctl_wall": npu["prefill_npu_ms"],
          "host": wall - npu["prefill_npu_ms"], "device": report.get("device"),
          "source": "gemma4-pv8/report.json"}


def reference() -> dict | None:
  path = REF_RUN / "report.json"
  if not path.exists():
    return None
  report = json.loads(path.read_text())
  one = next((t for t in report.get("trials", []) if t.get("max_tokens") == 1), None)
  if one is None:
    return None
  return {"trial": one}


def main() -> int:
  replays = replay_files()
  print(f"reference C exports: {len(replays)} file(s) in {REF_C}")
  for path, meta in replays:
    prof = c_profile(path.read_text())
    print(f"  {path.name}: {prof['bytes']} B, {prof['submits']} submit statements, "
          f"{prof['function_calls']} indirect calls, {prof['loops']} loops, "
          f"{prof['exp2']} exp2, {prof['half_converts']} half converts, {meta.get('bytes', '?')} B in receipt")
    if meta.get("labels"):
      counts = collections.Counter(family(label) for label in meta["labels"] if label.startswith("ROCKCHIP:"))
      for name, n in counts.most_common(6):
        print(f"      {n:4d}  {name}")

  mine = ours()
  if mine:
    print(f"\nours ({mine['source']}): wall {mine['wall']:.2f} ms, {mine['submits']} submits, "
          f"blocking ioctl {mine['ioctl_wall']:.1f} ms, outside {mine['host']:.1f} ms")

  ref = reference()
  if ref is None:
    print(f"\nno reference timing run yet ({REF_RUN / 'report.json'} missing)")
    return 0
  first = ref["trial"].get("first_token") or {}
  ioctl_ms, busy_ms, ttft = first.get("ioctl_wall_ms"), first.get("hw_ms"), first.get("ttft_ms")
  submits = first.get("submits")
  print(f"\nreference one-output request: TTFT {ttft:.2f} ms, {submits} submits, "
        f"driver busy {busy_ms:.2f} ms, blocking ioctl {ioctl_ms if ioctl_ms is not None else 'unknown (legacy)'} ms")
  if ioctl_ms is not None and mine:
    print(f"submit interval per call: ours {mine['ioctl_wall'] / mine['submits']:.3f} ms, "
          f"reference {ioctl_ms / submits:.3f} ms")
    print(f"outside submits, same timer: ours {mine['host']:.1f} ms, reference {ttft - ioctl_ms:.1f} ms")
  return compare_kernels()


if __name__ == "__main__":
  sys.exit(main())
