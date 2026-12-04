"""Q8_0 embedding rows read straight from the checkpoint bytes, without a vocabulary-sized op.

Why: the shipped path (`nn.Embedding` -> tinygrad `_embedding_fwd`) is O(vocabulary). The census
attributes **E_64_32_64_4 = 1.25 ms/token** to it on Qwen3.5-2B (0.5 ms after the thread split),
against the reference's `cpu_packed_q8_embedding` at **2.2 us** (its `ONPU_CPU_TOKEN_INPUTS=1`).

`--embd` already supplies a host-gathered row, but it allocates a new input buffer every step and the
replay plan loses more than the lookup costs (81.10 vs 77.01 ms/token, measured). This kernel keeps
the table and the ids as graph inputs and writes a fixed-shape output, so the replay plan is stable.

Byte layout is GGUF Q8_0: per 32 weights a 2-byte fp16 scale followed by 32 signed bytes, one row at
`token * (width/32) * 34`. Verified bitwise against the model's own lookup on token 1234 of the 2B
checkpoint (`max|diff| 0.0`).

Two variants exist because a caller can need either:

* `fp32_out` writes float, which is what `nn.Embedding` produces, so a caller that must be bitwise
  against it can use this path. The default half output rounds before a caller scales it.
* `pooled` splits the rows over the same four pool threads the dequantise and the norm use. The
  shipped kernel is serial over rows, which is why it cannot replace a gather that already runs
  four-wide (gemma4's side embedding reads 18.4 M elements, 16 chunk rows per token masked and
  summed, in 8.28 ms = 0.45 ns/element).
"""
from __future__ import annotations

import platform
from dataclasses import replace

from tinygrad import Tensor, dtypes
from tinygrad.helpers import Target
from tinygrad.renderer.cstyle import ClangRenderer
from tinygrad.uop.ops import KernelInfo, Ops, ProgramInfo, UOp

_PROGRAM: dict[tuple[int, int, int, bool, bool], UOp] = {}
BLOCK = 34
THREADS = 4

_POOL_TYPES = """
typedef void rq8_fn(void **, int, int);
typedef int rq8_dispatch(rq8_fn *, void **, int);
"""


def _renderer() -> ClangRenderer:
  arch = {"amd64": "x86_64", "aarch64": "arm64"}.get(platform.machine().lower(), platform.machine())
  return ClangRenderer(Target("CPU", arch=arch + ",native", renderer="CLANG"))


def _row_loop(rows: int, width: int, vocab: int, fp32_out: bool, lo: str, hi: str) -> str:
  blocks = width // 32
  out_t = "float" if fp32_out else "__fp16"
  if fp32_out:
    store = (f"*(F4 *)(out + (long)r*{width} + b*32 + j)"
             f" = v * (F4){{scale,scale,scale,scale}};")
  else:
    store = (f"*(H4 *)(out + (long)r*{width} + b*32 + j)"
             f" = __builtin_convertvector(v * (F4){{scale,scale,scale,scale}}, H4);")
  return f'''for (int r = {lo}; r < {hi}; r++) {{
    int token = ids[r];
    if (token < 0 || token >= {vocab}) {{ for (int j = 0; j < {width}; j++) out[(long)r*{width}+j] = 0; continue; }}
    const unsigned char *p = table + (unsigned long)token * {blocks*BLOCK};
    for (int b = 0; b < {blocks}; b++) {{
      const float scale = (float)*(const __fp16 *)(p + b*{BLOCK});
      for (int j = 0; j < 32; j += 4) {{
        F4 v = __builtin_convertvector(*(const C4 *)(p + b*{BLOCK} + 2 + j), F4);
        {store}
      }}
    }}
  }}'''


def _name(rows: int, width: int, fp32_out: bool, pooled: bool) -> str:
  return f"rockchip_q8_embed_{rows}_{width}{'_f32' if fp32_out else ''}{'_p' if pooled else ''}"


