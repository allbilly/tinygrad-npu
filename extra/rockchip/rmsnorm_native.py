#!/usr/bin/env python3
"""RMSNorm (denominator + packed-weight apply) as one kernel.

The graph emits this as two kernels per call: `r_<n>_4` computes `sqrt(sum(x^2)/n + eps)` and
`E_<n>_4` applies `(x/denom) * w`, where `w` is read as fp16 and upcast. At 1024 wide and 4 calls per
layer that is pure dispatch, so one kernel does both --- with the graph's own arithmetic, in its own
order, to stay bitwise:

  acc = 0;  for i in 0..n/4: acc += (v0^2 + v1^2 + v2^2 + v3^2)
  r   = sqrtf(acc/n + eps);  out = (x / r) * (float)w[i]

  DEV=CPU python extra/rockchip/rmsnorm_native.py      # bitwise self-test against the graph
"""
from __future__ import annotations

import platform

from tinygrad import Tensor, UOp, dtypes
from tinygrad.helpers import Target, replace
from tinygrad.renderer.cstyle import ClangRenderer
from tinygrad.uop.ops import KernelInfo, Ops, ProgramInfo

THREADS = 4
_POOL = """
typedef void rn_fn(void **, int, int);
typedef int rn_dispatch(rn_fn *, void **, int);
"""

_SRC = r"""
typedef float F4 __attribute__((aligned(1), ext_vector_type(4)));
typedef __fp16 H;
static void rn_row(int n, float *out, const float *x, const H *w, float eps) {
  /* the graph accumulates into ONE scalar per iteration: `s += v0^2+v1^2+v2^2+v3^2`. Accumulating
     into a float4 and folding the lanes at the end is a different order and is not bitwise. */
  float s = 0.0f;
  /* The graph's emitted reduce is `s + a + b + c + d`, left-associative: every square is added to
     `s` in turn. Summing the four first and adding once is a different association and differs by
     1 ULP on most rows (measured 114/128 at 128x1024). Match the graph exactly. */
  for (int i = 0; i < n / 4; i++) {
    F4 v = ((const F4 *)x)[i];
    s += v[0] * v[0]; s += v[1] * v[1]; s += v[2] * v[2]; s += v[3] * v[3];
  }
  const float r = __builtin_sqrtf(s * (1.0f / (float)n) + eps);
  for (int i = 0; i < n / 4; i++) {
    F4 v = ((const F4 *)x)[i];
    F4 o;
    for (int j = 0; j < 4; j++) o[j] = (v[j] / r) * (float)w[i * 4 + j];
    ((F4 *)out)[i] = o;
  }
}
static void rn_part(void **ctx, int unused, int group) {
  (void)unused;
  float *out = (float *)ctx[0];
  const float *x = (const float *)ctx[1];
  const H *w = (const H *)ctx[2];
  const float eps = EPS_;
  const int rows = ROWS_;
  const int n = N_;
  for (int r = rows * group / THREADS; r < rows * (group + 1) / THREADS; r++)
    rn_row(n, out + (long)r * n, x + (long)r * n, w, eps);
}
void rnorm(void *args) {
  void *ctx[3];
  for (int i = 0; i < 3; i++) ctx[i] = *((void **)args + i);
  volatile unsigned long t[2];
  t[0] = POOL_ULL >> 32; t[1] = POOL_ULL & 0xFFFFFFFFUL;
  rn_dispatch *fp = (rn_dispatch *)((t[0] << 32) | t[1]);
  if (fp(rn_part, ctx, THREADS) != 0)
    for (int g = 0; g < THREADS; g++) rn_part(ctx, 0, g);
}
"""


def _renderer() -> ClangRenderer:
  arch = {"amd64": "x86_64", "aarch64": "arm64"}.get(platform.machine().lower(), platform.machine())
  return ClangRenderer(Target("CPU", arch=arch + ",native", renderer="CLANG"))


def _source(n: int, rows: int, eps: float, wide_w: bool = False) -> str:
  import thread_split
  src = _SRC.replace("N_", str(n)).replace("THREADS", str(THREADS))
  # Gemma4's per-head norm weights are fp32; a half weight would change the multiply.
  if wide_w: src = src.replace("typedef __fp16 H;", "typedef float H;")
  return (_POOL + src.replace("POOL_ULL", f"{thread_split.pool_address()}ULL")
          .replace("ROWS_", str(rows)).replace("EPS_", f"{eps!r}f"))


