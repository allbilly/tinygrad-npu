"""MiniCPM3's MLA decode attention as one int8 kernel over per-head weights.

The model runs `q_nope @ k_b^T`, `softmax(q @ k^T) @ v` and `attn @ v_b^T` as separate CPU
matmuls on per-head fp32 weights. That streams 6.5 MB per layer per token (k_b 2.6 MB + v_b
3.9 MB) at ~1.6 GB/s, measured as 203 ms of a 335 ms ctx-64 token and ~250 ms at ctx 512.
The checkpoint stores those weights as Q8_0 already; this kernel keeps them int8 (1.6 MB per
layer) and does the four steps in one pass with ARM `sdot`.

Arithmetic, per head h (fp32 between steps, int32 inside each 32-wide block):

  qa[c]    = sum_j q_nope[j] * K[h,c,j]                (int8 x int8, per-block scales)
  score[t] = (sum_c qa[c] * cache[t,c] + sum_r q_rope[r] * cache[t,256+r]) * scale
  p        = softmax(score)
  a[i]     = sum_t p[t] * cache[t,i]
  out[j]   = sum_i a[i] * V[h,j,i]                     (int8 x int8, per-block scales)

Same recipe as the NPU linears (`q8_experts.py`): per-row int8 weights, one quantisation of
the activation row, int32 accumulation. It is not bitwise equal to the fp32 path; the error
class is the Q8 body's (the q8_experts gate measured 8.1e-3 / 9.3e-3 against the f16 gather
matmul), so the model run is the arbiter.
"""
from __future__ import annotations

import functools
from dataclasses import replace

import numpy as np

from tinygrad import Tensor, dtypes
from tinygrad.uop.ops import KernelInfo, Ops, ProgramInfo, UOp
from kernels.npu import npu_linear as NL
from kernels.npu.q8_experts import _HELPERS, _render, pack_q8, BLOCK, BYTES

THREADS = 4   # thread_split's pool is 4 groups; more groups are refused and fall back to serial

_PROGRAMS: dict[tuple, UOp] = {}


