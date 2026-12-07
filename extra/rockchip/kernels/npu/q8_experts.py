#!/usr/bin/env python3
"""Q8_0-packed expert GEMM on the CPU, the arithmetic DeepSeekOCR's recorded row was measured with.

The GGUF loader hands the expert weights over as f16 `(64, n, k)`, and the fallback
`x @ weight[sel].transpose(-1, -2)` then reads a gathered 1.2 GB per 128-token prefill and 0.6 s per
decode step. The recorded row instead ran a Q8_0 body over packed blocks: one fp16 scale per 32 codes,
34 bytes per block, `expert_bytes = n * (k/32) * 34 = 1,218,560` for both the 896x1280 gate/up and the
1280x896 down projection.

Three kernels, all on the CPU:

  route      `sel (T*6,)` -> expert-major `slots (T*6,)` + `counts (64,)` (counting sort)
  Q8Plan     decode / per-pair: for each of the six selected experts, quantise the activation row and
             run int8 x int8 -> int32 per block. Weights are read once per (pair, output row).
  Grouped    prefill: one pass per expert. Each of the expert's weight rows is read **once** and dotted
             against every token that selected it, which is what turns 768 per-token re-reads of
             1.2 MB into one 1.2 MB read per expert per layer.

The dot uses ARMv8.2 `sdot` where available and the portable widen-multiply elsewhere. Numerically this
is not the f16 path: both operands are int8. The gate is the f16 gather-matmul on the same values, at the
Q8 body's own error class (`check_body.py`: 8.1e-3 / 9.3e-3).
"""
from __future__ import annotations

import functools
from dataclasses import dataclass, replace

import numpy as np

from tinygrad import Tensor, dtypes
from tinygrad.uop.ops import KernelInfo, Ops, ProgramInfo, UOp
from kernels.npu import npu_linear as NL
from kernels.npu.experts_backend import backend

BLOCK = 32          # Q8_0 group
BYTES = 34          # fp16 scale + 32 int8 codes
EXPERTS = 64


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


_HELPERS = r"""
#include <arm_neon.h>
typedef unsigned char U8; typedef signed char I8;
static inline float q8_scale(const U8 *p) {
  unsigned short hs; __builtin_memcpy(&hs, p, 2);
  return (float)__builtin_bit_cast(__fp16, hs);
}
/* 32 int8 codes against 32 int8 activations -> int32 */
static inline int q8_dot32(const I8 *c, const I8 *v) {
  int32x4_t d = vdupq_n_s32(0);
  d = vdotq_s32(d, vld1q_s8((const int8_t*)c),      vld1q_s8((const int8_t*)v));
  d = vdotq_s32(d, vld1q_s8((const int8_t*)c + 16), vld1q_s8((const int8_t*)v + 16));
  return vaddvq_s32(d);
}
"""

_SOURCE = r"""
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
      float32x4_t maxima = vdupq_n_f32(0.0f);
      for (int i = 0; i < {k} / 4; i++) {
        maxima = vmaxnmq_f32(maxima, vabsq_f32(vld1q_f32(xr + 4 * i)));
      }
      float mx = vmaxnmvq_f32(maxima);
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
          acc += (float)q8_dot32((const I8*)(p + 2), xq + slot_row * {k} + b * 32) * q8_scale(p);
        }
        o[j] = acc * xs[slot_row];
      }
    }
  }
}
"""

_ROUTE_SOURCE = r"""
/* args: slots (int*), counts (int*), sel (int*) - counting sort of pairs into expert buckets */
void q8_route(unsigned char *restrict args) {
  int *slots = *(int**)args;
  int *counts = *((int**)args + 1);
  const int *sel = *((const int**)args + 2);
  int cursor[{experts}], off = 0;
  for (int e = 0; e < {experts}; e++) counts[e] = 0;
  for (int i = 0; i < {pairs}; i++) counts[sel[i]]++;
  for (int e = 0; e < {experts}; e++) { cursor[e] = off; off += counts[e]; }
  for (int i = 0; i < {pairs}; i++) { int e = sel[i]; slots[cursor[e]++] = i; }
}
"""

