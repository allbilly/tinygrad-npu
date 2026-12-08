"""Sparsity-aware fused FFN activation for Gemma3n's fused gate/up buffer.

`_sparse_ffn` computes, per row of the hidden width:

    mean = gate.mean(-1); std = (gate-mean).square().mean(-1).sqrt()
    gate = (gate - (mean + std*sparsity)).relu()
    out  = up * gelu_tanh(gate)

as several captured elementwise kernels. This kernel does the reductions and the activation in
one pass over a fused `(..., 2*half)` buffer (gate half, then up half), with the same exp2
polynomial the captured GELU emits (`gelu_native`'s `gl_exp2`).

Claimed for the multi-row prefill only: the single-row decode path is unmeasured and the captured
two-buffer form is already fast there. `sparsity` is baked per program (finite) or the threshold
is skipped entirely for the `-inf` blocks, matching `math.isfinite` in the model.
"""
from __future__ import annotations

import functools
import math
import platform
from dataclasses import replace
from pathlib import Path

from tinygrad import Tensor, dtypes
from tinygrad.helpers import Target
from tinygrad.renderer.cstyle import ClangRenderer
from tinygrad.uop.ops import KernelInfo, Ops, ProgramInfo, UOp
from kernels.cpu.gelu_native import _MATH as _GELU_MATH

THREADS = 4
_PROGRAMS: dict[tuple, UOp] = {}


def _renderer() -> ClangRenderer:
  arch = {"amd64": "x86_64", "aarch64": "arm64"}.get(platform.machine().lower(), platform.machine())
  return ClangRenderer(Target("CPU", arch=arch + ",native", renderer="CLANG"))


def _pool_ready() -> bool:
  try:
    import thread_split
    return thread_split.pool_ready()
  except Exception:
    return False


def _build(rows: int, half: int, sparsity: float, use_sparsity: bool) -> UOp:
  import thread_split
  name = f"rockchip_sparse_gelu_{rows}_{half}_{'s' if use_sparsity else 'n'}"
  thresh = (f"float th = mean + std*({sparsity!r}f);" if use_sparsity else "float th = 0.0f;")
  sub = ("float x = g - th;" if use_sparsity else "float x = g;")
  relu = "x = x > (F4)0 ? x : (F4)0;" if use_sparsity else ""
  part = f"""
static void {name}_part(void **ctx, int unused, int group) {{
  (void)unused;
  float *out = (float *)ctx[0];
  const float *in = (const float *)ctx[1];
  for (int row = {rows} * group / {THREADS}; row < {rows} * (group + 1) / {THREADS}; row++) {{
    const float *g = in + (long)row * 2 * {half};
    const float *u = g + {half};
    float *dst = out + (long)row * {half};
    /* The captured path reduces in fp32; this serial order differs at ~1e-6, which is the gate. */
    float sum = 0.0f;
    for (int j = 0; j < {half}; j++) sum += g[j];
    float mean = sum / {half};
    float var = 0.0f;
    for (int j = 0; j < {half}; j++) {{ float d = g[j] - mean; var += d * d; }}
    float std = __builtin_sqrtf(var / {half});
    {thresh}
    for (int j = 0; j < {half}; j += 4) {{
      F4 gv = *(const F4 *)(g + j);
      {sub.replace("float x = g - th;", "F4 x = gv - (F4){th,th,th,th};").replace("float x = g;", "F4 x = gv;")}
      {relu}
      F4 z = (x + (F4)0.044714998453855515f * x * x * x) * (F4)-2.302208185195923f;
      F4 r = x / ((F4)1.0f + gl_exp2(z));
      *(F4 *)(dst + j) = *(const F4 *)(u + j) * r;
    }}
  }}
}}
void {name}(void *args) {{
  void *ctx[2];
  ctx[0] = *(void **)args;
  ctx[1] = *((void **)args + 1);
  if (RK_DISPATCH({name}_part, ctx, {THREADS}) != 0)
    for (int g = 0; g < {THREADS}; g++) {name}_part(ctx, 0, g);
}}
"""
  body = _GELU_MATH + thread_split.POOL_PRELUDE + part
  sink = UOp.sink(UOp.placeholder((rows * half,), dtypes.float, 0), UOp.placeholder((rows * 2 * half,), dtypes.float, 1),
                  arg=KernelInfo(name))
  renderer = _renderer()
  info = replace(ProgramInfo.from_sink(sink, renderer.target), outs=(0,), ins=(1,), data_links=thread_split.DATA_LINKS)
  return UOp(Ops.PROGRAM, arg=info, src=(sink, UOp(Ops.LINEAR, src=sink.src),
                                         UOp(Ops.SOURCE, arg=body),
                                         UOp(Ops.BINARY, arg=renderer.compiler.compile_cached(body))))


def _rows(x: Tensor, half: int) -> int | None:
  dims = x.shape[:-1] if x.ndim > 1 else ()
  if not all(isinstance(d, int) for d in dims): return None
  n = 1
  for d in dims: n *= d
  return n


def supported(x: Tensor, half: int) -> bool:
  r = _rows(x, half)
  return (x.dtype is dtypes.float and x.device == "CPU" and half > 0 and half % 4 == 0
          and x.shape[-1] == 2 * half and r is not None and THREADS <= r <= 512)


def gated(gateup: Tensor, half: int, sparsity: float) -> Tensor | None:
  """`up * gelu_tanh(relu(gate - mean - std*sparsity))` from one `(..., 2*half)` buffer."""
  if not supported(gateup, half) or not _pool_ready(): return None
  rows = _rows(gateup, half)
  use = math.isfinite(sparsity)
  key = (rows, half, float(sparsity) if use else 0.0, use)
  if (prog := _PROGRAMS.get(key)) is None:
    _PROGRAMS[key] = prog = _build(rows, half, float(sparsity), use)
  out = Tensor.empty(rows * half, device=gateup.device, dtype=dtypes.float)
  ret = out.custom_kernel(gateup.contiguous(), fxn=lambda o, x: prog)[0]
  return ret.reshape(*gateup.shape[:-1], half)