def sizes(heads: int, nope: int, kv: int, rope: int, vhead: int) -> tuple[int, int, int]:
  """(kb_bytes, vb_bytes, scores_floats_per_position) for one layer's geometry."""
  if nope % BLOCK or kv % BLOCK:
    raise ValueError(f"MLA head geometry must be 32-aligned, got nope {nope} kv {kv}")
  return heads * kv * (nope // BLOCK) * BYTES, heads * vhead * (kv // BLOCK) * BYTES, heads


def pack(k_b: np.ndarray, v_b: np.ndarray) -> tuple[np.ndarray, np.ndarray]:
  """(H, KV, NOPE) and (H, VHEAD, KV) fp16/fp32 -> ggml Q8_0 blocks, row layouts unchanged."""
  return (pack_q8(k_b.astype(np.float32)).reshape(-1), pack_q8(v_b.astype(np.float32)).reshape(-1))


_C = r"""
/* args: out (float*), q_nope (float*), q_rope (float*), cache (float*), kb (U8*), vb (U8*),
   scale (float*), pos (float*), scores (float*).
   Cache is (cap, 288): 256 latent + 32 rope. Every head writes disjoint out/scores slices. */
static void mla_part(void **ctx, int unused, int group);
void mla_decode(unsigned char *restrict args) {
  void **ctx = (void **)args;
  if (RK_DISPATCH(mla_part, ctx, {threads}) != 0) for (int g = 0; g < {threads}; g++) mla_part(ctx, 0, g);
}
static void mla_part(void **ctx, int unused, int group) {
  (void)unused;
  float *out = (float *)ctx[0];
  const float *qn = (const float *)ctx[1];
  const float *qr = (const float *)ctx[2];
  const float *cache = (const float *)ctx[3];
  const U8 *kb = (const U8 *)ctx[4];
  const U8 *vb = (const U8 *)ctx[5];
  const float scale = *(const float *)ctx[6];
  const int pos = (int)(*(const float *)ctx[7]);
  float *scores_all = (float *)ctx[8];

  for (int h = group; h < {heads}; h += {threads}) {
    /* quantise q_nope per 32-wide block, matching the weight blocks' granularity */
    I8 qnq[{nope}]; float sq[{kb_blocks}];
    for (int b = 0; b < {kb_blocks}; b++) {
      const float *src = qn + h * {nope} + b * 32;
      float32x4_t mx = vdupq_n_f32(0.0f);
      for (int i = 0; i < 8; i++) mx = vmaxnmq_f32(mx, vabsq_f32(vld1q_f32(src + 4 * i)));
      float m = vmaxnmvq_f32(mx);
      sq[b] = m > 0.0f ? m / 127.0f : 1.0f;
      for (int j = 0; j < 32; j++) {
        float v = src[j] / sq[b];
        qnq[b * 32 + j] = (I8)(v < -127.0f ? -127 : (v > 127.0f ? 127 : (int)(v < 0.0f ? v - 0.5f : v + 0.5f)));
      }
    }
    {
      /* qa[c] = K[h,c,:] . qnq with each block's own activation scale */
      float qa[{kv}];
      const U8 *K = kb + (long)h * {kb_head};
      for (int c = 0; c < {kv}; c++) {
        float acc = 0.0f;
        for (int b = 0; b < {kb_blocks}; b++) {
          const U8 *p = K + (long)(c * {kb_blocks} + b) * 34;
          acc += (float)q8_dot32((const I8 *)(p + 2), qnq + b * 32) * q8_scale(p) * sq[b];
        }
        qa[c] = acc;
      }
      /* scores over the used cache prefix */
      float *sc = scores_all + (long)h * {cap};
      for (int t = 0; t < pos; t++) {
        const float *row = cache + (long)t * {row};
        float32x4_t a0 = vdupq_n_f32(0.0f), a1 = vdupq_n_f32(0.0f), a2 = vdupq_n_f32(0.0f), a3 = vdupq_n_f32(0.0f);
        for (int c = 0; c < {kv}; c += 16) {
          a0 = vfmaq_f32(a0, vld1q_f32(qa + c),      vld1q_f32(row + c));
          a1 = vfmaq_f32(a1, vld1q_f32(qa + c + 4),  vld1q_f32(row + c + 4));
          a2 = vfmaq_f32(a2, vld1q_f32(qa + c + 8),  vld1q_f32(row + c + 8));
          a3 = vfmaq_f32(a3, vld1q_f32(qa + c + 12), vld1q_f32(row + c + 12));
        }
        float s = vaddvq_f32(vaddq_f32(vaddq_f32(a0, a1), vaddq_f32(a2, a3)));
        for (int r = 0; r < {rope}; r++) s += qr[h * {rope} + r] * row[{kv} + r];
        sc[t] = s * scale;
      }
      /* softmax */
      float smax = sc[0];
      for (int t = 1; t < pos; t++) if (sc[t] > smax) smax = sc[t];
      float sum = 0.0f;
      for (int t = 0; t < pos; t++) { sc[t] = __builtin_expf(sc[t] - smax); sum += sc[t]; }
      float inv = 1.0f / sum;
      for (int t = 0; t < pos; t++) sc[t] *= inv;
      /* a[i] = sum_t p[t] * cache[t,i]; then quantise a for the value projection */
      float a[{kv}];
      for (int i = 0; i < {kv}; i++) a[i] = 0.0f;
      for (int t = 0; t < pos; t++) {
        const float *row = cache + (long)t * {row};
        const float32x4_t pv = vdupq_n_f32(sc[t]);
        for (int i = 0; i < {kv}; i += 4) vst1q_f32(a + i, vfmaq_f32(vld1q_f32(a + i), pv, vld1q_f32(row + i)));
      }
      I8 aq[{kv}]; float sa[{vb_blocks}];
      for (int b = 0; b < {vb_blocks}; b++) {
        const float *src = a + b * 32;
        float32x4_t mxv = vdupq_n_f32(0.0f);
        for (int i = 0; i < 8; i++) mxv = vmaxnmq_f32(mxv, vabsq_f32(vld1q_f32(src + 4 * i)));
        float m = vmaxnmvq_f32(mxv);
        sa[b] = m > 0.0f ? m / 127.0f : 1.0f;
        for (int i = 0; i < 32; i++) {
          float v = src[i] / sa[b];
          aq[b * 32 + i] = (I8)(v < -127.0f ? -127 : (v > 127.0f ? 127 : (int)(v < 0.0f ? v - 0.5f : v + 0.5f)));
        }
      }
      const U8 *V = vb + (long)h * {vb_head};
      for (int j = 0; j < {vhead}; j++) {
        float acc = 0.0f;
        for (int b = 0; b < {vb_blocks}; b++) {
          const U8 *p = V + (long)(j * {vb_blocks} + b) * 34;
          acc += (float)q8_dot32((const I8 *)(p + 2), aq + b * 32) * q8_scale(p) * sa[b];
        }
        out[h * {vhead} + j] = acc;
      }
    }
  }
}
"""


def _program(cap: int, heads: int, nope: int, rope: int, kv: int, vhead: int) -> UOp:
  key = (cap, heads, nope, rope, kv, vhead)
  if (prog := _PROGRAMS.get(key)) is None:
    import thread_split
    if not thread_split.pool_ready():
      raise RuntimeError("mla_native needs the pool registered (thread_split.install)")
    kb_blocks, vb_blocks = nope // BLOCK, kv // BLOCK
    kb_bytes, vb_bytes, _ = sizes(heads, nope, kv, rope, vhead)
    src = thread_split.POOL_PRELUDE + _HELPERS + _render(_C,
      heads=heads, nope=nope, rope=rope, kv=kv, vhead=vhead, threads=THREADS,
      kb_blocks=kb_blocks, vb_blocks=vb_blocks, kb_head=kv * kb_blocks * BYTES,
      vb_head=vhead * vb_blocks * BYTES, cap=cap, row=kv + rope)
    renderer = NL._cpu_renderer()
    out = UOp.placeholder((heads * vhead,), dtypes.float, 0)
    qn = UOp.placeholder((heads * nope,), dtypes.float, 1)
    qr = UOp.placeholder((heads * rope,), dtypes.float, 2)
    cache = UOp.placeholder((cap * (kv + rope),), dtypes.float, 3)
    kb = UOp.placeholder((kb_bytes,), dtypes.uint8, 4)
    vb = UOp.placeholder((vb_bytes,), dtypes.uint8, 5)
    scale = UOp.placeholder((1,), dtypes.float, 6)
    pos = UOp.placeholder((1,), dtypes.float, 7)
    scores = UOp.placeholder((heads * cap,), dtypes.float, 8)
    sink = UOp.sink(out, qn, qr, cache, kb, vb, scale, pos, scores,
                    arg=KernelInfo(f"rockchip_mla_decode_{heads}_{nope}_{rope}_{kv}_{vhead}_{cap}"))
    info = replace(ProgramInfo.from_sink(sink, renderer.target), outs=(0,), ins=tuple(range(1, 9)),
                   data_links=thread_split.DATA_LINKS)
    _PROGRAMS[key] = prog = UOp(Ops.PROGRAM, arg=info, src=(
      sink, UOp(Ops.LINEAR, src=(out, qn, qr, cache, kb, vb, scale, pos, scores)),
      UOp(Ops.SOURCE, arg=src), UOp(Ops.BINARY, arg=renderer.compiler.compile_cached(src))))
  return prog


def decode(q_nope: Tensor, q_rope: Tensor, cache: Tensor, kb: Tensor, vb: Tensor,
           scale: float, pos, scores: Tensor) -> Tensor:
  """(1,H,1,NOPE) x (1,H,1,ROPE) x (1,1,cap,ROPE+KV) -> (1,1,H*VHEAD) fp32."""
  heads, nope = q_nope.shape[-3], q_nope.shape[-1]
  rope = q_rope.shape[-1]
  cap, kv = cache.shape[2], cache.shape[3] - rope
  vhead = vb.numel() // (heads * (kv // BLOCK) * BYTES)
  kb_bytes, vb_bytes, _ = sizes(heads, nope, kv, rope, vhead)
  if (q_nope.shape != (1, heads, 1, nope) or q_rope.shape != (1, heads, 1, rope)
      or cache.ndim != 4 or cache.shape[1] != 1 or cache.dtype is not dtypes.float
      or cache.device != "CPU" or kb.numel() != kb_bytes or vb.numel() != vb_bytes
      or kb.dtype is not dtypes.uint8 or vb.dtype is not dtypes.uint8
      or scores.numel() != heads * cap):
    raise ValueError(f"mla_native geometry mismatch {q_nope.shape} {q_rope.shape} {cache.shape} "
                     f"kb {kb.shape} vb {vb.shape}")
  posb = Tensor([float(pos)], dtype=dtypes.float) if isinstance(pos, int) else Tensor.stack(Tensor(pos)).cast(dtypes.float)
  scaleb = Tensor([float(scale)], dtype=dtypes.float)
  out = UOp.alloc((heads * vhead,), dtypes.float, device="CPU", bind_on_realize=True)
  prog = _program(cap, heads, nope, rope, kv, vhead)
  call = prog.call(out, q_nope.contiguous().uop, q_rope.contiguous().uop, cache.contiguous().uop,
                   kb.uop, vb.uop, scaleb.uop, posb.uop, scores.uop)
  return Tensor(out.after(call)).reshape(1, 1, heads * vhead)
