"""Dump the reference replay's emitted C, without editing the reference tree.

`onpu`'s `NativeReplay` builds its whole prefill body as one C function (`self.source`) and hands it
to `compile_cached`. The source is not written anywhere, so the only way to compare it with ours is
to copy it at the moment it is built. This module installs an import hook for
`tinygrad.llm.kernels.rockchip_replay` and writes each replay's source to `$PROBE_C_OUT`:

  $PROBE_C_OUT/replay-000.c        the first replay's C
  $PROBE_C_OUT/replay-000.json     {"labels": [...], "bytes": n, "first_token": true}

It runs inside the reference worker, whose tree is read-only to us, so it patches at import time
and never writes into that tree.

A worker imports exactly one `sitecustomize`, so this is imported from the probe's own
`sitecustomize.py` (which answers SIGUSR1) instead of being a second one: two files with that name
in `PYTHONPATH` means only the first is executed, and the model probe then never answers.
"""
from __future__ import annotations

import hashlib
import importlib.abc
import importlib.machinery
import json
import os
import pathlib
import re
import sys

TARGETS = ("tinygrad.llm.kernels.rockchip_replay", "llm.kernels.rockchip_replay", "rockchip_replay",
           "tinygrad.llm.cli", "llm.cli")
COMPILERS = ("tinygrad.runtime.support.compiler_cpu", "runtime.support.compiler_cpu",
             "tinygrad.runtime.support.compiler_llvm", "runtime.support.compiler_llvm")
OUT = os.environ.get("PROBE_C_OUT")
# The checkpoint-selected recipe sets `ONPU_REPLAY_PROFILE=0` and is applied to `os.environ` inside
# the worker *after* this module is imported, so an LD_PRELOAD `putenv` guard is not enough: CPython
# keeps its own `os.environ` dict, and `getenv` reads that. Force it at the last moment instead, from
# the `NativeReplay.__init__` wrapper, which runs after the recipe and immediately before the replay
# reads the flag. Diagnostic only: the timestamps change no kernel and are never used for a rate.
FORCE_PROFILE = os.environ.get("PROBE_FORCE_PROFILE") == "1"


_COUNT = [0]


def dump(obj) -> pathlib.Path | None:
  """Write one replay's emitted C and a label summary. Returns the C path, or None if absent."""
  source = getattr(obj, "source", None)
  if not OUT or not isinstance(source, str):
    return None
  out = pathlib.Path(OUT)
  out.mkdir(parents=True, exist_ok=True)
  index = _COUNT[0]
  _COUNT[0] += 1
  path = out / f"replay-{index:03d}.c"
  path.write_text(source)
  (out / f"replay-{index:03d}.json").write_text(json.dumps(
      {"bytes": len(source), "statements": source.count(";"), "labels": list(getattr(obj, "labels", [])),
       "submits": int(getattr(obj, "submits", 0))}) + "\n")
  return path


_KERNEL_SEEN: set[str] = set()


def _kernel_name(source: str) -> str:
  m = re.search(r"void\s+([A-Za-z_][A-Za-z0-9_]*)\s*\(unsigned char|void\s+([A-Za-z_][A-Za-z0-9_]*)\s*\(void", source)
  return (m.group(1) or m.group(2)) if m else "unknown"


def dump_kernel(source: str) -> None:
  """Write one compiled kernel's C, deduplicated: the same source compiles many times."""
  if not OUT:
    return
  digest = hashlib.sha256(source.encode()).hexdigest()[:12]
  if digest in _KERNEL_SEEN:
    return
  _KERNEL_SEEN.add(digest)
  out = pathlib.Path(OUT)
  out.mkdir(parents=True, exist_ok=True)
  (out / f"kernel-{_kernel_name(source)}-{digest}.c").write_text(source)