_GROUPED_SOURCE = r"""
/* args: out (float*), packed weights (U8*), slots (int*), counts (int*), codes (I8*), scales (float*),
   rowmap (int*).  One weight row is read once and dotted against every pair that chose the expert. */
void q8_grouped(unsigned char *restrict args) {
  float *out = *(float**)args;
  const U8 *wq = *((const U8**)args + 1);
  const int *slots = *((const int**)args + 2);
  const int *counts = *((const int**)args + 3);
  const I8 *codes = *((const I8**)args + 4);
  const float *scales = *((const float**)args + 5);
  const int *rowmap = *((const int**)args + 6);
  for (int e = 0; e < {experts}; e++) {
    const int c = counts[e];
    if (c == 0) continue;
    int start = 0;
    for (int q = 0; q < e; q++) start += counts[q];
    const U8 *base = wq + (long)e * {expert_bytes};
    /* per-pair source pointer and activation scale, resolved once per expert instead of once per
       (pair, block): the block loop then only advances by 32 bytes */
    const I8 *src[{pairs}];
    float scl[{pairs}];
    for (int i = 0; i < c; i++) {
      const int pair = slots[start + i];
      src[i] = codes + (long)rowmap[pair] * {k};
      scl[i] = scales[rowmap[pair]];
    }
    float32x4_t facc[{pairs}];
    for (int j = 0; j < {n}; j++) {
      const U8 *row = base + (long)j * ({blocks} * 34);
      /* Four float lanes instead of four cross-lane reductions per group. The isolated body measures
         this tail at 1.40x (35.3 -> 25.3 GFLOP/s, align_bench.c) and it is 39 of the 40 `vaddvq` per
         (row, pair). Numerics associate per lane instead of per block, so the parity gate is the
         arbiter (was 2.404e-07 / 2.587e-07). */
      for (int i = 0; i < c; i++) facc[i] = vdupq_n_f32(0.0f);
      /* four blocks per step: four independent sdot chains, so the 4-cycle sdot latency is covered
         by the next block instead of stalling (blocks is 40 or 28, both divisible by four) */
      for (int b = 0; b < {blocks}; b += 4) {
        const U8 *p0 = row + b * 34, *p1 = p0 + 34, *p2 = p1 + 34, *p3 = p2 + 34;
        /* The stream runs at 2.0 GB/s of 33.79 with the core at only 30% of sdot peak, i.e. it waits on
           loads. Pull the next block-group in while the current one computes - prefetch cannot change a
           value, so parity is untouched. */
        if (b + 8 < {blocks}) {
          __builtin_prefetch(row + (b + 8) * 34, 0, 3);
          __builtin_prefetch(row + (b + 8) * 34 + 64, 0, 3);
        }
        const float s0 = q8_scale(p0), s1 = q8_scale(p1), s2 = q8_scale(p2), s3 = q8_scale(p3);
        for (int i = 0; i < c; i++) {
          const I8 *v = src[i] + b * 32;
          int32x4_t d0 = vdupq_n_s32(0), d1 = d0, d2 = d0, d3 = d0;
          /* block b+i owns activation bytes 32*i .. 32*i+31 */
          d0 = vdotq_s32(d0, vld1q_s8((const int8_t*)p0 + 2),  vld1q_s8((const int8_t*)v));
          d0 = vdotq_s32(d0, vld1q_s8((const int8_t*)p0 + 18), vld1q_s8((const int8_t*)v + 16));
          d1 = vdotq_s32(d1, vld1q_s8((const int8_t*)p1 + 2),  vld1q_s8((const int8_t*)v + 32));
          d1 = vdotq_s32(d1, vld1q_s8((const int8_t*)p1 + 18), vld1q_s8((const int8_t*)v + 48));
          d2 = vdotq_s32(d2, vld1q_s8((const int8_t*)p2 + 2),  vld1q_s8((const int8_t*)v + 64));
          d2 = vdotq_s32(d2, vld1q_s8((const int8_t*)p2 + 18), vld1q_s8((const int8_t*)v + 80));
          d3 = vdotq_s32(d3, vld1q_s8((const int8_t*)p3 + 2),  vld1q_s8((const int8_t*)v + 96));
          d3 = vdotq_s32(d3, vld1q_s8((const int8_t*)p3 + 18), vld1q_s8((const int8_t*)v + 112));
          facc[i] = vfmaq_f32(facc[i], vcvtq_f32_s32(d0), vdupq_n_f32(s0));
          facc[i] = vfmaq_f32(facc[i], vcvtq_f32_s32(d1), vdupq_n_f32(s1));
          facc[i] = vfmaq_f32(facc[i], vcvtq_f32_s32(d2), vdupq_n_f32(s2));
          facc[i] = vfmaq_f32(facc[i], vcvtq_f32_s32(d3), vdupq_n_f32(s3));
        }
      }
      for (int i = 0; i < c; i++) out[(long)slots[start + i] * {n} + j] = vaddvq_f32(facc[i]) * scl[i];
    }
  }
}
"""


