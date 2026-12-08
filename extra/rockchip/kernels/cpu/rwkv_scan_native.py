"""RWKV7 recurrent scan on the CPU, ported from the oNPU tree's `rockchip_rwkv.c`.

`RWKV7Block._run` already calls `self.rwkv_scan(...)` when a backend installs it; this module is
that backend. One pass over the token axis replaces the generic per-token Python/Tensor loop,
which is what makes prefill slow (13.8 s TTFT at a 128-token prompt against oNPU's 1.9 s).

The scan mutates the FP32 matrix state in place and returns `(batch, capacity, heads, width)`;
the model slices `[:T]` and reshapes. The ordered-normalization operands are the ones the model
passes: `unit` = raw key, `rate` = `kk*a` (the correction), `weight` = `time_mix_k_k`, `norm` =
the per-token key norm, matching `sum(state*k*weight)/norm * (kk*a)`.

`parallel` is compiled as 0, so the C runs serially; the reference's four-way pool hook is not
ported. The width-64 specialization is enabled at that width (same accumulation order over the
key axis), which is the geometry RWKV7-1.5B uses.
"""
from __future__ import annotations

import functools
import pathlib
from dataclasses import replace

from tinygrad import Tensor, dtypes
from tinygrad.uop.ops import KernelInfo, Ops, ProgramInfo, UOp
from kernels.cpu.scan_native import _renderer

_SRC = pathlib.Path(__file__).resolve().parent.parent.parent
_PROGRAMS: dict[tuple, UOp] = {}


@functools.cache
def _program(batch: int, heads: int, capacity: int, width: int) -> UOp:
  body = (_SRC / "recurrent_rwkv.c").read_text().replace(
    "typedef int (*rwkv_parallel_fn)(void (*)(void**,int,int),void**,int);\n", "")
  # CPUProgram jumps to offset 0, so the entry must be the first definition: forward-declare the
  # typed scan, define the pointer-unpacking entry, then the ported body.
  entry = f"""
void rockchip_cpu_rwkv7_scan(void *args) {{
  float *out = *(float**)args;
  const float *r = *((const float**)args + 1);
  const float *k = *((const float**)args + 2);
  const float *v = *((const float**)args + 3);
  const float *decay = *((const float**)args + 4);
  const float *rate = *((const float**)args + 5);
  const float *unit = *((const float**)args + 6);
  float *state = *((float**)args + 7);
  const int *start = *((const int**)args + 8);
  const int *count = *((const int**)args + 9);
  const float *weight = *((const float**)args + 10);
  const float *norm = *((const float**)args + 11);
  rwkv_scan(out,r,k,v,decay,rate,unit,state,*start,*count,{batch},{heads},{capacity},{width},
            (rwkv_parallel_fn)0,weight,norm);
}}
"""
  source = (f"#define RWKV_SCAN_WIDTH {64 if width == 64 else 0}\n"
            "#define RWKV_ORDERED_NORMALIZATION 1\n#include <stddef.h>\n"
            "typedef int (*rwkv_parallel_fn)(void (*)(void**,int,int),void**,int);\n"
            "static void rwkv_scan(float*,const float*,const float*,const float*,const float*,"
            "const float*,const float*,float*,int,int,int,int,int,int,"
            "rwkv_parallel_fn,const float*,const float*);\n" + entry + body)
  renderer = _renderer()
  out = UOp.placeholder((batch * capacity * heads * width,), dtypes.float, 0)
  r = UOp.placeholder((batch * capacity * heads * width,), dtypes.float, 1)
  k = UOp.placeholder((batch * capacity * heads * width,), dtypes.float, 2)
  v = UOp.placeholder((batch * capacity * heads * width,), dtypes.float, 3)
  decay = UOp.placeholder((batch * capacity * heads * width,), dtypes.float, 4)
  rate = UOp.placeholder((batch * capacity * heads * width,), dtypes.float, 5)
  unit = UOp.placeholder((batch * capacity * heads * width,), dtypes.float, 6)
  state = UOp.placeholder((batch * heads * width * width,), dtypes.float, 7)
  start = UOp.placeholder((1,), dtypes.int, 8)
  count = UOp.placeholder((1,), dtypes.int, 9)
  weight = UOp.placeholder((heads * width,), dtypes.float, 10)
  norm = UOp.placeholder((batch * capacity * heads,), dtypes.float, 11)
  inputs = (out, r, k, v, decay, rate, unit, state, start, count, weight, norm)
  sink = UOp.sink(*inputs, arg=KernelInfo(f"rockchip_cpu_rwkv7_scan_{batch}_{heads}_{capacity}_{width}"))
  info = replace(ProgramInfo.from_sink(sink, renderer.target), outs=(0,), ins=tuple(range(1, len(inputs))))
  return UOp(Ops.PROGRAM, arg=info, src=(sink, UOp(Ops.LINEAR, src=inputs),
                                         UOp(Ops.SOURCE, arg=source),
                                         UOp(Ops.BINARY, arg=renderer.compiler.compile_cached(source))))


