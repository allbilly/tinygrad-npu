import pathlib, sys
import numpy as np
ROOT = pathlib.Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "extra/rockchip"))
import thread_split; thread_split.install()
from tinygrad import Tensor
from kernels.cpu import side_chain_native as S

def case(b, t, layers, width, dim, seed=0):
  rng = np.random.default_rng(seed)
  proj = (rng.standard_normal((b, t, layers, width)) * 0.5).astype(np.float32)
  ident = (rng.standard_normal((b, t, layers, width)) * 0.5).astype(np.float32)
  w = rng.uniform(0.5, 1.5, (width,)).astype(np.float32)
  eps = 1e-6
  tp, ti, tw = Tensor(proj).realize(), Tensor(ident).realize(), Tensor(w).realize()
  import math
  x = (tp / math.sqrt(dim))
  mean = x.square().mean(-1, keepdim=True)
  ref = ((x * (mean + eps).rsqrt() * tw) + ti * math.sqrt(width)) / math.sqrt(2)
  got = S.chain(tp, ti, tw, dim, eps)
  assert got is not None
  d = np.abs(got.numpy() - ref.numpy())
  rel = d.max() / max(np.abs(ref.numpy()).max(), 1e-9)
  print(f"b={b} t={t} layers={layers} w={width} dim={dim}: max_abs {d.max():.3e} rel {rel:.3e}")
  assert d.max() < 1e-5, d.max()

case(1, 8, 4, 256, 2048)
case(1, 128, 30, 256, 2048, seed=1)
print("side chain numerics OK")
