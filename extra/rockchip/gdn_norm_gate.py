"""Fused GDN norm + gate: one pass instead of five kernels.

`model.py:894` computes, per GDN block and token:

    z = (self.ssm_norm(core) * act(out_gate)).cast(fp16)      # then ssm_out(z) quantises

which the graph splits into five recurring kernels worth **9.268 ms** of host per token
(`r_16_32_4` x2 1.808, `E_8_32_4_4` 1.648, `E_2_16_32_4` x2 3.456, `E_1024_4` 1.688,
`E_8192_4` 0.668) — 33% of the whole host budget. Each is a separate pass over the same
(32 heads x 128) rows.

This module emits ONE kernel that computes, per row of 128:

    r = 1/sqrt(mean(x^2) + eps)
    out = fp16( x * r * w * act(g) )          act = silu or sigmoid

It is not bitwise equal to tinygrad's chain: the mean is accumulated in four lanes and reduced
horizontally, so the summation order differs (and `act` uses the same exp2 polynomial as attn.c,
not tinygrad's `sig`). Per the project rule that is a numerical change, so the gate is greedy token
parity (`decode_gate.py --greedy`, 16/16) with logit distance as a diagnostic — never bitwise.

Host check (no model, no NPU):

  python extra/rockchip/gdn_norm_gate.py
"""
from __future__ import annotations

import platform, sys

import numpy as np

from tinygrad import Tensor, dtypes
from tinygrad.helpers import Target
from tinygrad.renderer.cstyle import ClangRenderer
from tinygrad.uop.ops import KernelInfo, Ops, ProgramInfo, UOp
from dataclasses import replace

D_ = 128          # head_v_dim

_EXP2 = r"""
static inline float exp2_poly(float s) {
  return ((((((0.00015359208919107914f*(s)+0.0013392627006396651f)*(s)
    +0.009618384763598442f)*(s)+0.055503472685813904f)*(s)+0.24022644758224487f)*(s)
    +0.6931471824645996f)*(s)+1.0f);
}
static inline float exp2f_(float x) {
  float q = x < 0.0f ? x - 0.5f : x + 0.5f;
  int qi = (int)q;
  float s = x - (float)qi;
  union { float f; unsigned int i; } u;
  u.f = exp2_poly(s);
  u.i += (unsigned int)qi << 23;
  return u.f;
}
static inline float sigmoid_(float v) { return 1.0f / (1.0f + exp2f_(-v * 1.4426950408889634f)); }
"""


def source(rows: int, eps: float, silu: bool) -> str:
  # per-lane activation: gv is a 4-lane vector, sigmoid_ takes a scalar
  lane = (lambda i: f"(sigmoid_(gv[{i}]) * gv[{i}])") if silu else (lambda i: f"sigmoid_(gv[{i}])")
  act = ", ".join(lane(i) for i in range(4))
  return f"""#include <stddef.h>
typedef __fp16 H;
#define D {D_}
#define ROWS {rows}
typedef float F4 __attribute__((vector_size(16), aligned(1)));
{_EXP2}
void gdn_norm_gate(void *args) {{
  H *out = *(H **)args;
  const float *x = *((const float **)args + 1);
  const float *w = *((const float **)args + 2);
  const float *g = *((const float **)args + 3);
  for (int r = 0; r < ROWS; r++) {{
    const float *xr = x + (size_t)r * D;
    const float *gr = g + (size_t)r * D;
    F4 acc = (F4){{0, 0, 0, 0}};
    for (int d = 0; d < D; d += 4) {{
      F4 v = *(const F4 *)(xr + d);
      acc = acc + v * v;
    }}
    float s = (acc[0] + acc[1] + acc[2] + acc[3]) * (1.0f / (float)D) + {eps!r}f;
    float rinv = 1.0f / __builtin_sqrtf(s);
    H *o = out + (size_t)r * D;
    for (int d = 0; d < D; d += 4) {{
      F4 xv = *(const F4 *)(xr + d);
      F4 wv = *(const F4 *)(w + d);
      F4 gv = *(const F4 *)(gr + d);
      F4 y = xv * rinv * wv * (F4){{{act}}};
      o[d + 0] = (H)y[0]; o[d + 1] = (H)y[1]; o[d + 2] = (H)y[2]; o[d + 3] = (H)y[3];
    }}
  }}
}}"""


def _renderer() -> ClangRenderer:
  arch = {"amd64": "x86_64", "aarch64": "arm64"}.get(platform.machine().lower(), platform.machine())
  return ClangRenderer(Target("CPU", arch=arch + ",native", renderer="CLANG"))


_PROGRAM: dict[tuple[int, float, bool], UOp] = {}


