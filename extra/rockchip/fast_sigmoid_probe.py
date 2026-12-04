#!/usr/bin/env python3
"""Vectorised host sigmoid using the archive's float4 exp2 polynomial.

`E_2_16_32_32_4_4` -- the SwiGLU sigmoid -- is 6.42 s of the port's 22.4 s prefill, and its
generated source is scalar: it loads one float at a time and calls a scalar exp. This
replaces it with the archive's 4-wide polynomial exp2 (`_vector_exp2_batch4_source` in
`rockchip_cpu.py`) behind a custom kernel.

The CPU kernel ABI is a single packed argument buffer, so the entry takes `void *args`,
unpacks the buffer addresses, and has the element count baked into the source -- the
geometry cannot ride through the call (see `_dequant_source` in npu_linear.py).

Accuracy: the polynomial is a minimax fit for 2^s on [-0.5, 0.5], so this is *not* bit-exact
against `expf`. Token ids are the gate, not a bit comparison.
"""
from __future__ import annotations

import platform
from dataclasses import replace

from tinygrad import Tensor, dtypes
from tinygrad.helpers import Target
from tinygrad.renderer.cstyle import ClangRenderer
from tinygrad.uop.ops import KernelInfo, Ops, ProgramInfo, UOp


def _cpu_renderer() -> ClangRenderer:
  arch = {"amd64": "x86_64", "aarch64": "arm64"}.get(platform.machine().lower(), platform.machine())
  return ClangRenderer(Target("CPU", arch=arch + ",native", renderer="CLANG"))

_EXP2_POLY = ("((((((0.00015359208919107914f*s+0.0013392627006396651f)*s+0.009618384763598442f)*s+"
              "0.055503472685813904f)*s+0.24022644758224487f)*s+0.6931471824645996f)*s+1.0f)")


def _source(n: int) -> str:
  vec = (n // 4) * 4
  return f'''#pragma clang fp contract(off)
typedef float float4 __attribute__((aligned(4),ext_vector_type(4)));
typedef int int4 __attribute__((aligned(4),ext_vector_type(4)));
static __attribute__((always_inline)) float4 rk_exp2(float4 x) {{
  int4 q = __builtin_convertvector(x + (x < 0 ? (float4)-0.5f : (float4)0.5f), int4);
  float4 s = x - __builtin_convertvector(q, float4);
  float4 y = {_EXP2_POLY};
  return __builtin_bit_cast(float4, __builtin_bit_cast(int4, y) + q * (int4)0x800000);
}}
void fast_sigmoid(void *args) {{
  float *out = *(float**)args;
  const float *inp = *((const float**)args + 1);
  int i = 0;
  for (; i < {vec}; i += 4) {{
    float4 x = *(const float4*)(inp + i);
    float4 e = rk_exp2(x * (float4)(-1.4426950216293335f));
    *(float4*)(out + i) = (float4)1.0f / ((float4)1.0f + e);
  }}
  for (; i < {n}; i++) out[i] = 1.0f / (1.0f + __builtin_expf(-inp[i]));
}}
'''


_PROGRAMS: dict[int, UOp] = {}


def _program(n: int) -> UOp:
  if (cached := _PROGRAMS.get(n)) is not None:
    return cached
  source = _source(n)
  out = UOp.placeholder((n,), dtypes.float, 0)
  inp = UOp.placeholder((n,), dtypes.float, 1)
  sink = UOp.sink(out, inp, arg=KernelInfo(f"fast_sigmoid_{n}"))
  renderer = _cpu_renderer()
  info = replace(ProgramInfo.from_sink(sink, renderer.target), outs=(0,), ins=(1,))
  _PROGRAMS[n] = UOp(Ops.PROGRAM, arg=info, src=(sink, UOp(Ops.LINEAR, src=(out, inp)),
                    UOp(Ops.SOURCE, arg=source),
                    UOp(Ops.BINARY, arg=renderer.compiler.compile_cached(source))))
  return _PROGRAMS[n]


def fast_sigmoid(x: Tensor) -> Tensor:
  flat = x.reshape(-1).contiguous()
  n = int(flat.numel())
  out = Tensor.empty(n, device=flat.device, dtype=dtypes.float)
  return out.custom_kernel(flat, fxn=lambda o, a: _program(n))[0].reshape(x.shape)


if __name__ == "__main__":
  import numpy as np
  x = Tensor(np.linspace(-12.0, 12.0, 4096, dtype=np.float32)).realize()
  got = fast_sigmoid(x).numpy()
  want = x.numpy()
  want = 1.0 / (1.0 + np.exp(-want))
  print(f"max_abs_err={np.abs(got - want).max():.3e}  rel={(np.abs(got-want)/(np.abs(want)+1e-9)).max():.3e}")
