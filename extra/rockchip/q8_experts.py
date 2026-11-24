#!/usr/bin/env python3
"""Q8_0-packed expert GEMM on the CPU, the arithmetic DeepSeekOCR's recorded row was measured with.

The GGUF loader hands the expert weights over as f16 `(64, n, k)`, and the fallback
`x @ weight[sel].transpose(-1, -2)` then reads a gathered 1.2 GB per 128-token prefill and 0.6 s per
decode step. The recorded row instead ran a Q8_0 body over packed blocks: one fp16 scale per 32 codes,
34 bytes per block, `expert_bytes = n * (k/32) * 34 = 1,218,560` for both the 896x1280 gate/up and the
1280x896 down projection.

This module rebuilds that path without the AMD emitter (which is GPU-shaped: its `LOCAL` range cannot
be limited on CPU):

  pack_q8      f16 weights -> Q8_0 blocks, one scale per 32-element group
  Q8Plan       one compiled C function per (tokens, rows, n, k): quantise each activation row to int8,
               int8 x int8 -> int32 per block, dequantise by the block scale, scale by the activation
               scale; rows=1 for gate/up (one activation shared by six experts), rows=6 for down
  install      attach `blk._q8_experts = (gate, up, down)`; `_feed_forward` prefers it

Numerically this is not the f16 path: activations and weights are both quantised to int8. The gate is
the current gather-matmul on the same values, with the error the Q8 body measured (`check_body.py`:
8.1e-3 and 9.3e-3).
"""
from __future__ import annotations

import ctypes, functools
from dataclasses import dataclass, replace

import numpy as np

from tinygrad import Tensor, dtypes
from tinygrad.uop.ops import KernelInfo, Ops, ProgramInfo, UOp
import npu_linear as NL

BLOCK = 32          # Q8_0 group
BYTES = 34          # fp16 scale + 32 int8 codes


