"""Gated activation straight from the gate/up INT8 planes, in one pass.

The fused INT8 Linear normally dequantises its int32 planes to fp32 (`(float)raw * a * w`, contraction
off) and the graph then runs a separate gated-activation kernel over those fp32 halves. For gemma4's
FFN that is a second full pass over `128 x 24576` fp32 per wide block and `128 x 12288` per narrow
one, plus the fp32 write and re-read in between: measured 96.2 ms of a 541.7 ms prefill
(`prefill_split.py`: dequantise 48.3, `E_524288_3` 30.5, `rockchip_gelu_128_6144` 17.4).

This module does all of it in one pass: read the int32 plane, dequantise, apply the graph's own
`gelu_tanh`, write fp32. The saving is the fp32 intermediate, not the arithmetic.

Bit-exactness is by construction, and each part is already proven on its own:
  * the dequantise expression and its contraction are the fused Linear's own (`_fused_source`),
  * the activation body is `gelu_native`'s, proven 0/786432 against the graph at 128x6144,
  * so the composed kernel needs the contraction switch mid-file, exactly as the two emitted files do.

Plane layout, from the fused call's own dequantise (`raw[g*m*n + row*n + j]`):
  * `separate=False` (gemma4's 15 narrow blocks): one buffer, gate at `[0, half)`, up at
    `[half, 2*half)`; that is the `split_at` boundary, so the two halves are one call.
  * `separate=True` (gemma4's 20 wide blocks): the gate/up is tiled at the gate width, so the two
    halves are two plan outputs and therefore two buffers.

Callers must satisfy `supported()`.
"""
from __future__ import annotations

import platform
from dataclasses import replace

from tinygrad import Tensor, dtypes
from tinygrad.helpers import Target
from tinygrad.renderer.cstyle import ClangRenderer
from tinygrad.uop.ops import KernelInfo, Ops, ProgramInfo, UOp

_PROGRAMS: dict[tuple[int, int, bool], UOp] = {}
THREADS = 4

# The dequantise multiplies must not contract (the fused Linear's tail sets `fp contract(off)`), while
# the activation below is the same transcription `gelu_native` proves bitwise under clang's default.
_TYPES = r"""
typedef float F4 __attribute__((aligned(1), ext_vector_type(4)));
typedef int I4 __attribute__((aligned(1), ext_vector_type(4)));
/* The same exp2 the graph emits and `gelu_native` transcribes: same coefficients, same two-factor
   scaling, same clamp order. Copied rather than imported because `gelu_native._MATH` also carries
   `gl_row_range`, and thread_split keys its transform on the first function in a source, so including
   that file made it reprocess this kernel (measured: `gl_row_range` compiled 72 times per prefill,
   107 ms of residual against the 48 ms of activation it replaced). */
static inline F4 ft_exp2(F4 x) {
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
"""

# The dequantise multiplies must not contract (the fused Linear's tail sets `fp contract(off)`), while
# the activation below keeps clang's default, which is what the graph's own kernel is emitted under.
_DEQ = r"""
#pragma clang fp contract(off)
static inline F4 ft_dq4(const int *src, float a, const float *w) {
  I4 r = *(const I4 *)src;
  F4 v = __builtin_convertvector(r, F4);
  F4 av = (F4){a, a, a, a};
  return (v * av) * *(const F4 *)w;
}
#pragma clang fp contract(on)
"""

_ACT = r"""
/* `up * (gate / (1 + exp2(z)))` with the graph's folded constants. */
static inline F4 ft_act4(F4 g, F4 u) {
  F4 z = (g + (F4)0.044714998453855515f * g * g * g) * (F4)-2.302208185195923f;
  return u * (g / ((F4)1.0f + ft_exp2(z)));
}
"""


def _renderer() -> ClangRenderer:
  arch = {"amd64": "x86_64", "aarch64": "arm64"}.get(platform.machine().lower(), platform.machine())
  return ClangRenderer(Target("CPU", arch=arch + ",native", renderer="CLANG"))