_PROGRAM: dict[tuple[int, int, bool], UOp] = {}


def _build(rows: int, n: int, eps_v: float, wide_w: bool = False) -> UOp:
  src = _source(n, rows, eps_v, wide_w)
  out = UOp.placeholder((rows * n,), dtypes.float, 0)
  x = UOp.placeholder((rows * n,), dtypes.float, 1)
  w = UOp.placeholder((n,), dtypes.float if wide_w else dtypes.half, 2)
  renderer = _renderer()
  sink = UOp.sink(out, x, w, arg=KernelInfo(f"rmsnorm_{n}"))
  info = replace(ProgramInfo.from_sink(sink, renderer.target), outs=(0,), ins=(1, 2))
  return UOp(Ops.PROGRAM, arg=info,
             src=(sink, UOp(Ops.LINEAR, src=(out, x, w)),
                  UOp(Ops.SOURCE, arg=src),
                  UOp(Ops.BINARY, arg=renderer.compiler.compile_cached(src))))


def _program(rows: int, n: int, eps: float, wide_w: bool = False) -> UOp:
  key = (rows, n, wide_w)
  if (prog := _PROGRAM.get(key)) is None:
    _PROGRAM[key] = prog = _build(rows, n, eps, wide_w)
  return prog


def supported(x: Tensor, w: Tensor) -> bool:
  if x.dtype is not dtypes.float or x.device != "CPU" or w.dtype not in (dtypes.half, dtypes.float):
    return False
  n = x.shape[-1]
  return isinstance(n, int) and n >= 4 and n % 4 == 0 and tuple(w.shape) == (n,)


CALLS = 0   # fused-norm kernel builds; an A/B arm uses it to prove the mechanism fired


def norm(x: Tensor, w: Tensor, eps: float) -> Tensor:
  global CALLS
  CALLS += 1
  n, lead = x.shape[-1], x.shape[:-1]
  rows = 1
  for d in lead: rows *= d
  # The model traces inside a @function capture, where device use is disallowed; the allocation is
  # the same scoped escape the fused Linear plans use (`_raw_view`/`_device`).
  from tinygrad.helpers import ALLOW_DEVICE_USAGE, Context
  with Context(ALLOW_DEVICE_USAGE=1):
    out = Tensor.empty(rows * n, device="CPU", dtype=dtypes.float).custom_kernel(
        x.contiguous().reshape(rows * n), w.contiguous(),
        fxn=lambda o, a, b: _program(rows, n, eps, w.dtype is dtypes.float))[0]
  return out.reshape(*lead, n)


def norm_noweight(x: Tensor, eps: float) -> Tensor:
  """`x.rmsnorm(eps)` with no weight: a ones weight makes the multiply exact (x*1.0f)."""
  n = x.shape[-1]
  ones = Tensor.ones(n, dtype=dtypes.half).contiguous()
  return norm(x, ones, eps)


if __name__ == "__main__":
  import sys, numpy as np
  import pathlib
  sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
  import thread_split; thread_split.install()
  rng = np.random.default_rng(3)
  for rows, n, wdt in ((1, 1024, 'half'), (128, 1024, 'half'), (1, 2048, 'half'), (2048, 256, 'half'),
                       (128, 256, 'half'), (2048, 256, 'float'), (128, 256, 'float'), (2048, 256, 'none')):
    x = (rng.standard_normal((rows, n)) * 0.7).astype(np.float32)
    wf = (rng.standard_normal(n) * 0.5 + 1).astype(np.float32)
    wh = wf if wdt == 'float' else wf.astype(np.float16)
    # the graph's own steps: rmsnorm, then multiply by the weight (or no weight)
    ref = Tensor(x).rmsnorm(eps=1e-6) if wdt == 'none' else (
        Tensor(x).rmsnorm(eps=1e-6) * Tensor(wh).cast(dtypes.float).reshape(1, n))
    ref = ref.numpy()
    got = (norm_noweight(Tensor(x), 1e-6) if wdt == 'none' else norm(Tensor(x), Tensor(wh), 1e-6)).numpy()
    same = np.array_equal(ref.view(np.uint32), got.view(np.uint32))
    print(f"rows {rows} n {n} w={wdt}: bitwise {same}  max rel {np.abs(ref-got).max()/max(np.abs(ref).max(),1e-9):.2e}")
    if not same: raise SystemExit(1)
  print("PASS")
