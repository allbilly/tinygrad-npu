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
/* One row, float4 indices [j0, j1): the same expression `sw_row` runs over all of them. */
static inline void sw_row_range(int row, int half, float *out, const float *in, int j0, int j1) {
  const F4 *gate = (const F4 *)(in + (long)row * 2 * half);
  const F4 *up = (const F4 *)(in + (long)row * 2 * half + half);
  F4 *dst = (F4 *)(out + (long)row * half);
  for (int j = j0; j < j1; j++) {
    F4 g = gate[j];
    F4 d = (F4)1.0f + sw_exp2(g * (F4)-1.4426950216293335f);
    dst[j] = (g / d) * up[j];
  }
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

def _build(out: UOp, x: UOp, rows: int, half: int) -> UOp:
    import thread_split
    name = f"rockchip_swiglu_{rows}_{half}"
    # Always take the pool: the `rows < THREADS` arm below splits the float4 lane loop, which is the
    # decode case (rows == 1). Gating on `rows >= THREADS` disabled the pool exactly when that arm was
    # needed, so decode ran the whole 2*half serial: measured 23.1 us/call at half=4864 over 24 layers
    # in the qwen2-05b decode census, against the lane-split arm the code already contains.
    if not thread_split.pool_ready():
        body = _MATH + f"""
void {name}(void *args) {{
  float *out = *(float **)args;
  const float *in = *((const float **)args + 1);
  for (int row = 0; row < {rows}; row++) sw_row(row, {half}, out, in);
}}"""
    else:
        # A single row cannot be split by row (all four helpers would run the same full loop and
        # three would idle), and the measured cost of that is 26 us per decode call against the
        # prefill kernel's 1.2 ns/element. Split the float4 lane loop instead: each helper owns a
        # disjoint slice of `half/4` and every element's arithmetic is untouched, so it is bitwise.
        nvec = max(1, half // 4)
        loop = (f"  for (int row = 0; row < {rows}; row++)\n"
                f"    for (int j = {nvec} * group / {THREADS}; j < {nvec} * (group + 1) / {THREADS}; j++)\n"
                f"      sw_row_range(row, {half}, out, in, j, j + 1);"
                if rows < THREADS else
                f"  for (int row = {rows} * group / {THREADS}; row < {rows} * (group + 1) / {THREADS}; row++)\n"
                f"    sw_row(row, {half}, out, in);")
        body = _MATH + thread_split.POOL_PRELUDE + f"""
static void {name}_part(void **ctx, int unused, int group) {{
  (void)unused;
  float *out = (float *)ctx[0];
  const float *in = (const float *)ctx[1];
{loop}}}
void {name}(void *args) {{
  void *ctx[2];
  ctx[0] = *(void **)args;
  ctx[1] = *((void **)args + 1);
  if (RK_DISPATCH({name}_part, ctx, {THREADS}) != 0)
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


def _shape_ok(x: Tensor, half: int, min_rows: int) -> bool:
    r = _rows(x, half)
    return (x.ndim >= 1 and x.dtype is dtypes.float and x.device == "CPU"
            and isinstance(half, int) and half > 0 and half % 4 == 0 and x.shape[-1] == 2 * half
            and r is not None and min_rows <= r <= 512)


def supported(x: Tensor, half: int) -> bool:
    """Contiguous fp32 gate/up on CPU whose last dim is 2*half; leading dims are rows.

    The graph hands this a 3-D `(batch, tokens, 2*half)` tensor at prefill and a 2-D one at decode,
    so the row count is the product of the leading dims, exactly as the emitted elementwise kernel
    folds them.
    """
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
    return _shape_ok(x, half, 1 if single_ok else THREADS)


#: Widths a per-block install has measured at 0 differing values. `supported`'s allowlist is the
#: graph-vs-native speed measurement for the *global* path; this list is the explicit-install list,
#: so a new geometry has to be added here with its own check (ChatGLM3 13696, MiniCPM4 4096).
INSTALLED_HALVES = (4096, 13696)


def supported_any(x: Tensor, half: int) -> bool:
    """The single-buffer layout for a geometry the caller installs explicitly.

    ChatGLM3: half=13696 at one row measured 0 differing and ~16 us/call against the graph's 174 us.
    MiniCPM4: half=4096 (one 8192-wide gate|up buffer) is already the global path's kernel
    (`rockchip_swiglu_1_4096`); the per-block install pins the same kernel for decode.
    """
    return half in INSTALLED_HALVES and _shape_ok(x, half, 1)


_MATH2 = r"""
typedef float F4 __attribute__((aligned(1), ext_vector_type(4)));
typedef int I4 __attribute__((aligned(1), ext_vector_type(4)));
/* the same exp2 `_MATH` uses, and the same `(g / d) * up` per lane */
static inline F4 sw2_exp2(F4 x) {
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
static void sw2_row(int row, int half, float *out, const float *gate, const float *up) {
  const F4 *g4 = (const F4 *)(gate + (long)row * half);
  const F4 *u4 = (const F4 *)(up + (long)row * half);
  F4 *dst = (F4 *)(out + (long)row * half);
  for (int j = 0; j < half / 4; j++) {
    F4 g = g4[j];
    F4 d = (F4)1.0f + sw2_exp2(g * (F4)-1.4426950216293335f);
    dst[j] = (g / d) * u4[j];
  }
}
/* The decode arm: rows < THREADS cannot be split by row, so each helper owns a disjoint slice of the
   float4 lane loop. Same `(g/d)*u` per lane, so still bitwise. */
static inline void sw2_row_range(int row, int half, float *out, const float *gate, const float *up, int j0, int j1) {
  const F4 *g4 = (const F4 *)(gate + (long)row * half);
  const F4 *u4 = (const F4 *)(up + (long)row * half);
  F4 *dst = (F4 *)(out + (long)row * half);
  for (int j = j0; j < j1; j++) {
    F4 g = g4[j];
    F4 d = (F4)1.0f + sw2_exp2(g * (F4)-1.4426950216293335f);
    dst[j] = (g / d) * u4[j];
  }
}
"""

def _build2(rows: int, half: int) -> UOp:
  """gate and up in their own buffers, so the caller never has to cat them into one."""
  import thread_split
  name = f"rockchip_swiglu2_{rows}_{half}"
  if not thread_split.pool_ready():
    body = _MATH2 + f"""
void {name}(void *args) {{
  float *out = *(float **)args;
  const float *gate = *((const float **)args + 1);
  const float *up = *((const float **)args + 2);
  for (int row = 0; row < {rows}; row++) sw2_row(row, {half}, out, gate, up);
}}"""
  elif rows >= THREADS:
    body = _MATH2 + thread_split.POOL_PRELUDE + f"""
static void {name}_part(void **ctx, int unused, int group) {{
  (void)unused;
  float *out = (float *)ctx[0];
  const float *gate = (const float *)ctx[1];
  const float *up = (const float *)ctx[2];
  for (int row = {rows} * group / {THREADS}; row < {rows} * (group + 1) / {THREADS}; row++)
    sw2_row(row, {half}, out, gate, up);
}}
void {name}(void *args) {{
  void *ctx[3];
  ctx[0] = *(void **)args;
  ctx[1] = *((void **)args + 1);
  ctx[2] = *((void **)args + 2);
  if (RK_DISPATCH({name}_part, ctx, {THREADS}) != 0)
    for (int g = 0; g < {THREADS}; g++) {name}_part(ctx, 0, g);
}}"""
  else:
    # Decode: every row is one row. Split the lane loop instead of the row loop; the partition is
    # disjoint in `j` and the arithmetic per lane is untouched, so the result stays bitwise.
    nvec = max(1, half // 4)
    body = _MATH2 + thread_split.POOL_PRELUDE + f"""
static void {name}_part(void **ctx, int unused, int group) {{
  (void)unused;
  float *out = (float *)ctx[0];
  const float *gate = (const float *)ctx[1];
  const float *up = (const float *)ctx[2];
  for (int row = 0; row < {rows}; row++)
    for (int j = {nvec} * group / {THREADS}; j < {nvec} * (group + 1) / {THREADS}; j++)
      sw2_row_range(row, {half}, out, gate, up, j, j + 1);
}}
void {name}(void *args) {{
  void *ctx[3];
  ctx[0] = *(void **)args;
  ctx[1] = *((void **)args + 1);
  ctx[2] = *((void **)args + 2);
  if (RK_DISPATCH({name}_part, ctx, {THREADS}) != 0)
    for (int g = 0; g < {THREADS}; g++) {name}_part(ctx, 0, g);
}}"""
  renderer = _renderer()
  out = UOp.placeholder((rows * half,), dtypes.float, 0)
  ga = UOp.placeholder((rows * half,), dtypes.float, 1)
  up = UOp.placeholder((rows * half,), dtypes.float, 2)
  sink = UOp.sink(out, ga, up, arg=KernelInfo(name))
  info = replace(ProgramInfo.from_sink(sink, renderer.target), outs=(0,), ins=(1, 2))
  return UOp(Ops.PROGRAM, arg=info,
             src=(sink, UOp(Ops.LINEAR, src=(out, ga, up)),
                  UOp(Ops.SOURCE, arg=body),
                  UOp(Ops.BINARY, arg=renderer.compiler.compile_cached(body))))


_PROGRAMS2: dict[tuple[int, int], UOp] = {}


def _program2(rows: int, half: int) -> UOp:
  key = (rows, half)
  if (prog := _PROGRAMS2.get(key)) is None:
    _PROGRAMS2[key] = prog = _build2(rows, half)
  return prog


def supported2(gate: Tensor, up: Tensor, min_rows: int = THREADS) -> bool:
  if gate.shape != up.shape or gate.dtype is not dtypes.float or gate.device != "CPU": return False
  half = gate.shape[-1]
  if not isinstance(half, int) or half <= 0 or half % 4: return False
  rows = _rows(gate, half)
  return rows is not None and 1 <= rows <= 512 and rows >= min_rows


def gated2(gate: Tensor, up: Tensor) -> Tensor:
  """silu(gate) * up with the two halves in their own buffers -- bitwise with `gated`.

  `min_rows=1` here, unlike `supported2`'s default: the per-block install is what decides to take
  this on decode, and the kernel's lane arm covers rows < THREADS.
  """
  if not supported2(gate, up, 1):
    raise ValueError(f"native swiglu2 needs two contiguous fp32 CPU tensors, got {gate.shape} {up.shape}")
  half, lead, rows = gate.shape[-1], gate.shape[:-1], _rows(gate, gate.shape[-1])
  out = Tensor.empty(rows * half, device="CPU", dtype=dtypes.float).custom_kernel(
      gate.contiguous().reshape(rows * half), up.contiguous().reshape(rows * half),
      fxn=lambda o, g, u: _program2(rows, half))[0]
  return out.reshape(*lead, half)


def _gated(gateup: Tensor, half: int) -> Tensor:
    lead, rows = gateup.shape[:-1], _rows(gateup, half)
    if rows is None: raise ValueError("native swiglu needs concrete leading dims")
    x = gateup.contiguous().reshape(rows * 2 * half)
    out = Tensor.empty(rows * half, device="CPU", dtype=dtypes.float).custom_kernel(
        x, fxn=lambda o, i: _program(o, i, rows, half))[0]
    return out.reshape(*lead, half)


def gated(gateup: Tensor, half: int) -> Tensor:
    if not supported(gateup, half):
        raise ValueError(f"native swiglu needs contiguous fp32 [..., {2*half}] on CPU, got "
                         f"{gateup.shape} {gateup.dtype} {gateup.device}")
    return _gated(gateup, half)


def gated_any(gateup: Tensor, half: int) -> Tensor:
    """`gated` for a caller that owns the width/row decision (see `supported_any`)."""
    if not supported_any(gateup, half):
        raise ValueError(f"native swiglu needs contiguous fp32 [..., {2*half}] on CPU, got "
                         f"{gateup.shape} {gateup.dtype} {gateup.device}")
    return _gated(gateup, half)