def pack_q8(weight: np.ndarray) -> np.ndarray:
  """(experts, n, k) f16/f32 -> uint8 (experts, n, k/32, 34), ggml Q8_0 layout."""
  e, n, k = weight.shape
  assert k % BLOCK == 0, k
  w = weight.astype(np.float32).reshape(e, n, k // BLOCK, BLOCK)
  scale = (np.abs(w).max(axis=-1, keepdims=True) / 127.0)
  scale[scale < 1e-8] = 1e-8
  codes = np.clip(np.rint(w / scale), -127, 127).astype(np.int8)
  blocks = np.empty((e, n, k // BLOCK, BYTES), dtype=np.uint8)
  blocks[..., :2] = scale.astype(np.float16).view(np.uint8).reshape(e, n, k // BLOCK, 2)
  blocks[..., 2:] = codes.view(np.uint8)
  return blocks.reshape(e, n, k // BLOCK, BYTES)


_SOURCE = r"""
typedef unsigned char U8; typedef signed char I8;
typedef I8 q8v __attribute__((ext_vector_type(8)));
typedef short q8s __attribute__((ext_vector_type(8)));
typedef int q8i __attribute__((ext_vector_type(8)));

/* args: out (float*), x (float*), packed weights (U8*), selected experts (int*).
   The signature is the one `thread_split` splits (unsigned char *restrict) so the `j` loop below can
   go through the four-way pool; it is the same packed-args pointer the CPU renderer passes. */
void q8_experts(unsigned char *restrict args) {
  float *out = *(float**)args;
  const float *x = *((const float**)args + 1);
  const U8 *wq = *((const U8**)args + 2);
  const int *sel = *((const int**)args + 3);
  I8 xq[{rows} * {k}];
  float xs[{rows}];
  for (int t = 0; t < {tokens}; t++) {
    /* one quantisation per activation row; rows=1 shares it across the six experts, rows=6 gives each
       slot its own (the down projection's input is each expert's gated activation) */
    for (int r = 0; r < {rows}; r++) {
      const float *xr = x + (long)(t * {rows} + r) * {k};
      float mx = 0.0f;
      for (int i = 0; i < {k}; i++) { float a = xr[i] < 0.0f ? -xr[i] : xr[i]; if (a > mx) mx = a; }
      float sc = mx > 0.0f ? mx / 127.0f : 1.0f;
      xs[r] = sc;
      for (int i = 0; i < {k}; i++) {
        float v = xr[i] / sc;
        xq[r * {k} + i] = (I8)(v < -127.0f ? -127 : (v > 127.0f ? 127 : (int)(v < 0.0f ? v - 0.5f : v + 0.5f)));
      }
    }
    for (int e = 0; e < 6; e++) {
      const int slot_row = {rows} > 1 ? e : 0;
      const int expert = sel[t * 6 + e];
      const U8 *base = wq + (long)expert * {expert_bytes};
      float *o = out + (long)(t * 6 + e) * {n};
      for (int j = 0; j < {n}; j++) {
        const U8 *row = base + (long)j * ({blocks} * 34);
        float acc = 0.0f;
        for (int b = 0; b < {blocks}; b++) {
          const U8 *p = row + b * 34;
          const I8 *c = (const I8*)(p + 2);
          const I8 *v = xq + slot_row * {k} + b * 32;
          q8i d = (q8i){0,0,0,0,0,0,0,0};
          for (int g = 0; g < 4; g++) {
            q8v va, vb;
            __builtin_memcpy(&va, c + 8 * g, 8);
            __builtin_memcpy(&vb, v + 8 * g, 8);
            d += __builtin_convertvector(__builtin_convertvector(va, q8s) *
                                         __builtin_convertvector(vb, q8s), q8i);
          }
          int di = d[0]+d[1]+d[2]+d[3]+d[4]+d[5]+d[6]+d[7];
          unsigned short hs; __builtin_memcpy(&hs, p, 2);
          acc += (float)di * (float)__builtin_bit_cast(__fp16, hs);
        }
        o[j] = acc * xs[slot_row];
      }
    }
  }
}
"""


@dataclass(frozen=True)
class _Cfg:
  tokens: int
  rows: int
  n: int
  k: int

  @property
  def blocks(self) -> int:
    return self.k // BLOCK

  @property
  def expert_bytes(self) -> int:
    return self.n * self.blocks * BYTES

  @property
  def name(self) -> str:
    return f"q8_experts_{self.tokens}_{self.rows}_{self.n}_{self.k}"


@functools.cache
def _program(cfg: _Cfg) -> UOp:
  source = _SOURCE.replace("{tokens}", str(cfg.tokens)).replace("{rows}", str(cfg.rows)) \
                  .replace("{n}", str(cfg.n)).replace("{k}", str(cfg.k)).replace("{blocks}", str(cfg.blocks)) \
                  .replace("{expert_bytes}", str(cfg.expert_bytes))
  out = UOp.placeholder((cfg.tokens * 6 * cfg.n,), dtypes.float, 0)
  inp = UOp.placeholder((cfg.tokens * cfg.rows * cfg.k,), dtypes.float, 1)
  wq = UOp.placeholder((64 * cfg.expert_bytes,), dtypes.uint8, 2)   # all 64 packed experts
  sel = UOp.placeholder((cfg.tokens * 6,), dtypes.int32, 3)
  sink = UOp.sink(out, inp, wq, sel, arg=KernelInfo(cfg.name))
  renderer = NL._cpu_renderer()
  info = replace(ProgramInfo.from_sink(sink, renderer.target), outs=(0,), ins=(1, 2, 3))
  return UOp(Ops.PROGRAM, arg=info, src=(
    sink, UOp(Ops.LINEAR, src=(out, inp, wq, sel)), UOp(Ops.SOURCE, arg=source),
    UOp(Ops.BINARY, arg=renderer.compiler.compile_cached(source))))


class Q8Plan:
  """One packed expert matrix (64 experts) and its CPU body for a given token count."""

  def __init__(self, packed: np.ndarray, n: int, k: int, rows: int):
    self.experts, self.n, self.k, self.rows = packed.shape[0], n, k, rows
    self.packed = Tensor(packed.reshape(-1).copy(), dtype=dtypes.uint8, device="CPU").realize()
    self._plans: dict[int, UOp] = {}

  def program(self, tokens: int) -> UOp:
    if (p := self._plans.get(tokens)) is None:
      self._plans[tokens] = p = _program(_Cfg(tokens, self.rows, self.n, self.k))
    return p

  def __call__(self, sel: Tensor, x: Tensor) -> Tensor:
    """sel (T,6) int32, x (T*rows, k) float -> (T,6,n) float."""
    tokens = sel.shape[0]
    assert sel.shape == (tokens, 6) and x.shape == (tokens * self.rows, self.k), (sel.shape, x.shape)
    out = Tensor.empty(tokens * 6 * self.n, dtype=dtypes.float, device=x.device)
    cfg = _Cfg(tokens, self.rows, self.n, self.k)
    return Tensor.custom_kernel(out, x.contiguous(), self.packed, sel.contiguous(),
                                fxn=lambda o, i, w, s: _program(cfg))[0].reshape(tokens, 6, self.n)


def install_q8_experts(model, layers: int | None = None, free_f16: bool = True) -> int:
  """Pack every MoE block's three expert matrices and attach `blk._q8_experts`."""
  count = 0
  for blk in model.blk:
    if not hasattr(blk, "ffn_gate_exps"): continue
    if layers is not None and count >= layers: break
    plans = []
    for name, rows in (("ffn_gate_exps", 1), ("ffn_up_exps", 1), ("ffn_down_exps", 6)):
      ew = getattr(blk, name)
      w = ew.weight.numpy().astype(np.float32)            # (64, n, k)
      _, n, k = w.shape
      plans.append(Q8Plan(pack_q8(w), n, k, rows))
      if free_f16:
        # the f16 copy is 2x the packed bytes and nothing else reads it once installed
        ew.weight = Tensor.empty(0, dtype=dtypes.half)
      del w
    blk._q8_experts = tuple(plans)
    count += 1
  return count
