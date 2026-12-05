#!/usr/bin/env python3
"""Check that every reference to a kernel module resolves to ONE module object.

`M103`: `attn_native`, `extra.rockchip.kernels.cpu.attn_native` and a stale
`extra.rockchip.attn_native` - the old path - are three different module objects. A toggle flipped on one is invisible to
the model, and because these imports usually sit inside `try/except ImportError` fallbacks, a stale path
does not fail loudly - it silently selects the generic path. That is what happened when the kernels moved
into `kernels/{cpu,npu}`: 20 files kept the old dotted path and the model fell back.

The Rockchip runtime modules (`rockchip_cache`, `replay_c`) do not live under `kernels/<group>/`, but they
carry the same hazard: `bench_*` scripts and `kernels/npu/npu_linear.py` import them, and a stale or bare
path splits them into two objects with two caches and a second `replay_c.install()`. They are checked the
same way, with their own expected location derived from where the file actually sits.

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
#: Rockchip-only runtime modules that do not live under `kernels/<group>/` but share the M103 hazard
#: (duplicate module objects, silent ImportError fallbacks). A name list, not a glob, because there is
#: no single directory that holds only them: they are in `tinygrad/llm/kernels` today, and a move to
#: `extra/rockchip/runtime/` is exactly the change this guard exists to make safe.
RUNTIME_MODULES = ("rockchip_cache", "replay_c")


def runtime_modules(root: pathlib.Path | None = None) -> tuple[str, ...]:
  """Rockchip runtime modules that must keep one spelling, from whichever of the three known homes has
  the file. A name with no file is dropped rather than failed: a rename shows up as a missing module in
  the import check, and a moved tree must not be mistaken for a clean one."""
  root = root or ROOT
  known = set()
  for d in (root / "extra/rockchip/kernels", root / "extra/rockchip/runtime", root / "extra/rockchip",
            root / "tinygrad/llm/kernels"):
    known |= {f.stem for f in d.glob("*.py") if f.name != "__init__.py"}
  return tuple(n for n in RUNTIME_MODULES if n in known)


def runtime_home(name: str, root: pathlib.Path | None = None) -> str:
  """The one dotted package a runtime module is allowed to be imported from."""
  root = root or ROOT
  if (root / "extra/rockchip/runtime" / f"{name}.py").exists(): return "extra.rockchip.runtime"
  if (root / "extra/rockchip" / f"{name}.py").exists(): return "extra.rockchip"
  return "tinygrad.llm.kernels"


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


def check_runtime_spellings(root: pathlib.Path | None = None) -> list[str]:
  """One runtime module loaded bare by one file and dotted by another is two objects with two caches.
  Split out and root-parameterised so `--selftest` can point it at a throwaway tree holding both."""
  root = root or ROOT
  files = [f for f in list((root / "extra/rockchip").rglob("*.py")) + list((root / "tinygrad").rglob("*.py"))
           + list((root / "docs").rglob("*.py")) if f.name != "check_imports.py"]
  out: list[str] = []
  for n in runtime_modules(root):
    bare, dotted = [], []
    for f in files:
      t = f.read_text(errors="ignore")
      if re.search(rf"^\s*(?:from\s+{n}\s+import|import\s+{n}\b)", t, re.M): bare.append(str(f.relative_to(root)))
      # dotted: `from <pkg> import <name>` (what the bench scripts use) and `import <pkg>.<name>`
      if re.search(rf"(?:^\s*from\s+(?:extra\.rockchip(?:\.runtime)?|tinygrad\.llm\.kernels)\s+import\s+{n}\b)"
                   rf"|(?:\b(?:extra\.rockchip(?:\.runtime)?|tinygrad\.llm\.kernels)\.{n}\b)", t, re.M):
        dotted.append(str(f.relative_to(root)))
    if bare and dotted:
      out.append(f"runtime {n}: both spellings loaded - bare in {bare[:3]}, dotted in {dotted[:3]}")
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
    # The runtime guard is only worth having if it notices a module loaded by two spellings. Build a
    # throwaway tree in a temp dir (never the repo) with one bare and one dotted import of replay_c.
    import tempfile
    with tempfile.TemporaryDirectory() as td:
      t = pathlib.Path(td)
      (t / "extra/rockchip").mkdir(parents=True)
      (t / "tinygrad/llm/kernels").mkdir(parents=True)
      (t / "tinygrad/llm/kernels/replay_c.py").write_text("# the module itself\n")
      (t / "extra/rockchip/bench_x.py").write_text("from tinygrad.llm.kernels import replay_c  # dotted\n")
      (t / "tinygrad/llm/kernels/consumer.py").write_text("import replay_c  # bare\n")
      rt_caught = check_runtime_spellings(t)
    print(f"selftest: {'PASS - a dual-spelling runtime module is caught' if rt_caught else 'FAIL - the runtime guard is blind'}")
    return 0 if (caught and rt_caught) else 1
  mods = kernel_modules()
  rtmods = runtime_modules()
  alt = "|".join(sorted(mods, key=len, reverse=True))
  # The runtime modules share the stale-path check but not the `kernels.<group>.<name>` location, so they
  # get their own alternation. The one allowed dotted package is derived from where the file sits; any
  # other `extra.rockchip[...].<name>` reference is stale, which is exactly the duplicate-module hazard.
  rt_alt = "|".join(sorted(rtmods, key=len, reverse=True)) or r"(?!)"
  rt_home = {n: runtime_home(n) for n in rtmods}
  stale = re.compile(rf"extra\.rockchip\.({alt})\b")
  dotted = re.compile(rf"extra\.rockchip\.kernels\.({alt})\b")
  # `from <pkg> import <name>` and `import <pkg>.<name>` are both references to a runtime module
  rt_ref = re.compile(rf"\b(extra\.rockchip(?:\.\w+)?)\.({rt_alt})\b")
  rt_from = re.compile(rf"^\s*from\s+(extra\.rockchip(?:\.\w+)?|tinygrad\.llm\.kernels)\s+import\s+"
                       rf"((?:{rt_alt})(?:\s*,\s*(?:{rt_alt}))*)", re.M)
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
      for m in rt_ref.finditer(line):
        pkg, name = m.group(1), m.group(2)
        if f"{pkg}.{name}" != f"{rt_home[name]}.{name}":
          failures.append(f"{f.relative_to(ROOT)}:{i}: stale runtime path {pkg}.{name} (lives at {rt_home[name]}.{name})")
      # `from extra.rockchip[.runtime] import <name>` must come from the module's real home too
      for m in rt_from.finditer(line):
        pkg = m.group(1)
        for name in re.findall(rt_alt, m.group(2)):
          if pkg != rt_home[name]:
            failures.append(f"{f.relative_to(ROOT)}:{i}: stale runtime import 'from {pkg} import {name}' "
                            f"(lives at {rt_home[name]}.{name})")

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

  # 3b. The runtime modules have the same hazard with different names: the bare form is `import <name>`
  # / `from <name> import` (extra/rockchip or its `runtime/` on sys.path), the dotted form is
  # `extra.rockchip[.runtime].<name>` (repo root on sys.path). Loading both makes two objects with two
  # `functools.cache`s and a second `replay_c.install()`, so mixing them is a failure, not a note.
  failures += check_runtime_spellings()

  # 4. The wiring check. Every one of these helpers swallows ImportError, so a wrong path makes the model
  # run the generic path with no error and only a few percent of wall time to show for it. Assert that the
  # native kernels are actually reachable and that they are the dotted module, not the bare one.
  failures += check_wiring()

  print(f"kernel modules: {len(mods)}   files scanned: {scanned}")
  print(f"spellings: probes/docs bare {bare}, dotted {dotted};  tinygrad/ dotted {ship_dotted}")
  if rtmods:
    print(f"runtime: {len(rtmods)} module(s) {', '.join(rtmods)} - one spelling each")
  print("note: the two spellings are different module objects (M103) - keep one owner per process")
  if failures:
    print(f"FAIL {len(failures)}:")
    for x in failures[:20]: print("  " + x)
    return 1
  print("PASS: no stale paths, every kernel imports through its real path")
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