def _pool_addr() -> int | None:
  try:
    import thread_split
    return thread_split.pool_address()
  except Exception:
    return None


def _body(rows: int, half: int, separate: bool, pw: int, addr: int | None, a_gate: int, a_up: int,
          blocked: bool = False) -> str:
  nparts = (2 * half if not separate else half) // pw
  ucol = "0" if separate else str(half)
  gb = "gate_raw"
  ub = "up_raw"
  # Two plane layouts reach this helper. The shipped body writes a part-blocked, row-major plane
  # (`part*pw*rows + row*pw + col%pw`). The SDK split-row body writes the DPU's native
  # `(n/4, rows, 4)` surface, whose part base is the same but whose within-part index is
  # `(col%pw)/4*rows*4 + row*4 + col%4`. Reading one as the other mixes rows (max |diff| 10.4 was
  # measured on the row-major mistake); `blocked` selects the SDK form.
  inner = (f"(long)(col % {pw}) / 4 * {rows} * 4 + (long)row * 4 + (col % 4)"
           if blocked else f"(long)row * {pw} + (col % {pw})")
  rowf = f"""
/* The plane buffer is part-blocked by core: the dequantise reads `raw + part*pw*rows + row*pw + j`,
   with `parts=((0,pw),(pw,pw),...)` for one call covering the whole tile. Addressing it as one
   row-major (rows, n) block mixes the parts (measured: max |diff| 10.4 against the control). */
static inline const int *ft_plane(const int *base, int row, int col) {{
  return base + (long)(col / {pw}) * {pw} * {rows} + {inner};
}}
static inline void ft_row(int row, float *out, const int *gate_raw, const int *up_raw,
                          const float *gate_scales, const float *up_scales,
                          const float *gate_w, const float *up_w) {{
  F4 *dst = (F4 *)(out + (long)row * {half});
  float ga = gate_scales[row], ua = up_scales[row];
  for (int j = 0; j < {half // 4}; j++) {{
    int col = 4 * j;
    const int *g = ft_plane({gb}, row, col);
    const int *u = ft_plane({ub}, row, col + {ucol});
    dst[j] = ft_act4(ft_dq4(g, ga, gate_w + col), ft_dq4(u, ua, up_w + col + {ucol}));
  }}
}}
"""
  inner = ("(long)(col % " + str(pw) + ") / 4 * " + str(rows) + " * 4 + (long)row * 4 + (col % 4)"
           if blocked else "(long)row * " + str(pw) + " + (col % " + str(pw) + ")")
  name = _name(rows, half, separate)
  dec = """
  float *out = *(float **)args;
  const int *gate_raw = *((const int **)args + 1);
  const int *up_raw = *((const int **)args + 2);
  const float *gate_w = *((const float **)args + 3);
  const float *up_w = *((const float **)args + 4);
"""
  dec_ctx = """
  float *out = (float *)ctx[0];
  const int *gate_raw = (const int *)ctx[1];
  const int *up_raw = (const int *)ctx[2];
  const float *gate_w = (const float *)ctx[5];
  const float *up_w = (const float *)ctx[6];
"""
  scale_decl = f"""  const float *gate_scales = (const float *){a_gate}ULL;
  const float *up_scales = (const float *){a_up}ULL;"""
  full = (f"  for (int row = 0; row < {rows}; row++)\n"
          f"    ft_row(row, out, gate_raw, up_raw, gate_scales, up_scales, gate_w, up_w);")
  if addr is None:
    entry = f"void {name}(void *args) {{{dec}{scale_decl}{full}\n}}"
  else:
    loop = (f"  for (int row = {rows} * group / {THREADS}; row < {rows} * (group + 1) / {THREADS}; row++)\n"
            f"    ft_row(row, out, gate_raw, up_raw, gate_scales, up_scales, gate_w, up_w);")
    entry = f"""
typedef void ft_fn(void **, int, int);
typedef int ft_dispatch(ft_fn *, void **, int);
static void {name}_part(void **ctx, int unused, int group) {{
  (void)unused;{dec_ctx}{scale_decl}{loop}
}}
void {name}(void *args) {{{dec}{scale_decl}  {{
    void *ctx[7];
    ctx[0] = (void *)out; ctx[1] = (void *)gate_raw; ctx[2] = (void *)up_raw;
    ctx[5] = (void *)gate_w; ctx[6] = (void *)up_w;
    /* The target must be loaded from memory, not materialised: a constant call never reaches the
       pool through jit_loader (measured on the same pattern in thread_split). */
    volatile unsigned long t[2];
    t[0] = {addr}ULL >> 32; t[1] = {addr}ULL & 0xFFFFFFFFUL;
    ft_dispatch *fp = (ft_dispatch *)((t[0] << 32) | t[1]);
    if (fp({name}_part, ctx, {THREADS}) != 0) {{{full}
    }}
  }}
}}"""
  return _TYPES + _DEQ + _ACT + rowf + entry