def _program(rows: int, eps: float, silu: bool) -> UOp:
  key = (rows, eps, silu)
  if (prog := _PROGRAM.get(key)) is not None: return prog
  body = source(rows, eps, silu)
  out = UOp.placeholder((rows * D_,), dtypes.half, 0)
  x = UOp.placeholder((rows * D_,), dtypes.float, 1)
  w = UOp.placeholder((D_,), dtypes.float, 2)
  g = UOp.placeholder((rows * D_,), dtypes.float, 3)
  renderer = _renderer()
  sink = UOp.sink(out, x, w, g, arg=KernelInfo(f"gdn_norm_gate_{rows}_{'silu' if silu else 'sig'}"))
  info = replace(ProgramInfo.from_sink(sink, renderer.target), outs=(0,), ins=(1, 2, 3))
  _PROGRAM[key] = prog = UOp(Ops.PROGRAM, arg=info, src=(
      sink, UOp(Ops.LINEAR, src=(out, x, w, g)), UOp(Ops.SOURCE, arg=body),
      UOp(Ops.BINARY, arg=renderer.compiler.compile_cached(body))))
  return prog


def norm_gate(x: Tensor, weight: Tensor, gate: Tensor, eps: float, silu: bool) -> Tensor:
  """x/gate: (B, T, heads, D) float32; weight: (D,). Returns (B, T, heads*D) fp16."""
  heads = int(x.shape[2])
  rows = int(x.shape[0] * x.shape[1] * x.shape[2])
  out = Tensor.empty(rows * D_, device="CPU", dtype=dtypes.half)
  res = out.custom_kernel(x.contiguous().reshape(-1), weight.contiguous().reshape(-1),
                          gate.contiguous().reshape(-1),
                          fxn=lambda o, a, b, c: _program(rows, eps, silu))[0]
  return res.reshape(x.shape[0], x.shape[1], heads * D_)


def host_check() -> int:
  """Build the real kernel and compare it with a float32 numpy reference on random rows."""
  import ctypes, subprocess, tempfile, pathlib
  rows, silu, eps = 32, True, 1e-6
  d = pathlib.Path(tempfile.mkdtemp(prefix="gdn-ng-"))
  c, so = d / "k.c", d / "k.so"
  c.write_text(source(rows, eps, silu))
  r = subprocess.run(["clang", "-O2", "-shared", "-fPIC", "-Werror=incompatible-pointer-types",
                      "-o", str(so), str(c)], capture_output=True, text=True)
  assert r.returncode == 0, r.stderr[:1200]
  lib = ctypes.CDLL(str(so))
  lib.gdn_norm_gate.argtypes = [ctypes.c_void_p]

  rng = np.random.default_rng(3)
  x = (rng.standard_normal((rows, D_)).astype(np.float32) * 0.5)
  w = (rng.standard_normal(D_).astype(np.float32) * 0.1)
  g = (rng.standard_normal((rows, D_)).astype(np.float32))
  out = np.zeros((rows, D_), np.float16)
  args = (ctypes.c_void_p * 4)(out.ctypes.data, x.ctypes.data, w.ctypes.data, g.ctypes.data)
  lib.gdn_norm_gate(ctypes.cast(args, ctypes.c_void_p))

  # reference: the same expression in float32, numpy order
  xf = x.astype(np.float32)
  mean = (xf * xf).mean(-1, keepdims=True, dtype=np.float32)
  r = np.float32(1.0) / np.sqrt(mean + np.float32(eps))
  sig = (np.float32(1.0) / (np.float32(1.0) + np.exp(-g, dtype=np.float32)))
  ref = (xf * r * w * (sig * g)).astype(np.float16)

  diff = np.abs(out.astype(np.float32) - ref.astype(np.float32))
  scale = float(np.abs(ref.astype(np.float32)).max()) or 1.0
  exact = int((out == ref).sum())
  print(f"rows {rows} x {D_}, silu={silu}")
  print(f"  fp16 values equal to the numpy reference: {exact}/{out.size} ({100*exact/out.size:.2f}%)")
  print(f"  max|diff| {float(diff.max()):.6g}  ({100*float(diff.max())/scale:.3f}% of max)")
  print(f"  max rel  {float((diff/np.maximum(np.abs(ref.astype(np.float32)),1e-6)).max()):.4g}")
  # reduction stability: perturbing one row must move only that row's scale
  x2 = x.copy(); x2[0] += 1.0
  out2 = np.zeros_like(out)
  args2 = (ctypes.c_void_p * 4)(out2.ctypes.data, x2.ctypes.data, w.ctypes.data, g.ctypes.data)
  lib.gdn_norm_gate(ctypes.cast(args2, ctypes.c_void_p))
  moved = np.flatnonzero((out2 != out).any(1))
  print(f"  rows affected by perturbing row 0: {moved.tolist()}")
  return 0


if __name__ == "__main__":
  raise SystemExit(host_check())