def rwkv_scan(r: Tensor, k: Tensor, v: Tensor, decay: Tensor, rate: Tensor, unit: Tensor, state: Tensor,
              start_pos: int | UOp, rows: int | UOp, *, prediction_key: Tensor | None = None,
              prediction_weight: Tensor | None = None, prediction_norm: Tensor | None = None,
              correction_key: Tensor | None = None, **_) -> Tensor:
  """Consume valid (B, capacity, H, W) rows and mutate only the FP32 matrix state."""
  operands = (r, k, v, decay, rate, unit)
  if any(x.device != "CPU" or x.dtype is not dtypes.float for x in (*operands, state)):
    raise ValueError("CPU RWKV7 scan requires FP32 CPU operands")
  if r.ndim != 4 or any(x.shape != r.shape or x.shape != x.max_shape for x in operands):
    raise ValueError("CPU RWKV7 scan requires static (batch, capacity, heads, channels) operands")
  if prediction_key is None or prediction_weight is None or prediction_norm is None or correction_key is None:
    raise ValueError("CPU RWKV7 scan requires the ordered-normalization operands")
  if prediction_key.shape != r.shape or correction_key.shape != r.shape \
     or prediction_weight.shape != (r.shape[2], r.shape[3]) or prediction_norm.shape != (r.shape[0], r.shape[1], r.shape[2], 1):
    raise ValueError("Invalid ordered RWKV7 normalization geometry")
  batch, capacity, heads, width = r.shape
  if state.shape != (batch, heads, width, width):
    raise ValueError(f"state {state.shape} does not fit {(batch, heads, width, width)}")
  start = Tensor(start_pos, device="CPU", dtype=dtypes.int).reshape(1).clone()
  count = Tensor(rows, device="CPU", dtype=dtypes.int).reshape(1).clone()
  out = Tensor.empty(batch, capacity, heads, width, device="CPU", dtype=dtypes.float)
  prog = _program(batch, heads, capacity, width)
  call = prog.call(out.uop, r.contiguous().uop, k.contiguous().uop, v.contiguous().uop,
                   decay.contiguous().uop, correction_key.contiguous().uop, prediction_key.contiguous().uop,
                   state.contiguous().uop, start.uop, count.uop,
                   prediction_weight.contiguous().uop, prediction_norm.contiguous().uop)
  return Tensor(out.uop.after(call))


def configure(model, enabled: bool = True) -> int:
  """Install the scan on every RWKV7 block; returns the block count (0 for other models)."""
  from tinygrad.llm.rwkv import RWKV7Block
  blocks = [b for b in getattr(model, "blk", []) if isinstance(b, RWKV7Block)]
  if not blocks:
    return 0
  for b in blocks:
    if enabled:
      b.rwkv_scan = rwkv_scan
    elif hasattr(b, "rwkv_scan"):
      del b.rwkv_scan
  for b in blocks:
    if hasattr(b, "recurrent_state"):
      Tensor.realize(b.recurrent_state, b.cache_attn_x, b.cache_ffn_x)
  return len(blocks)
