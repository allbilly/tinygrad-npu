"""Fused per-layer side chain for Gemma3n's prefill.

`_side_inputs` currently computes, for every block's 256-wide row of the per-layer stream:

    projected = per_layer_proj_norm(per_layer_model_proj(x) / sqrt(dim))
    identity  = per_layer_token_embd(ids) * sqrt(side_dim)
    side      = (projected + identity) / sqrt(2)

as a divide, an RMSNorm (two passes plus the weight), a scale, an add and another divide, over
`rows = batch*tokens*blocks` rows. Zeroing the whole chain moves a 128-token TTFT by 59 ms
(`noside`, 2694 -> 2635), so this kernel closes the host part of that site in one pass: it takes
the projection output, the RMS weight and the gathered identity rows, and writes `side`.

Prefill only (rows large enough to pay); decode keeps the graph.
"""
from __future__ import annotations

import functools
import math
import platform
from dataclasses import replace

from tinygrad import Tensor, dtypes
from tinygrad.helpers import Target
from tinygrad.renderer.cstyle import ClangRenderer
from tinygrad.uop.ops import KernelInfo, Ops, ProgramInfo, UOp

_PROGRAMS: dict[tuple, UOp] = {}
THREADS = 4


def _renderer() -> ClangRenderer:
  arch = {"amd64": "x86_64", "aarch64": "arm64"}.get(platform.machine().lower(), platform.machine())
  return ClangRenderer(Target("CPU", arch=arch + ",native", renderer="CLANG"))


def _pool_ready() -> bool:
  try:
    import thread_split
    return thread_split.pool_ready()
  except Exception:
    return False


def _build(rows: int, width: int, dim: int, side_dim: int, eps: float) -> UOp:
  import thread_split
  name = f"rockchip_side_chain_{rows}_{width}"
  body = thread_split.POOL_PRELUDE + f"""
static void {name}_part(void **ctx, int unused, int group) {{
  (void)unused;
  float *out = (float *)ctx[0];
  const float *proj = (const float *)ctx[1];
  const float *weight = (const float *)ctx[2];
  const float *ident = (const float *)ctx[3];
  for (int row = {rows} * group / {THREADS}; row < {rows} * (group + 1) / {THREADS}; row++) {{
    const float *p = proj + (long)row * {width};
    const float *e = ident + (long)row * {width};
    float *dst = out + (long)row * {width};
    float ss = 0.0f;
    for (int j = 0; j < {width}; j++) {{ float v = p[j] / {math.sqrt(dim)!r}f; ss += v * v; }}
    float inv = 1.0f / __builtin_sqrtf(ss / {width} + {eps!r}f);
    for (int j = 0; j < {width}; j++)
      dst[j] = ((p[j] / {math.sqrt(dim)!r}f) * inv * weight[j] + e[j] * {math.sqrt(side_dim)!r}f)
               * {1.0/math.sqrt(2.0)!r}f;
  }}
}}
void {name}(void *args) {{
  void *ctx[4];
  for (int i = 0; i < 4; i++) ctx[i] = *((void **)args + i);
  if (RK_DISPATCH({name}_part, ctx, {THREADS}) != 0)
    for (int g = 0; g < {THREADS}; g++) {name}_part(ctx, 0, g);
}}
"""
  outs = [UOp.placeholder((rows * width,), dtypes.float, i) for i in range(4)]
  sink = UOp.sink(*outs, arg=KernelInfo(name))
  renderer = _renderer()
  info = replace(ProgramInfo.from_sink(sink, renderer.target), outs=(0,), ins=(1, 2, 3),
                 data_links=thread_split.DATA_LINKS)
  return UOp(Ops.PROGRAM, arg=info, src=(sink, UOp(Ops.LINEAR, src=tuple(outs)),
                                         UOp(Ops.SOURCE, arg=body),
                                         UOp(Ops.BINARY, arg=renderer.compiler.compile_cached(body))))


def supported(proj: Tensor, ident: Tensor, weight: Tensor, dim: int) -> bool:
  return (proj.dtype is dtypes.float and proj.device == "CPU" and proj.ndim == 4
          and ident.shape == proj.shape and weight.shape == (proj.shape[-1],)
          and proj.shape[0] * proj.shape[1] * proj.shape[2] >= THREADS and proj.shape[-1] % 4 == 0)


def chain(proj: Tensor, ident: Tensor, weight: Tensor, dim: int, eps: float = 1e-6) -> Tensor | None:
  """`(rms(proj/sqrt(dim))*weight + ident*sqrt(width))/sqrt(2)` over the last dim."""
  if not supported(proj, ident, weight, dim) or not _pool_ready(): return None
  b, t, layers, width = proj.shape
  rows = b * t * layers
  key = (rows, width, dim, float(eps))
  if (prog := _PROGRAMS.get(key)) is None:
    _PROGRAMS[key] = prog = _build(rows, width, dim, width, float(eps))
  out = Tensor.empty(b, t, layers, width, device=proj.device, dtype=dtypes.float)
  ret = out.custom_kernel(proj.contiguous(), weight.contiguous(), ident.contiguous(),
                          fxn=lambda o, p, w, e: prog)[0]
  return ret.reshape(b, t, layers, width)
