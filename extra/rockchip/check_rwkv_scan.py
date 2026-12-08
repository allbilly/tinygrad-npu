"""Numerics of `rwkv_scan_native` against a numpy replay of the generic per-token loop."""
import pathlib
import sys

import numpy as np

ROOT = pathlib.Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "extra/rockchip"))

from tinygrad import Tensor  # noqa: E402
from kernels.cpu import rwkv_scan_native as S  # noqa: E402


def reference(r, k, v, decay, corr, unit, state, start, rows, weight, norm):
  # state is [j, c]: j = value dim, c = key dim, exactly as the model's generic loop uses it.
  b, cap, h, w = r.shape
  st = state.copy()
  out = np.zeros((b, cap, h, w), dtype=np.float32)
  for bi in range(b):
    for hi in range(h):
      for t in range(rows):
        pred = (st[bi, hi] * unit[bi, t, hi][None, :] * weight[hi][None, :]).sum(-1) / norm[bi, t, hi, 0]
        st[bi, hi] = (st[bi, hi] * decay[bi, t, hi][None, :]
                      - pred[:, None] * corr[bi, t, hi][None, :]
                      + v[bi, t, hi][:, None] * k[bi, t, hi][None, :])
        out[bi, t, hi] = (st[bi, hi] * r[bi, t, hi][None, :]).sum(-1)
  return out, st


def case(b, cap, h, w, start, rows, seed=0):
  rng = np.random.default_rng(seed)
  f = lambda *s: rng.standard_normal(s).astype(np.float32) * 0.2
  r, k, v, decay, rate = f(b, cap, h, w), f(b, cap, h, w), f(b, cap, h, w), rng.uniform(0.5, 0.99, (b, cap, h, w)).astype(np.float32), f(b, cap, h, w)
  unit = f(b, cap, h, w)
  weight = f(h, w)
  norm = np.abs(f(b, cap, h, 1)) + 0.5
  state = f(b, h, w, w)
  if start == 0: state = np.zeros_like(state)   # start=0 is the kernel's documented reset
  # The ordered path takes the full correction `kk*a`, not the raw rate.
  corr = unit * weight[None, None, :, :] / norm * rate
  want_out, want_state = reference(r, k, v, decay, corr, unit, state, start, rows, weight, norm)
  t = lambda a: Tensor(a).realize()
  ts = t(state)
  got = S.rwkv_scan(t(r), t(k), t(v), t(decay), t(rate), t(unit), ts, start, rows,
                    prediction_key=t(unit), prediction_weight=t(weight), prediction_norm=t(norm),
                    correction_key=t(corr))
  got_out = got.numpy()
  got_state = ts.numpy()
  do = np.abs(got_out - want_out).max()
  ds = np.abs(got_state - want_state).max()
  scale = max(np.abs(want_out).max(), np.abs(want_state).max())
  print(f"b={b} cap={cap} h={h} w={w} start={start} rows={rows}: out {do:.3e} state {ds:.3e} rel {max(do,ds)/scale:.3e}")
  assert do < 1e-5 and ds < 1e-5, (do, ds)


case(1, 8, 2, 8, 3, 4)
case(1, 16, 2, 64, 5, 7)
case(2, 4, 3, 4, 0, 4, seed=1)
print("rwkv scan numerics OK")
