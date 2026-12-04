"""tanh-GELU gate/up multiply as one float4 kernel, for the fused (single-buffer) layout.

Gemma4's `ffn_activation` is `gelu_tanh`, which `gated_activation` computes as
`up * gate.gelu(approximate="tanh")`. Two captured kernels carry it at prefill, and they are **not**
the same code:

| captured kernel | layout | calls | in-model | per element |
| --- | --- | --: | --: | --: |
| `E_128_1536_4` | gate/up halves of ONE 2*half buffer | 15 | 2.51 ms | **3.20 ns** |
| `E_524288_3` | gate and up in two buffers | 20 | 1.53 ms | **0.97 ns** |

Measured from the captured sources themselves (`bench_gelu_vec.py`, 12 paired runs, ABBA):

| geometry | captured | this kernel | ratio | bitwise |
| --- | --: | --: | --: | --- |
| 128x6144, fused stride 2*half | 12.49 ns/element | 5.34 | **2.34x** | yes, 0/786432 differ |
| 128x12288, two buffers | 3.67 ns/element | 5.31 | 0.69x | yes |

So the two-buffer form is already fast and is left alone; the fused form is 3.4x slower per element
for the same arithmetic and is what this module replaces. The difference is codegen, not algorithm:
the captured fused kernel expands the same degree-6 exp2 polynomial scalar-per-lane and leaves
vectorisation to clang's SLP pass, while the two-buffer one happens to be emitted flat with a 3-lane
upcast. The expression below is a transcription into vector types - same coefficients, same clamp
order, same `up * (gate / (1 + exp))` - and `bench_gelu_vec.py` proves it bitwise on the real
geometry, including the saturated and clamped branches.

`#pragma clang fp contract` is deliberately NOT set: the captured elementwise kernels compile with
clang's default (`-ffp-contract=on`), and turning contraction off here moved 44563 of 786432 outputs
by one ulp. Matching the emitted code means matching its contraction, not overriding it.

Callers must satisfy `supported()`: the graph's `gelu_tanh` path with a contiguous fp32 gate/up buffer
of width `2*half`.
"""
from __future__ import annotations

import platform
from dataclasses import replace
from pathlib import Path

from tinygrad import Tensor, dtypes
from tinygrad.helpers import Target
from tinygrad.renderer.cstyle import ClangRenderer
from tinygrad.uop.ops import KernelInfo, Ops, ProgramInfo, UOp

_PROGRAMS: dict[tuple[int, int], UOp] = {}
THREADS = 4


def _renderer() -> ClangRenderer:
    arch = {"amd64": "x86_64", "aarch64": "arm64"}.get(platform.machine().lower(), platform.machine())
    return ClangRenderer(Target("CPU", arch=arch + ",native", renderer="CLANG"))


def _pool_addr() -> int | None:
    try:
        import thread_split
        return thread_split.pool_address()
    except Exception:
        return None


_MATH = r"""
typedef float F4 __attribute__((aligned(1), ext_vector_type(4)));
typedef int I4 __attribute__((aligned(1), ext_vector_type(4)));
/* The same exp2 the graph emits and the reference's kernel uses: same coefficients, same two-factor
   scaling, same clamp order. Only the types are different. */
static inline F4 gl_exp2(F4 x) {
  I4 nan = x != x;
  F4 safe = ((x == (F4)__builtin_inff()) | (x == (F4)-__builtin_inff()) | nan) ? (F4)0 : x;
  I4 q = __builtin_convertvector(safe + (safe < 0 ? (F4)-.5f : (F4).5f), I4), q1 = q >> 1;
  F4 s = safe - __builtin_convertvector(q, F4);
  F4 y = ((((((((((((0.00015359208919107914f*s)+0.0013392627006396651f)*s)+0.009618384763598442f)*s)
      +0.055503472685813904f)*s)+0.24022644758224487f)*s)+0.6931471824645996f)*s)+1.0f)
      * __builtin_bit_cast(F4, (q1+127)<<23) * __builtin_bit_cast(F4, (q-q1+127)<<23);
  y = x >= 128 ? (F4)__builtin_inff() : y;
  y = x < -150 ? (F4)0 : y;
  return nan ? (F4)__builtin_nanf("") : y;
}
/* One row, float4 indices [j0, j1): the same expression `gl_row` runs over all of them. */
static inline void gl_row_range(int row, int half, float *out, const float *in, int j0, int j1) {
  const F4 *gate = (const F4 *)(in + (long)row * 2 * half);
  const F4 *up = (const F4 *)(in + (long)row * 2 * half + half);
  F4 *dst = (F4 *)(out + (long)row * half);
  for (int j = j0; j < j1; j++) {
    F4 g = gate[j];
    /* `-2.302208185195923f` is -2*sqrt(2/pi)*log2(e): the graph folds log2e into the constant and
       calls exp2, which is why the polynomial is fed the scaled value directly. */
    F4 z = (g + (F4)0.044714998453855515f * g * g * g) * (F4)-2.302208185195923f;
    dst[j] = up[j] * (g / ((F4)1.0f + gl_exp2(z)));
  }
}
/* One row: gate and up are halves of one contiguous row of 2*half floats. */
static inline void gl_row(int row, int half, float *out, const float *in) {
  gl_row_range(row, half, out, in, 0, half / 4);
}
"""