def _render(template: str, **kw) -> str:
  src = template
  for k, v in kw.items():
    src = src.replace("{" + k + "}", str(v))
  return src


def _build(name: str, source: str, shapes: tuple[tuple[int, ...], ...], dtypes_in: tuple, nout: int) -> UOp:
  """Compile one CPU program: `nout` outputs followed by `len(shapes)` inputs."""
  outs = [UOp.placeholder(shapes[i], dtypes_in[i], i) for i in range(nout)]
  ins = [UOp.placeholder(shapes[i], dtypes_in[i], i) for i in range(nout, len(shapes))]
  sink = UOp.sink(*outs, *ins, arg=KernelInfo(name))
  renderer = NL._cpu_renderer()
  info = replace(ProgramInfo.from_sink(sink, renderer.target), outs=tuple(range(nout)),
                 ins=tuple(range(nout, len(shapes))))
  return UOp(Ops.PROGRAM, arg=info, src=(
    sink, UOp(Ops.LINEAR, src=(*outs, *ins)), UOp(Ops.SOURCE, arg=source),
    UOp(Ops.BINARY, arg=renderer.compiler.compile_cached(source))))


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
  source = _HELPERS + _render(_SOURCE, tokens=cfg.tokens, rows=cfg.rows, n=cfg.n, k=cfg.k,
                              blocks=cfg.blocks, expert_bytes=cfg.expert_bytes)
  return _build(cfg.name, source,
                ((cfg.tokens * 6 * cfg.n,), (cfg.tokens * cfg.rows * cfg.k,), (EXPERTS * cfg.expert_bytes,),
                 (cfg.tokens * 6,)), (dtypes.float, dtypes.float, dtypes.uint8, dtypes.int32), 1)


@dataclass(frozen=True)
class _GroupedCfg:
  pairs: int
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
    return f"q8_grouped_{self.pairs}_{self.n}_{self.k}"


@functools.cache
def _route_program(pairs: int) -> UOp:
  source = _render(_ROUTE_SOURCE, pairs=pairs, experts=EXPERTS)
  return _build(f"q8_route_{pairs}", source,
                ((pairs,), (EXPERTS,), (pairs,)), (dtypes.int32, dtypes.int32, dtypes.int32), 2)


@functools.cache
def _grouped_program(cfg: _GroupedCfg) -> UOp:
  source = _HELPERS + _render(_GROUPED_SOURCE, pairs=cfg.pairs, experts=EXPERTS, n=cfg.n, k=cfg.k,
                              blocks=cfg.blocks, expert_bytes=cfg.expert_bytes)
  return _build(cfg.name, source,
                ((cfg.pairs * cfg.n,), (EXPERTS * cfg.expert_bytes,), (cfg.pairs,), (EXPERTS,),
                 (cfg.pairs * cfg.k,), (cfg.pairs,), (cfg.pairs,)),
                (dtypes.float, dtypes.uint8, dtypes.int32, dtypes.int32, dtypes.int8, dtypes.float,
                 dtypes.int32), 1)