def _name(rows: int, half: int, separate: bool) -> str:
  return f"rockchip_ffn_tail_{rows}_{half}{'_sep' if separate else ''}"


def _build(out: UOp, gate_raw: UOp, up_raw: UOp, gate_w: UOp, up_w: UOp,
           rows: int, half: int, separate: bool, pw: int, a_gate: int, a_up: int,
           blocked: bool = False) -> UOp:
  name = _name(rows, half, separate)
  body = _body(rows, half, separate, pw, _pool_addr() if rows >= THREADS else None, a_gate, a_up, blocked)
  sink = UOp.sink(out, gate_raw, up_raw, gate_w, up_w, arg=KernelInfo(name))
  renderer = _renderer()
  info = replace(ProgramInfo.from_sink(sink, renderer.target), outs=(0,), ins=(1, 2, 3, 4))
  return UOp(Ops.PROGRAM, arg=info,
             src=(sink, UOp(Ops.LINEAR, src=(out, gate_raw, up_raw, gate_w, up_w)),
                  UOp(Ops.SOURCE, arg=body),
                  UOp(Ops.BINARY, arg=renderer.compiler.compile_cached(body))))


def supported(gate_raw: Tensor, up_raw: Tensor, rows: int, half: int, separate: bool) -> bool:
  want = (rows, half) if separate else (rows, 2 * half)
  return (gate_raw.device == "CPU" and up_raw.device == "CPU"
          and gate_raw.dtype is dtypes.i32 and up_raw.dtype is dtypes.i32
          and half % 4 == 0 and rows >= 1
          and tuple(gate_raw.shape) == want and tuple(up_raw.shape) == want)


def activation(gate_raw: Tensor, up_raw: Tensor, a_gate: int, a_up: int,
               gate_w: Tensor, up_w: Tensor, rows: int, half: int, separate: bool,
               pw: int = 4096, blocked: bool = False) -> Tensor:
    """`up * gelu_tanh(gate)` from the int32 planes, `(rows, half)` fp32."""
    if not supported(gate_raw, up_raw, rows, half, separate):
        raise ValueError(f"ffn_tail_native needs CPU int32 planes, got dev {gate_raw.device!r}/{up_raw.device!r} "
                         f"dtype {gate_raw.dtype!r}/{up_raw.dtype!r} shapes {tuple(gate_raw.shape)}/{tuple(up_raw.shape)} "
                         f"rows {rows} half {half}")
    out = Tensor.empty(rows * half, device="CPU", dtype=dtypes.float)
    return out.custom_kernel(
        gate_raw, up_raw, gate_w, up_w,
        fxn=lambda o, g, u, gw, uw: _build(o, g, u, gw, uw, rows, half, separate, pw, a_gate, a_up, blocked))[0] \
        .reshape(rows, half)
