"""Numerics of `sparse_gelu_native` against the captured threshold + tanh-GELU path."""
import pathlib
import sys

import numpy as np

ROOT = pathlib.Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "extra/rockchip"))

import thread_split; thread_split.install()  # noqa: E402
from tinygrad import Tensor  # noqa: E402
from kernels.cpu import sparse_gelu_native as S  # noqa: E402


def case(rows, half, sparsity, seed=0):
  rng = np.random.default_rng(seed)
  gateup = (rng.standard_normal((rows, 2 * half)) * 0.5).astype(np.float32)
  t = Tensor(gateup).realize()
  gate, up = t[..., :half], t[..., half:]
  import math
  if math.isfinite(sparsity):
    mean = gate.mean(-1, keepdim=True)
    std = (gate - mean).square().mean(-1, keepdim=True).sqrt()
    gate = (gate - (mean + std * sparsity)).relu()
  ref = (gate.gelu(approximate="tanh") * up).numpy()
  got = S.gated(t, half, sparsity)
  assert got is not None, "not supported"
  diff = np.abs(got.numpy() - ref)
  rel = diff.max() / max(np.abs(ref).max(), 1e-9)
  print(f"rows={rows} half={half} sparsity={sparsity}: max_abs {diff.max():.3e} rel {rel:.3e} mean_abs {diff.mean():.3e}")
  assert diff.max() < 2e-4, diff.max()


case(8, 16, 1.6448535919189453)
case(8, 64, 1.6448535919189453)
case(8, 64, float("-inf"))
case(128, 64, 1.6448535919189453, seed=2)
print("sparse gelu numerics OK")