_POOL = """
typedef void gl_fn(void **, int, int);
typedef int gl_dispatch(gl_fn *, void **, int);
"""


def _build(out: UOp, x: UOp, rows: int, half: int) -> UOp:
    name = f"rockchip_gelu_{rows}_{half}"
    addr = _pool_addr() if rows >= THREADS else None
    if addr is None:
        body = _MATH + f"""
void {name}(void *args) {{
  float *out = *(float **)args;
  const float *in = *((const float **)args + 1);
  for (int row = 0; row < {rows}; row++) gl_row(row, {half}, out, in);
}}"""
    else:
        nvec = max(1, half // 4)
        loop = (f"  for (int j = {nvec} * group / {THREADS}; j < {nvec} * (group + 1) / {THREADS}; j++)\n"
                f"    gl_row_range(0, {half}, out, in, j * 4, (j + 1) * 4);"
                if rows < THREADS else
                f"  for (int row = {rows} * group / {THREADS}; row < {rows} * (group + 1) / {THREADS}; row++)\n"
                f"    gl_row(row, {half}, out, in);")
        body = _MATH + _POOL + f"""
static void {name}_part(void **ctx, int unused, int group) {{
  (void)unused;
  float *out = (float *)ctx[0];
  const float *in = (const float *)ctx[1];
{loop}
}}
void {name}(void *args) {{
  void *ctx[2];
  ctx[0] = *(void **)args;
  ctx[1] = *((void **)args + 1);
  /* The target must be loaded from memory, not materialised: a constant call never reaches the
     pool through jit_loader (measured on the same pattern in thread_split). */
  volatile unsigned long t[2];
  t[0] = {addr}ULL >> 32; t[1] = {addr}ULL & 0xFFFFFFFFUL;
  gl_dispatch *fp = (gl_dispatch *)((t[0] << 32) | t[1]);
  if (fp({name}_part, ctx, {THREADS}) != 0)
    for (int g = 0; g < {THREADS}; g++) {name}_part(ctx, 0, g);
}}"""
    sink = UOp.sink(out, x, arg=KernelInfo(name))
    renderer = _renderer()
    info = replace(ProgramInfo.from_sink(sink, renderer.target), outs=(0,), ins=(1,))
    return UOp(Ops.PROGRAM, arg=info,
               src=(sink, UOp(Ops.LINEAR, src=(out, x)),
                    UOp(Ops.SOURCE, arg=body),
                    UOp(Ops.BINARY, arg=renderer.compiler.compile_cached(body))))


def _program(out: UOp, x: UOp, rows: int, half: int) -> UOp:
    key = (rows, half)
    if (prog := _PROGRAMS.get(key)) is None:
        _PROGRAMS[key] = prog = _build(out, x, rows, half)
    return prog


def _rows(x: Tensor, half: int) -> int | None:
    dims = x.shape[:-1] if x.ndim > 1 else ()
    if not all(isinstance(d, int) for d in dims):
        return None
    n = 1
    for d in dims:
        n *= d
    return n


def supported(x: Tensor, half: int) -> bool:
    """Contiguous fp32 gate/up on CPU whose last dim is 2*half; leading dims are rows.

    Only the fused single-buffer layout is claimed: the two-buffer form is already 3.4x faster per
    element than this one was, so replacing it would lose (bench_gelu_vec.py: 0.69x).

    And only the multi-row (prefill) case: that is what was measured (2.34x at 128 rows). The
    single-row decode case is a different captured kernel with a different rate, and swiglu_native's
    own table shows the native form losing at some single-row widths (6144: 21.7 -> 29.1 us), so a
    decode claim here would be an extrapolation. Gemma4's decode row moved 11.307 -> 11.295 across
    the two runs, which is within noise and must not be read as either a win or a loss.
    """
    r = _rows(x, half)
    return (x.ndim >= 1 and x.dtype is dtypes.float and x.device == "CPU"
            and half > 0 and half % 4 == 0 and x.shape[-1] == 2 * half
            and r is not None and THREADS <= r <= 512)


def gated(gateup: Tensor, half: int) -> Tensor:
    """`up * gelu_tanh(gate)` from one contiguous `(..., 2*half)` buffer."""
    rows = _rows(gateup, half)
    if rows is None:
        raise RuntimeError("gelu_native.gated needs concrete leading dims")
    out = Tensor.empty(rows * half, device=gateup.device, dtype=dtypes.float)
    ret = out.custom_kernel(gateup, fxn=lambda o, x: _program(o, x, rows, half))[0]
    return ret.reshape(*gateup.shape[:-1], half)
