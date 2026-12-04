#!/usr/bin/env python3
"""Check that every reference to a kernel module resolves to ONE module object.

`M103`: `attn_native`, `extra.rockchip.kernels.cpu.attn_native` and a stale
`extra.rockchip.attn_native` - the old path - are three different module objects. A toggle flipped on one is invisible to
the model, and because these imports usually sit inside `try/except ImportError` fallbacks, a stale path
does not fail loudly - it silently selects the generic path. That is what happened when the kernels moved
into `kernels/{cpu,npu}`: 20 files kept the old dotted path and the model fell back.

Checks, all read-only and device-free:
  1. every `extra.rockchip.<mod>` reference in the tree points at the module's real location;
  2. every referenced module imports;
  3. the dotted and the package-relative forms resolve to the same object.

  .venv/bin/python extra/rockchip/check_imports.py
"""
from __future__ import annotations

import importlib
import pathlib
import re
import sys

ROOT = pathlib.Path(__file__).resolve().parents[2]
KERNELS = ROOT / "extra/rockchip/kernels"


def kernel_modules() -> dict[str, str]:
  """name -> package ("cpu" or "npu"), from the tree itself, never from a list."""
  out = {}
  for f in KERNELS.glob("*/*.py"):
    if f.name == "__init__.py": continue
    out[f.stem] = f.parent.name
  return out


WIRING_HELPERS = ("_swiglu_native_module", "_rmsnorm_native_module", "_swiglu2_module", "_gelu_native_module")


def check_wiring() -> list[str]:
  """A wrong kernel path never raises: the helper swallows ImportError and the model runs the generic path.
  That is invisible except as a few percent of wall time, so it has to be asserted."""
  import tinygrad.llm.model as M
  out = []
  for name in WIRING_HELPERS:
    fn, supported = getattr(M, name)()
    if fn is None or supported is None:
      out.append(f"wiring: {name} returns None - the model is on the generic path")
      continue
    mod = getattr(fn, "__module__", "")
    if not mod.startswith("extra.rockchip.kernels."):
      out.append(f"wiring: {name} resolved to {mod or '?'}, expected extra.rockchip.kernels.* (dual module object)")
  return out


def main() -> int:
  sys.path.insert(0, str(ROOT))
  sys.path.insert(0, str(ROOT / "extra/rockchip"))
  if "--selftest" in sys.argv:
    # The check is only worth having if it fails when a kernel is unreachable. Disable one and require it.
    import tinygrad.llm.model as M
    orig = M._gelu_native_module
    M._gelu_native_module = lambda: (None, None)
    caught = check_wiring()
    M._gelu_native_module = orig
    print(f"selftest: {'PASS - a disabled kernel is caught' if caught else 'FAIL - the check is blind'}")
    return 0 if caught else 1
  mods = kernel_modules()
  alt = "|".join(sorted(mods, key=len, reverse=True))
  stale = re.compile(rf"extra\.rockchip\.({alt})\b")
  dotted = re.compile(rf"extra\.rockchip\.kernels\.({alt})\b")
  failures: list[str] = []

  # 1. stale dotted paths anywhere in the tree (docs and probes included; .json manifests are snapshots)
  scanned = 0
  for f in list(ROOT.rglob("*.py")) + list((ROOT / "docs").rglob("*.md")) + list((ROOT / "extra").rglob("*.md")):
    # this file quotes the stale form as an example; it is not a reference to a module
    if ".git" in f.parts or f.name in ("AGENTS.md", "check_imports.py"): continue
    scanned += 1
    for i, line in enumerate(f.read_text(errors="ignore").splitlines(), 1):
      for m in stale.finditer(line):
        failures.append(f"{f.relative_to(ROOT)}:{i}: stale path extra.rockchip.{m.group(1)}")

  # 2. every module must import through its real path
  for name, group in sorted(mods.items()):
    try: importlib.import_module(f"extra.rockchip.kernels.{group}.{name}")
    except Exception as e:  # noqa: BLE001 - any import failure is the finding
      failures.append(f"extra.rockchip.kernels.{group}.{name}: {type(e).__name__}: {e}")

  # 3. The dual-spelling hazard, reported rather than failed: the same file is reachable as
  # `kernels.<g>.<m>` (extra/rockchip on sys.path, what the probes do) and as
  # `extra.rockchip.kernels.<g>.<m>` (repo root on sys.path, what tinygrad/llm/model.py does). Python
  # makes those two module objects, so a toggle flipped on one is invisible to the model - M103. It cannot
  # be fixed by importing both and comparing; either one spelling is chosen everywhere, or the model stays
  # the only owner of its kernel objects. This prints which files use which so the choice is visible.
  bare = dotted = 0
  for f in list((ROOT / "extra/rockchip").glob("*.py")) + list((ROOT / "docs").rglob("*.py")):
    t = f.read_text(errors="ignore")
    bare += len(re.findall(rf"^\s*from kernels\.\w+ import ({alt})\b", t, re.M))
    dotted += len(re.findall(rf"extra\.rockchip\.kernels\.\w+\.({alt})\b", t))
  shipped = list((ROOT / "tinygrad").rglob("*.py"))
  ship_dotted = sum(len(re.findall(rf"extra\.rockchip\.kernels\.\w+\.({alt})\b", f.read_text(errors="ignore")))
                    for f in shipped)

  # 4. The wiring check. Every one of these helpers swallows ImportError, so a wrong path makes the model
  # run the generic path with no error and only a few percent of wall time to show for it. Assert that the
  # native kernels are actually reachable and that they are the dotted module, not the bare one.
  failures += check_wiring()

  print(f"kernel modules: {len(mods)}   files scanned: {scanned}")
  print(f"spellings: probes/docs bare {bare}, dotted {dotted};  tinygrad/ dotted {ship_dotted}")
  print("note: the two spellings are different module objects (M103) - keep one owner per process")
  if failures:
    print(f"FAIL {len(failures)}:")
    for x in failures[:20]: print("  " + x)
    return 1
  print("PASS: no stale paths, every kernel imports through its real path")
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
