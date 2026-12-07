"""Numerics and cost of `mla_native` against the fp32 formula it replaces.

Run: `DEV=CPU .venv/bin/python extra/rockchip/check_mla_native.py`
The kernel quantises weights and activations to int8, so the comparison is the Q8 error class,
not bitwise: the q8_experts gate measured 8.1e-3 / 9.3e-3 against the f16 gather matmul and
this prints ~1e-2 max relative. A model run is the arbiter for greedy output.
"""
import pathlib
import sys
import time

import numpy as np

ROOT = pathlib.Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "extra/rockchip"))
import thread_split; thread_split.install()

from tinygrad import Tensor, dtypes  # noqa: E402
from kernels.cpu import mla_native as M  # noqa: E402

rng = np.random.default_rng(0)
POS, CAP = 7, 16
H, NOPE, ROPE, KV, VH = 40, 64, 32, 256, 64
scale = 0.1
qn = rng.standard_normal((1, H, 1, NOPE)).astype(np.float32)
qr = rng.standard_normal((1, H, 1, ROPE)).astype(np.float32)
cache = np.zeros((1, 1, CAP, KV + ROPE), dtype=np.float32)
cache[:, :, :POS] = rng.standard_normal((1, 1, POS, KV + ROPE)).astype(np.float32)
kb = (rng.standard_normal((H, KV, NOPE)) * 0.05).astype(np.float16)
vb = (rng.standard_normal((H, VH, KV)) * 0.05).astype(np.float16)

t_qn, t_qr, t_cache = Tensor(qn), Tensor(qr), Tensor(cache)
t_kb, t_vb = Tensor(kb), Tensor(vb)
qa = t_qn @ t_kb.transpose(-1, -2)
q = qa.cat(t_qr, dim=-1)
k = t_cache[:, :, :POS]
v = k[..., :KV]
attn = (q @ k.transpose(-1, -2)) * scale
ref = ((attn.softmax(-1) @ v) @ t_vb.transpose(-1, -2)).reshape(1, 1, H * VH).numpy()

kbp, vbp = M.pack(kb, vb)
tkb, tvb = Tensor(kbp, dtype=dtypes.uint8), Tensor(vbp, dtype=dtypes.uint8)
scores = Tensor.empty(H * CAP, dtype=dtypes.float)
got = M.decode(t_qn, t_qr, t_cache, tkb, tvb, scale, POS, scores).numpy()

diff = np.abs(got - ref)
denom = np.abs(ref).max()
print(f"shapes ref {ref.shape} got {got.shape}")
print(f"max_abs {diff.max():.6f}  max_rel {diff.max()/denom:.6f}  ref_absmax {denom:.4f}  mean_abs {diff.mean():.6f}")

# cost per call, amortised over the same geometry the model uses (one layer)
for _ in range(3):
  out = M.decode(t_qn, t_qr, t_cache, tkb, tvb, scale, POS, scores)
  out.realize()
N = 200
tb = tr = 0.0
for _ in range(N):
  t0 = time.perf_counter()
  out = M.decode(t_qn, t_qr, t_cache, tkb, tvb, scale, POS, scores)
  t1 = time.perf_counter()
  out.realize()
  t2 = time.perf_counter()
  tb += t1 - t0; tr += t2 - t1
print(f"decode build {1000*tb/N:.3f} ms + realize {1000*tr/N:.3f} ms = {1000*(tb+tr)/N:.3f} ms/call at pos {POS}")