def _build(out: UOp, table: UOp, ids: UOp, rows: int, width: int, vocab: int,
           fp32_out: bool = False, pooled: bool = False) -> UOp:
  out_t = "float" if fp32_out else "__fp16"
  head = (f'typedef float F4 __attribute__((aligned(1),ext_vector_type(4)));\n'
          f'typedef signed char C4 __attribute__((aligned(1),ext_vector_type(4)));\n'
          f'typedef __fp16 H4 __attribute__((aligned(1),ext_vector_type(4)));\n')
  if pooled:
    # Same shape as `rmsnorm_native`'s dispatch: the address arrives as an integer literal so the
    # source is stable, and a dispatch failure falls back to the serial loop rather than silently
    # doing nothing.
    body = (head + _POOL_TYPES + f'''
static void rq8_part(void **ctx, int unused, int group) {{
  (void)unused;
  {out_t} *out = ({out_t} *)ctx[0];
  const unsigned char *table = (const unsigned char *)ctx[1];
  const int *ids = (const int *)ctx[2];
  {_row_loop(rows, width, vocab, fp32_out, f"{rows}*group/{THREADS}", f"{rows}*(group+1)/{THREADS}")}
}}
void {_name(rows, width, fp32_out, pooled)}(void *args) {{
  void *ctx[3];
  for (int i = 0; i < 3; i++) ctx[i] = *((void **)args + i);
  volatile unsigned long t[2];
  t[0] = POOL_ULL >> 32; t[1] = POOL_ULL & 0xFFFFFFFFUL;
  rq8_dispatch *fp = (rq8_dispatch *)((t[0] << 32) | t[1]);
  if (fp == 0 || fp(rq8_part, ctx, {THREADS}) != 0)
    for (int g = 0; g < {THREADS}; g++) rq8_part(ctx, 0, g);
}}''')
  else:
    body = (head + f'''
void {_name(rows, width, fp32_out, pooled)}(void *args) {{
  {out_t} *out = *({out_t} **)args;
  const unsigned char *table = *((const unsigned char **)args + 1);
  const int *ids = *((const int **)args + 2);
  {_row_loop(rows, width, vocab, fp32_out, "0", str(rows))}
}}''')
  if pooled:
    import thread_split
    body = body.replace("POOL_ULL", f"{thread_split.pool_address()}ULL")
  renderer = _renderer()
  name = _name(rows, width, fp32_out, pooled)
  sink = UOp.sink(out, table, ids, arg=KernelInfo(name))
  info = replace(ProgramInfo.from_sink(sink, renderer.target), outs=(0,), ins=(1, 2))
  return UOp(Ops.PROGRAM, arg=info,
             src=(sink, UOp(Ops.LINEAR, src=(out, table, ids)),
                  UOp(Ops.SOURCE, arg=body),
                  UOp(Ops.BINARY, arg=renderer.compiler.compile_cached(body))))


def _program(rows: int, width: int, vocab: int, fp32_out: bool = False, pooled: bool = False) -> UOp:
  key = (rows, width, vocab, fp32_out, pooled)
  if (prog := _PROGRAM.get(key)) is None:
    otype = dtypes.float if fp32_out else dtypes.half
    _PROGRAM[key] = prog = _build(UOp.placeholder((rows * width,), otype, 0),
                                  UOp.placeholder((vocab * (width // 32) * BLOCK,), dtypes.uint8, 1),
                                  UOp.placeholder((rows,), dtypes.int, 2), rows, width, vocab,
                                  fp32_out, pooled)
  return prog


class PackedQ8Embedding:
  """Drop-in for `nn.Embedding` when the weight is still the checkpoint's Q8_0 bytes on CPU."""

  #: Kernels built. An A/B arm uses this to prove the packed path ran only on the arm under test.
  CALLS = 0

  def __init__(self, table: Tensor, vocab: int, width: int):
    if table.dtype is not dtypes.uint8 or table.device != "CPU" or table.shape != (vocab * (width // 32) * BLOCK,):
      raise ValueError(f"packed Q8 table must be uint8 ({vocab*(width//32)*BLOCK},) on CPU, got {table.shape} {table.dtype} {table.device}")
    self.table, self.vocab, self.width = table, vocab, width

  def __call__(self, ids: Tensor, fp32: bool = False, pooled: bool = False) -> Tensor:
    if ids.device != "CPU" or ids.dtype is not dtypes.int or ids.ndim not in (1, 2):
      raise ValueError("packed Q8 embedding needs an int32 index tensor on CPU")
    rows = ids.shape[0] if ids.ndim == 1 else ids.shape[0] * ids.shape[1]
    flat = ids.reshape(rows).contiguous()
    PackedQ8Embedding.CALLS += 1
    out = Tensor.empty(rows * self.width, device="CPU",
                       dtype=dtypes.float if fp32 else dtypes.half).custom_kernel(
      self.table, flat,
      fxn=lambda o, t, i: _program(rows, self.width, self.vocab, fp32, pooled))[0]
    return out.reshape(*ids.shape, self.width)
