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
"""
from __future__ import annotations

import functools, platform
from dataclasses import replace
from pathlib import Path

from tinygrad import Tensor, dtypes
from tinygrad.helpers import Target
from tinygrad.renderer.cstyle import ClangRenderer
from tinygrad.uop.ops import KernelInfo, Ops, ProgramInfo, UOp

_PROGRAM: dict[tuple[int, int, int], UOp] = {}
BLOCK = 34


def _renderer() -> ClangRenderer:
  arch = {"amd64": "x86_64", "aarch64": "arm64"}.get(platform.machine().lower(), platform.machine())
  return ClangRenderer(Target("CPU", arch=arch + ",native", renderer="CLANG"))


def _build(out: UOp, table: UOp, ids: UOp, rows: int, width: int, vocab: int) -> UOp:
  blocks = width // 32
  body = f'''typedef float F4 __attribute__((aligned(1),ext_vector_type(4)));
typedef signed char C4 __attribute__((aligned(1),ext_vector_type(4)));
typedef __fp16 H4 __attribute__((aligned(1),ext_vector_type(4)));
void rockchip_q8_embed_{rows}_{width}(void *args) {{
  __fp16 *out = *(__fp16 **)args;
  const unsigned char *table = *((const unsigned char **)args + 1);
  const int *ids = *((const int **)args + 2);
  for (int r = 0; r < {rows}; r++) {{
    int token = ids[r];
    if (token < 0 || token >= {vocab}) {{ for (int j = 0; j < {width}; j++) out[(long)r*{width}+j] = 0; continue; }}
    const unsigned char *p = table + (unsigned long)token * {blocks*BLOCK};
    for (int b = 0; b < {blocks}; b++) {{
      const float scale = (float)*(const __fp16 *)(p + b*{BLOCK});
      for (int j = 0; j < 32; j += 4) {{
        F4 v = __builtin_convertvector(*(const C4 *)(p + b*{BLOCK} + 2 + j), F4);
        *(H4 *)(out + (long)r*{width} + b*32 + j) = __builtin_convertvector(v * (F4){{scale,scale,scale,scale}}, H4);
      }}
    }}
  }}
}}'''
  renderer = _renderer()
  sink = UOp.sink(out, table, ids, arg=KernelInfo(f"rockchip_q8_embed_{rows}_{width}"))
  info = replace(ProgramInfo.from_sink(sink, renderer.target), outs=(0,), ins=(1, 2))
  return UOp(Ops.PROGRAM, arg=info,
             src=(sink, UOp(Ops.LINEAR, src=(out, table, ids)),
                  UOp(Ops.SOURCE, arg=body),
                  UOp(Ops.BINARY, arg=renderer.compiler.compile_cached(body))))


def _program(rows: int, width: int, vocab: int) -> UOp:
  key = (rows, width, vocab)
  if (prog := _PROGRAM.get(key)) is None:
    _PROGRAM[key] = prog = _build(UOp.placeholder((rows * width,), dtypes.half, 0),
                                  UOp.placeholder((vocab * (width // 32) * BLOCK,), dtypes.uint8, 1),
                                  UOp.placeholder((rows,), dtypes.int, 2), rows, width, vocab)
  return prog


class PackedQ8Embedding:
  """Drop-in for `nn.Embedding` when the weight is still the checkpoint's Q8_0 bytes on CPU."""

  def __init__(self, table: Tensor, vocab: int, width: int):
    if table.dtype is not dtypes.uint8 or table.device != "CPU" or table.shape != (vocab * (width // 32) * BLOCK,):
      raise ValueError(f"packed Q8 table must be uint8 ({vocab*(width//32)*BLOCK},) on CPU, got {table.shape} {table.dtype} {table.device}")
    self.table, self.vocab, self.width = table, vocab, width

  def __call__(self, ids: Tensor) -> Tensor:
    if ids.device != "CPU" or ids.dtype is not dtypes.int or ids.ndim not in (1, 2):
      raise ValueError("packed Q8 embedding needs an int32 index tensor on CPU")
    rows = ids.shape[0] if ids.ndim == 1 else ids.shape[0] * ids.shape[1]
    flat = ids.reshape(rows).contiguous()
    out = Tensor.empty(rows * self.width, device="CPU", dtype=dtypes.half).custom_kernel(
      self.table, flat, fxn=lambda o, t, i: _program(rows, self.width, self.vocab))[0]
    return out.reshape(*ids.shape, self.width)