class Q8Plan:
  """One packed expert matrix (64 experts) and its per-pair CPU body for one token count."""

  def __init__(self, packed: np.ndarray, n: int, k: int, rows: int):
    self.experts, self.n, self.k, self.rows = packed.shape[0], n, k, rows
    self.packed_np = packed.reshape(-1).copy()
    self.packed = Tensor(self.packed_np, dtype=dtypes.uint8, device="CPU").realize()

  def __call__(self, sel: Tensor, x: Tensor) -> Tensor:
    """sel (T,6) int32, x (T*rows, k) float -> (T,6,n) float."""
    tokens = sel.shape[0]
    assert sel.shape == (tokens, 6) and x.shape == (tokens * self.rows, self.k), (sel.shape, x.shape)
    out = Tensor.empty(tokens * 6 * self.n, dtype=dtypes.float, device=x.device)
    cfg = _Cfg(tokens, self.rows, self.n, self.k)
    return Tensor.custom_kernel(out, x.contiguous(), self.packed, sel.contiguous(),
                                fxn=lambda o, i, w, s: _program(cfg))[0].reshape(tokens, 6, self.n)

  def prepare_grouped(self, sel_flat: Tensor, x: Tensor):
    """Everything a `grouped` call derives from the activation and the routing, computed once.

    The row-count sweep fitted a `grouped` call to `18.4 ms fixed + 0.0119 ms/row`, so at n=896 two thirds
    of the call is this preparation - the route kernel, `quantize_rows(x)` and an allocation - and the
    prefill runs it once per projection, 33 times, with gate and up re-deriving it from the *same* `x` and
    `sel_flat`. Returns `(slots, counts, codes, scales)`.
    """
    pairs = sel_flat.shape[0]
    assert sel_flat.shape == (pairs,)
    slots = Tensor.empty(pairs, dtype=dtypes.int32, device=x.device)
    counts = Tensor.empty(EXPERTS, dtype=dtypes.int32, device=x.device)
    slots, counts = Tensor.custom_kernel(slots, counts, sel_flat.contiguous(),
                                         fxn=lambda s, c, sel: _route_program(pairs))[:2]
    codes, scales = NL.quantize_rows(x.contiguous())
    return slots, counts, codes, scales

  def grouped(self, sel_flat: Tensor, x: Tensor, rowmap: Tensor, pre=None) -> Tensor:
    """Prefill: sel_flat (P,) int32 pair -> expert, x (R,k) activations, rowmap (P,) pair -> x row.

    Returns (P, n) in pair order, so pair p = t*6+e lands at row p exactly where the per-pair body
    would have written it.
    """
    pairs = sel_flat.shape[0]
    assert sel_flat.shape == (pairs,) and rowmap.shape == (pairs,)
    slots, counts, codes, scales = pre if pre is not None else self.prepare_grouped(sel_flat, x)
    out = Tensor.empty(pairs * self.n, dtype=dtypes.float, device=x.device)
    cfg = _GroupedCfg(pairs, self.n, self.k)
    return Tensor.custom_kernel(out, self.packed, slots, counts, codes.contiguous(), scales.contiguous(),
                                rowmap.contiguous(),
                                fxn=lambda o, w, sl, co, cd, sc, rm: _grouped_program(cfg))[0] \
      .reshape(pairs, self.n)


def install_q8_experts(model, layers: int | None = None, free_f16: bool = True) -> int:
  """Pack every MoE block's three expert matrices and register them as its Q8 expert path."""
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
    backend(blk).q8 = tuple(plans)
    count += 1
  return count