def _patch_cli(module) -> None:
  """Record the ids the reference actually feeds the model.

  `prompt128.txt` is text; the row's ids are whatever the reference's own tokeniser produces, and
  `input_ids.json` in the results tree is filler (122 copies of 496). Same-input comparison needs the
  real list, so wrap `SimpleTokenizer.encode` and append what it returns.
  """
  out = os.environ.get("PROBE_IDS_OUT")
  if not out or not hasattr(module, "SimpleTokenizer"):
    return
  original = module.SimpleTokenizer.encode

  def encode(self, text, *a, **kw):
    ids = original(self, text, *a, **kw)
    try:
      with open(out, "a") as fh:
        fh.write(json.dumps({"text": str(text)[:80], "ids": [int(i) for i in ids]}) + "\n")
    except Exception as exc:
      print(f"[c_dump] id dump failed: {type(exc).__name__}: {exc}", file=sys.stderr)
    return ids

  module.SimpleTokenizer.encode = encode


def _patch_compiler(module) -> None:
  """Wrap every compiler class in the module: the CPU device uses CLANG or LLVM by configure."""
  for name in dir(module):
    cls = getattr(module, name, None)
    original = getattr(cls, "compile_cached", None)
    if not isinstance(cls, type) or original is None or getattr(cls, "_c_dump_hooked", False):
      continue

    def compile_cached(self, src, _original=original):
      try:
        dump_kernel(src)
      except Exception as exc:  # never break the run for a dump
        print(f"[c_dump] kernel dump failed: {type(exc).__name__}: {exc}", file=sys.stderr)
      return _original(self, src)

    cls.compile_cached = compile_cached
    cls._c_dump_hooked = True


def _patch(module) -> None:
  original = module.NativeReplay.__init__

  def init(self, *args, **kwargs):
    previous = os.environ.get("ONPU_REPLAY_PROFILE")
    if FORCE_PROFILE:
      # Set immediately before the replay reads the flag and restore immediately after: the app
      # re-checks the recipe's environment against `os.environ` ("CPU/NPU execution options changed
      # after memory admission"), so a value that outlives this call fails its own admission gate.
      os.environ["ONPU_REPLAY_PROFILE"] = "1"
      if calls := os.environ.get("PROBE_CALLS_OUT"):
        os.environ["ONPU_REPLAY_CALLS_OUT"] = calls
    try:
      original(self, *args, **kwargs)
    finally:
      if FORCE_PROFILE:
        if previous is None:
          os.environ.pop("ONPU_REPLAY_PROFILE", None)
        else:
          os.environ["ONPU_REPLAY_PROFILE"] = previous
    try:
      dump(self)
    except Exception as exc:  # never break the reference run for a dump
      print(f"[c_dump] dump failed: {type(exc).__name__}: {exc}", file=sys.stderr)

  module.NativeReplay.__init__ = init


class _Finder(importlib.abc.MetaPathFinder):
  def find_spec(self, name, path=None, target=None):
    # The backend tree may be imported as `tinygrad.llm...` or, when `--backend` puts the package
    # directory itself on `sys.path`, as `llm...`. Matching one spelling silently captured nothing.
    if name not in TARGETS and name not in COMPILERS and not name.endswith(".rockchip_replay"):
      return None
    spec = importlib.machinery.PathFinder.find_spec(name, path)
    if spec is None or spec.loader is None:
      return spec
    exec_module = spec.loader.exec_module
    patch = (_patch_compiler if name in COMPILERS else
             _patch_cli if name.endswith("llm.cli") else _patch)

    def wrapper(module):
      exec_module(module)
      try:
        patch(module)
      except Exception as exc:  # never break the reference run for a dump
        print(f"[c_dump] patch failed: {type(exc).__name__}: {exc}", file=sys.stderr)

    spec.loader.exec_module = wrapper
    return spec


# Install for either diagnostic: the C dump needs PROBE_C_OUT, the tokeniser-id dump needs
# PROBE_IDS_OUT. Gating on OUT alone meant the id hook never installed in a run without a C dump.
if (OUT or os.environ.get("PROBE_IDS_OUT")) and not any(isinstance(f, _Finder) for f in sys.meta_path):
  sys.meta_path.insert(0, _Finder())
