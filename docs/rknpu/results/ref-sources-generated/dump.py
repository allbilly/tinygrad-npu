#!/usr/bin/env python3
"""Dump the REFERENCE tree's emitted C for the GDN elementwise chain, so it can be diffed.

Runs against `~/tinygrad` (imported via PYTHONPATH), CPU device only -- no NPU, no model load.
It rebuilds the expression the decode kernels come from (model.py: `z.rmsnorm(eps=1e-6/head_k_dim)`,
`/sqrt(head_k_dim)`, `* sigmoid(gate)` / `silu(gate)`) at the decode shape (1,1,32,128) and captures
every kernel tinygrad compiles for it. Their `ClangCompiler` is patched at `compile_cached`, which is
the same entry our own capture uses.

  PYTHONPATH=/home/orangepi/tinygrad PYTHONDONTWRITEBYTECODE=1 \
    /home/orangepi/pr/tinygrad/.venv/bin/python docs/rknpu/results/ref-sources-generated/dump.py
"""
import hashlib, pathlib, sys

OUT = pathlib.Path(__file__).resolve().parent / "c"
OUT.mkdir(parents=True, exist_ok=True)

from tinygrad import Tensor
from tinygrad.runtime.support.compiler_cpu import ClangCompiler

rows = []
_orig = ClangCompiler.compile_cached
def hooked(self, src):
  name = "unknown"
  for line in src.splitlines():
    if line.startswith("void "):
      name = line.split("void ")[1].split("(")[0]
      break
  digest = hashlib.sha256(src.encode()).hexdigest()[:12]
  path = OUT / f"{name}__{digest}.c"
  if not path.exists():
    path.write_text(src)
    rows.append((name, digest, len(src.splitlines())))
  return _orig(self, src)
ClangCompiler.compile_cached = hooked

# The GDN decode shape: B=1, T=1, 32 v-heads x 128 head_v_dim.
x = Tensor.rand(1, 1, 32, 128).realize()
g = Tensor.rand(1, 1, 32, 128).realize()
w = Tensor.rand(128).realize()
d = 128
z = (x.rmsnorm(eps=1e-6 / d) / d ** 0.5).realize()          # model.py:826
y = (x.rmsnorm(eps=1e-6 / d) * g.sigmoid()).realize()        # model.py:894, sigmoid branch
s = (g.silu()).realize()                                     # the silu branch
r = (x * x).mean(-1).realize()                               # the reduce that feeds rmsnorm

print(f"{'kernel':<28}{'sha12':<14}{'lines':>6}")
for name, digest, n in sorted(rows):
  print(f"{name:<28}{digest:<14}{n:>6}")
print(f"\n{len(rows)} kernels dumped to {OUT}")
