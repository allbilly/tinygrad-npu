"""Gate/up silu-multiply as one float4 kernel, replacing the emitted scalar-per-lane expression.

The prefill swiglu (`E_128_1536_4`) measured **55.9 ms** over 24 calls at 2.33 ms/call, while the
reference's fused `rockchip_int8_swiglu_pack` does strictly more per element (dequantise + silu +
quantise) in **1.10 ms/call**. The difference is not the algorithm: the emitted C expands the *same*
degree-6 exp2 polynomial with the same coefficients and the same bit-trick scaling, but
scalar-per-lane, leaving vectorisation to clang's SLP pass. The same expression written with
`float4`/`int4` measures **2.55x faster** and is **bitwise identical** on the real geometry
(`bench_swiglu_vec.py`: 9.105 -> 3.573 ms/call serial, max|diff| 0.0, 128 x 6144).

So this is a transcription of the graph's own arithmetic into vector types, not a different
algorithm and not a fusion: it reads the same contiguous `[rows, 2*half]` gate/up tensor the fused
Linear already produced and writes `[rows, half]`, with the row loop split four ways through the
shared pool when there are rows to split.

Callers must satisfy `supported()`: the graph's default gated activation is
`gate * (gate*alpha).sigmoid() * (up+up_bias)` with `alpha == 1`, no clamp, no bias and no `situ`.
"""
from __future__ import annotations

import platform
from dataclasses import replace
from pathlib import Path

from tinygrad import Tensor, dtypes
from tinygrad.helpers import Target
from tinygrad.renderer.cstyle import ClangRenderer
from tinygrad.uop.ops import KernelInfo, Ops, ProgramInfo, UOp

_HERE = Path(__file__).resolve().parent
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
static inline F4 sw_exp2(F4 x) {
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
/* One row: gate and up are halves of one contiguous row of 2*half floats. */
static inline void sw_row(int row, int half, float *out, const float *in) {
  const F4 *gate = (const F4 *)(in + (long)row * 2 * half);
  const F4 *up = (const F4 *)(in + (long)row * 2 * half + half);
  F4 *dst = (F4 *)(out + (long)row * half);
  for (int j = 0; j < half / 4; j++) {
    F4 g = gate[j];
    F4 d = (F4)1.0f + sw_exp2(g * (F4)-1.4426950216293335f);
    dst[j] = (g / d) * up[j];
  }
}
"""

_POOL = """
typedef void sw_fn(void **, int, int);
typedef int sw_dispatch(sw_fn *, void **, int);
"""


def _build(out: UOp, x: UOp, rows: int, half: int) -> UOp:
    name = f"rockchip_swiglu_{rows}_{half}"
    addr = _pool_addr() if rows >= THREADS else None
    if addr is None:
        body = _MATH + f"""
void {name}(void *args) {{
  float *out = *(float **)args;
  const float *in = *((const float **)args + 1);
  for (int row = 0; row < {rows}; row++) sw_row(row, {half}, out, in);
}}"""
    else:
        body = _MATH + _POOL + f"""
static void {name}_part(void **ctx, int unused, int group) {{
  (void)unused;
  float *out = (float *)ctx[0];
  const float *in = (const float *)ctx[1];
  for (int row = {rows} * group / {THREADS}; row < {rows} * (group + 1) / {THREADS}; row++)
    sw_row(row, {half}, out, in);
}}
void {name}(void *args) {{
  void *ctx[2];
  ctx[0] = *(void **)args;
  ctx[1] = *((void **)args + 1);
  /* The target must be loaded from memory, not materialised: a constant call never reaches the
     pool through jit_loader (measured on the same pattern in thread_split). */
  volatile unsigned long t[2];
  t[0] = {addr}ULL >> 32; t[1] = {addr}ULL & 0xFFFFFFFFUL;
  sw_dispatch *fp = (sw_dispatch *)((t[0] << 32) | t[1]);
  if (fp({name}_part, ctx, {THREADS}) != 0)
    for (int g = 0; g < {THREADS}; g++) {name}_part(ctx, 0, g);
}}"""
    renderer = _renderer()
    sink = UOp.sink(out, x, arg=KernelInfo(name))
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
    """Product of the leading dims, or None when a leading dim is not a concrete int."""
    dims = x.shape[:-1] if x.ndim > 1 else ()
    if not all(isinstance(d, int) for d in dims):
        return None
    n = 1
    for d in dims: n *= d
    return n


def supported(x: Tensor, half: int) -> bool:
    """Contiguous fp32 gate/up on CPU whose last dim is 2*half; leading dims are rows.

    The graph hands this a 3-D `(batch, tokens, 2*half)` tensor at prefill and a 2-D one at decode,
    so the row count is the product of the leading dims, exactly as the emitted elementwise kernel
    folds them.
    """
    r = _rows(x, half)
    # Single-row eligibility is decided by width, because the emitted kernel this replaces is not the
    # same code at every width. Measured per call, 24 calls each, same expression, bitwise equal:
    #   half=3584 (0.8B): graph 42.1 us  -> native 16.5 us   (native 2.5x faster)
    #   half=6144 (2B)  : graph 21.7 us  -> native 29.1 us   (native 1.3x slower)
    # So the graph's own emission is 3x better per element at 6144 and 2.5x worse at 3584; there is no
    # shape-independent answer, and the threshold sits between the two measured widths. Multi-row
    # (prefill) always wins because the row loop can be shared.
    # Single-row widths where the native kernel beats the graph's own emission, measured in-model from
    # `probe_decode_sites.py` (graph us/call -> native):
    #   5632 (TinyLlama)      66 -> ~26   [E_1408_4 1.45 -> swiglu_1_5632 0.57 ms/step; ids unchanged]
    #   4864 (Qwen2-0.5B)     57         [E_1216_4 1.371 ms/step]
    #   8960 (Qwen2.5-1.5B)  105         [E_2240_4 2.935 ms/step]
    # The 6144 measurement below is a different width whose graph emission is 3x better per element, so
    # a single threshold cannot express this: names are added as they are measured.
    single_ok = half <= 4096 or half in (4864, 5632, 8960)
    return (x.ndim >= 1 and x.dtype is dtypes.float and x.device == "CPU"
            and half > 0 and half % 4 == 0 and x.shape[-1] == 2 * half
            and r is not None and 1 <= r <= 512 and (r >= THREADS or single_ok))


def gated(gateup: Tensor, half: int) -> Tensor:
    if not supported(gateup, half):
        raise ValueError(f"native swiglu needs contiguous fp32 [..., {2*half}] on CPU, got "
                         f"{gateup.shape} {gateup.dtype} {gateup.device}")
    lead, rows = gateup.shape[:-1], _rows(gateup, half)
    if rows is None: raise ValueError("native swiglu needs concrete leading dims")
    x = gateup.contiguous().reshape(rows * 2 * half)
    out = Tensor.empty(rows * half, device="CPU", dtype=dtypes.float).custom_kernel(
        x, fxn=lambda o, i: _program(o, i, rows, half))[0]
    return out.reshape(*lead, half)
