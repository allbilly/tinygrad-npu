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

All heads share every cache row they dot, and the two passes used to re-read the whole latent
cache once per head in each (`score` then `pv`). The bodies below load each row once for four
heads (`mla_quad`) or two (`mla_pair`), which cuts the logical traffic 42.5 -> 10.6 MiB per call
at pos 512 without touching a single per-head operation order, so the output is bit-identical.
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
#: Heads per cache-row load in the score and value passes. Every head dots the same 576 KiB latent
#: cache, so the unbatched kernel read it twice per head: 42.5 MiB of logical traffic per call at
#: pos 512. Four heads per load is the widest block that keeps the score pass's 16 accumulators
#: inside armv8's 32 vector registers; the reference's wider blocking hit that ceiling and measured
#: +1.4..+66 % slower. 10 heads per group = 4 + 4 + 2, so the 2-head fallback is exercised on every
#: call and the 1-head body only when a geometry leaves a remainder.
HEAD_BLOCK = 4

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
   Cache is (cap, 288): 256 latent + 32 rope. Every head writes disjoint out/scores slices.

   Every head scores against the same cache rows, so a row load is the shared operand: `mla_quad`
   loads it once for four heads and `mla_pair` once for two, where the unbatched body loaded it once
   per head in each of the two passes (42.5 MiB of logical traffic per call at pos 512 -> 10.6 MiB
   for the quad). Each head keeps its own reduction order in every body: ascending c in the score
   dot, ascending t per output lane in the value pass, and the int8 `aq` quantise stays per head
   after that head's whole `a[]` exists, because its scale is a max over all 32-wide blocks.
   The three bodies are bit-identical to each other and to the unbatched kernel they replace. */
typedef struct {
  float *out; const float *qn, *qr, *cache; const U8 *kb, *vb;
  float scale; int pos; float *scores_all;
} MLAArgs;

/* quantise q_nope per 32-wide block, matching the weight blocks' granularity, then
   qa[c] = K[h,c,:] . qnq with each block's own activation scale */
static void mla_prep(const MLAArgs *m, int h, I8 *qnq, float *sq, float *qa) {
  for (int b = 0; b < {kb_blocks}; b++) {
    const float *src = m->qn + h * {nope} + b * 32;
    float32x4_t mx = vdupq_n_f32(0.0f);
    for (int i = 0; i < 8; i++) mx = vmaxnmq_f32(mx, vabsq_f32(vld1q_f32(src + 4 * i)));
    float mxv = vmaxnmvq_f32(mx);
    sq[b] = mxv > 0.0f ? mxv / 127.0f : 1.0f;
    for (int j = 0; j < 32; j++) {
      float v = src[j] / sq[b];
      qnq[b * 32 + j] = (I8)(v < -127.0f ? -127 : (v > 127.0f ? 127 : (int)(v < 0.0f ? v - 0.5f : v + 0.5f)));
    }
  }
  const U8 *K = m->kb + (long)h * {kb_head};
  for (int c = 0; c < {kv}; c++) {
    float acc = 0.0f;
    for (int b = 0; b < {kb_blocks}; b++) {
      const U8 *p = K + (long)(c * {kb_blocks} + b) * 34;
      acc += (float)q8_dot32((const I8 *)(p + 2), qnq + b * 32) * q8_scale(p) * sq[b];
    }
    qa[c] = acc;
  }
}

/* one key against one head: the c reduction in four independent lanes, then the rope tail as a
   scalar ascending sum continuing the same accumulation */
static float mla_score(const float *qa, const float *qr, const float *row) {
  float32x4_t a0 = vdupq_n_f32(0.0f), a1 = vdupq_n_f32(0.0f), a2 = vdupq_n_f32(0.0f), a3 = vdupq_n_f32(0.0f);
  for (int c = 0; c < {kv}; c += 16) {
    a0 = vfmaq_f32(a0, vld1q_f32(qa + c),      vld1q_f32(row + c));
    a1 = vfmaq_f32(a1, vld1q_f32(qa + c + 4),  vld1q_f32(row + c + 4));
    a2 = vfmaq_f32(a2, vld1q_f32(qa + c + 8),  vld1q_f32(row + c + 8));
    a3 = vfmaq_f32(a3, vld1q_f32(qa + c + 12), vld1q_f32(row + c + 12));
  }
  float s = vaddvq_f32(vaddq_f32(vaddq_f32(a0, a1), vaddq_f32(a2, a3)));
  for (int r = 0; r < {rope}; r++) s += qr[r] * row[{kv} + r];
  return s;
}

static void mla_soft(float *sc, int pos) {
  float smax = sc[0];
  for (int t = 1; t < pos; t++) if (sc[t] > smax) smax = sc[t];
  float sum = 0.0f;
  for (int t = 0; t < pos; t++) { sc[t] = __builtin_expf(sc[t] - smax); sum += sc[t]; }
  float inv = 1.0f / sum;
  for (int t = 0; t < pos; t++) sc[t] *= inv;
}

/* a[i] = sum_t p[t] * cache[t,i], then quantise a for the value projection. The i block is the
   outer loop so each lane's t chain lives in a register (ascending t, same fma as the unbatched
   body, which kept `a` in memory between t and therefore sums the same values in the same order). */
static void mla_value(const MLAArgs *m, int h, const float *a, I8 *aq, float *sa) {
  for (int b = 0; b < {vb_blocks}; b++) {
    const float *src = a + b * 32;
    float32x4_t mxv = vdupq_n_f32(0.0f);
    for (int i = 0; i < 8; i++) mxv = vmaxnmq_f32(mxv, vabsq_f32(vld1q_f32(src + 4 * i)));
    float mx = vmaxnmvq_f32(mxv);
    sa[b] = mx > 0.0f ? mx / 127.0f : 1.0f;
    for (int i = 0; i < 32; i++) {
      float v = src[i] / sa[b];
      aq[b * 32 + i] = (I8)(v < -127.0f ? -127 : (v > 127.0f ? 127 : (int)(v < 0.0f ? v - 0.5f : v + 0.5f)));
    }
  }
  const U8 *V = m->vb + (long)h * {vb_head};
  for (int j = 0; j < {vhead}; j++) {
    float acc = 0.0f;
    for (int b = 0; b < {vb_blocks}; b++) {
      const U8 *p = V + (long)(j * {vb_blocks} + b) * 34;
      acc += (float)q8_dot32((const I8 *)(p + 2), aq + b * 32) * q8_scale(p) * sa[b];
    }
    m->out[h * {vhead} + j] = acc;
  }
}

static void mla_head(const MLAArgs *m, int h) {
  I8 qnq[{nope}]; float sq[{kb_blocks}]; float qa[{kv}];
  mla_prep(m, h, qnq, sq, qa);
  const float *qr = m->qr + h * {rope};
  float *sc = m->scores_all + (long)h * {cap};
  for (int t = 0; t < m->pos; t++) sc[t] = mla_score(qa, qr, m->cache + (long)t * {row}) * m->scale;
  mla_soft(sc, m->pos);
  float a[{kv}];
  for (int i = 0; i < {kv}; i += 8) {
    float32x4_t a0 = vdupq_n_f32(0.0f), a1 = vdupq_n_f32(0.0f);
    for (int t = 0; t < m->pos; t++) {
      const float *row = m->cache + (long)t * {row} + i;
      const float32x4_t p = vdupq_n_f32(sc[t]);
      a0 = vfmaq_f32(a0, p, vld1q_f32(row));
      a1 = vfmaq_f32(a1, p, vld1q_f32(row + 4));
    }
    vst1q_f32(a + i, a0); vst1q_f32(a + i + 4, a1);
  }
  I8 aq[{kv}]; float sa[{vb_blocks}];
  mla_value(m, h, a, aq, sa);
}

#if {head_block} >= 2
/* two heads per cache-row load */
static void mla_pair(const MLAArgs *m, int h) {
  I8 qnq0[{nope}], qnq1[{nope}];
  float sq0[{kb_blocks}], sq1[{kb_blocks}];
  float qa0[{kv}], qa1[{kv}];
  mla_prep(m, h, qnq0, sq0, qa0);
  mla_prep(m, h + 1, qnq1, sq1, qa1);
  const float *qr0 = m->qr + (long)h * {rope}, *qr1 = qr0 + {rope};
  float *sc0 = m->scores_all + (long)h * {cap}, *sc1 = sc0 + {cap};
  for (int t = 0; t < m->pos; t++) {
    const float *row = m->cache + (long)t * {row};
    float32x4_t b00 = vdupq_n_f32(0.0f), b01 = vdupq_n_f32(0.0f), b02 = vdupq_n_f32(0.0f), b03 = vdupq_n_f32(0.0f);
    float32x4_t b10 = vdupq_n_f32(0.0f), b11 = vdupq_n_f32(0.0f), b12 = vdupq_n_f32(0.0f), b13 = vdupq_n_f32(0.0f);
    for (int c = 0; c < {kv}; c += 16) {
      const float32x4_t r0 = vld1q_f32(row + c), r1 = vld1q_f32(row + c + 4);
      const float32x4_t r2 = vld1q_f32(row + c + 8), r3 = vld1q_f32(row + c + 12);
      b00 = vfmaq_f32(b00, vld1q_f32(qa0 + c),      r0);
      b01 = vfmaq_f32(b01, vld1q_f32(qa0 + c + 4),  r1);
      b02 = vfmaq_f32(b02, vld1q_f32(qa0 + c + 8),  r2);
      b03 = vfmaq_f32(b03, vld1q_f32(qa0 + c + 12), r3);
      b10 = vfmaq_f32(b10, vld1q_f32(qa1 + c),      r0);
      b11 = vfmaq_f32(b11, vld1q_f32(qa1 + c + 4),  r1);
      b12 = vfmaq_f32(b12, vld1q_f32(qa1 + c + 8),  r2);
      b13 = vfmaq_f32(b13, vld1q_f32(qa1 + c + 12), r3);
    }
    float s0 = vaddvq_f32(vaddq_f32(vaddq_f32(b00, b01), vaddq_f32(b02, b03)));
    for (int r = 0; r < {rope}; r++) s0 += qr0[r] * row[{kv} + r];
    sc0[t] = s0 * m->scale;
    float s1 = vaddvq_f32(vaddq_f32(vaddq_f32(b10, b11), vaddq_f32(b12, b13)));
    for (int r = 0; r < {rope}; r++) s1 += qr1[r] * row[{kv} + r];
    sc1[t] = s1 * m->scale;
  }
  mla_soft(sc0, m->pos);
  mla_soft(sc1, m->pos);
  float a0[{kv}], a1[{kv}];
  for (int i = 0; i < {kv}; i += 8) {
    float32x4_t b00 = vdupq_n_f32(0.0f), b01 = vdupq_n_f32(0.0f);
    float32x4_t b10 = vdupq_n_f32(0.0f), b11 = vdupq_n_f32(0.0f);
    for (int t = 0; t < m->pos; t++) {
      const float *row = m->cache + (long)t * {row} + i;
      const float32x4_t r0 = vld1q_f32(row), r1 = vld1q_f32(row + 4);
      const float32x4_t p0 = vdupq_n_f32(sc0[t]), p1 = vdupq_n_f32(sc1[t]);
      b00 = vfmaq_f32(b00, p0, r0); b01 = vfmaq_f32(b01, p0, r1);
      b10 = vfmaq_f32(b10, p1, r0); b11 = vfmaq_f32(b11, p1, r1);
    }
    vst1q_f32(a0 + i, b00); vst1q_f32(a0 + i + 4, b01);
    vst1q_f32(a1 + i, b10); vst1q_f32(a1 + i + 4, b11);
  }
  I8 aq0[{kv}], aq1[{kv}];
  float sa0[{vb_blocks}], sa1[{vb_blocks}];
  mla_value(m, h, a0, aq0, sa0);
  mla_value(m, h + 1, a1, aq1, sa1);
}
#endif

#if {head_block} >= 4
/* four heads per cache-row load: 16 scan accumulators, the armv8 ceiling the reference measured
   (a wider block spills; its 8-unit qk blocking was 1.4-66 % slower than the unblocked arm) */
static void mla_quad(const MLAArgs *m, int h) {
  I8 qnq0[{nope}], qnq1[{nope}], qnq2[{nope}], qnq3[{nope}];
  float sq0[{kb_blocks}], sq1[{kb_blocks}], sq2[{kb_blocks}], sq3[{kb_blocks}];
  float qa0[{kv}], qa1[{kv}], qa2[{kv}], qa3[{kv}];
  mla_prep(m, h,     qnq0, sq0, qa0);
  mla_prep(m, h + 1, qnq1, sq1, qa1);
  mla_prep(m, h + 2, qnq2, sq2, qa2);
  mla_prep(m, h + 3, qnq3, sq3, qa3);
  const float *qr0 = m->qr + (long)h * {rope};
  const float *qr1 = qr0 + {rope}, *qr2 = qr1 + {rope}, *qr3 = qr2 + {rope};
  float *sc0 = m->scores_all + (long)h * {cap};
  float *sc1 = sc0 + {cap}, *sc2 = sc1 + {cap}, *sc3 = sc2 + {cap};
  for (int t = 0; t < m->pos; t++) {
    const float *row = m->cache + (long)t * {row};
    float32x4_t b00 = vdupq_n_f32(0.0f), b01 = vdupq_n_f32(0.0f), b02 = vdupq_n_f32(0.0f), b03 = vdupq_n_f32(0.0f);
    float32x4_t b10 = vdupq_n_f32(0.0f), b11 = vdupq_n_f32(0.0f), b12 = vdupq_n_f32(0.0f), b13 = vdupq_n_f32(0.0f);
    float32x4_t b20 = vdupq_n_f32(0.0f), b21 = vdupq_n_f32(0.0f), b22 = vdupq_n_f32(0.0f), b23 = vdupq_n_f32(0.0f);
    float32x4_t b30 = vdupq_n_f32(0.0f), b31 = vdupq_n_f32(0.0f), b32 = vdupq_n_f32(0.0f), b33 = vdupq_n_f32(0.0f);
    for (int c = 0; c < {kv}; c += 16) {
      const float32x4_t r0 = vld1q_f32(row + c), r1 = vld1q_f32(row + c + 4);
      const float32x4_t r2 = vld1q_f32(row + c + 8), r3 = vld1q_f32(row + c + 12);
      b00 = vfmaq_f32(b00, vld1q_f32(qa0 + c),      r0);
      b01 = vfmaq_f32(b01, vld1q_f32(qa0 + c + 4),  r1);
      b02 = vfmaq_f32(b02, vld1q_f32(qa0 + c + 8),  r2);
      b03 = vfmaq_f32(b03, vld1q_f32(qa0 + c + 12), r3);
      b10 = vfmaq_f32(b10, vld1q_f32(qa1 + c),      r0);
      b11 = vfmaq_f32(b11, vld1q_f32(qa1 + c + 4),  r1);
      b12 = vfmaq_f32(b12, vld1q_f32(qa1 + c + 8),  r2);
      b13 = vfmaq_f32(b13, vld1q_f32(qa1 + c + 12), r3);
      b20 = vfmaq_f32(b20, vld1q_f32(qa2 + c),      r0);
      b21 = vfmaq_f32(b21, vld1q_f32(qa2 + c + 4),  r1);
      b22 = vfmaq_f32(b22, vld1q_f32(qa2 + c + 8),  r2);
      b23 = vfmaq_f32(b23, vld1q_f32(qa2 + c + 12), r3);
      b30 = vfmaq_f32(b30, vld1q_f32(qa3 + c),      r0);
      b31 = vfmaq_f32(b31, vld1q_f32(qa3 + c + 4),  r1);
      b32 = vfmaq_f32(b32, vld1q_f32(qa3 + c + 8),  r2);
      b33 = vfmaq_f32(b33, vld1q_f32(qa3 + c + 12), r3);
    }
    float s0 = vaddvq_f32(vaddq_f32(vaddq_f32(b00, b01), vaddq_f32(b02, b03)));
    for (int r = 0; r < {rope}; r++) s0 += qr0[r] * row[{kv} + r];
    sc0[t] = s0 * m->scale;
    float s1 = vaddvq_f32(vaddq_f32(vaddq_f32(b10, b11), vaddq_f32(b12, b13)));
    for (int r = 0; r < {rope}; r++) s1 += qr1[r] * row[{kv} + r];
    sc1[t] = s1 * m->scale;
    float s2 = vaddvq_f32(vaddq_f32(vaddq_f32(b20, b21), vaddq_f32(b22, b23)));
    for (int r = 0; r < {rope}; r++) s2 += qr2[r] * row[{kv} + r];
    sc2[t] = s2 * m->scale;
    float s3 = vaddvq_f32(vaddq_f32(vaddq_f32(b30, b31), vaddq_f32(b32, b33)));
    for (int r = 0; r < {rope}; r++) s3 += qr3[r] * row[{kv} + r];
    sc3[t] = s3 * m->scale;
  }
  mla_soft(sc0, m->pos);
  mla_soft(sc1, m->pos);
  mla_soft(sc2, m->pos);
  mla_soft(sc3, m->pos);
  float a0[{kv}], a1[{kv}], a2[{kv}], a3[{kv}];
  for (int i = 0; i < {kv}; i += 8) {
    float32x4_t b00 = vdupq_n_f32(0.0f), b01 = vdupq_n_f32(0.0f);
    float32x4_t b10 = vdupq_n_f32(0.0f), b11 = vdupq_n_f32(0.0f);
    float32x4_t b20 = vdupq_n_f32(0.0f), b21 = vdupq_n_f32(0.0f);
    float32x4_t b30 = vdupq_n_f32(0.0f), b31 = vdupq_n_f32(0.0f);
    for (int t = 0; t < m->pos; t++) {
      const float *row = m->cache + (long)t * {row} + i;
      const float32x4_t r0 = vld1q_f32(row), r1 = vld1q_f32(row + 4);
      const float32x4_t p0 = vdupq_n_f32(sc0[t]), p1 = vdupq_n_f32(sc1[t]);
      const float32x4_t p2 = vdupq_n_f32(sc2[t]), p3 = vdupq_n_f32(sc3[t]);
      b00 = vfmaq_f32(b00, p0, r0); b01 = vfmaq_f32(b01, p0, r1);
      b10 = vfmaq_f32(b10, p1, r0); b11 = vfmaq_f32(b11, p1, r1);
      b20 = vfmaq_f32(b20, p2, r0); b21 = vfmaq_f32(b21, p2, r1);
      b30 = vfmaq_f32(b30, p3, r0); b31 = vfmaq_f32(b31, p3, r1);
    }
    vst1q_f32(a0 + i, b00); vst1q_f32(a0 + i + 4, b01);
    vst1q_f32(a1 + i, b10); vst1q_f32(a1 + i + 4, b11);
    vst1q_f32(a2 + i, b20); vst1q_f32(a2 + i + 4, b21);
    vst1q_f32(a3 + i, b30); vst1q_f32(a3 + i + 4, b31);
  }
  I8 aq0[{kv}], aq1[{kv}], aq2[{kv}], aq3[{kv}];
  float sa0[{vb_blocks}], sa1[{vb_blocks}], sa2[{vb_blocks}], sa3[{vb_blocks}];
  mla_value(m, h,     a0, aq0, sa0);
  mla_value(m, h + 1, a1, aq1, sa1);
  mla_value(m, h + 2, a2, aq2, sa2);
  mla_value(m, h + 3, a3, aq3, sa3);
}
#endif

static void mla_part(void **ctx, int unused, int group);
void mla_decode(unsigned char *restrict args) {
  void **ctx = (void **)args;
  if (RK_DISPATCH(mla_part, ctx, {threads}) != 0) for (int g = 0; g < {threads}; g++) mla_part(ctx, 0, g);
}
static void mla_part(void **ctx, int unused, int group) {
  (void)unused;
  MLAArgs m;
  m.out = (float *)ctx[0];
  m.qn = (const float *)ctx[1];
  m.qr = (const float *)ctx[2];
  m.cache = (const float *)ctx[3];
  m.kb = (const U8 *)ctx[4];
  m.vb = (const U8 *)ctx[5];
  m.scale = *(const float *)ctx[6];
  m.pos = (int)(*(const float *)ctx[7]);
  m.scores_all = (float *)ctx[8];
  /* Consecutive whole heads per group, so the four groups do the same number of heads ({heads}
     over {threads}) and the cache-row sharing is as even as the geometry allows: 10 = 4 + 4 + 2. */
  const int per = {heads} / {threads}, extra = {heads} % {threads};
  const int h0 = group * per + (group < extra ? group : extra);
  const int hn = per + (group < extra ? 1 : 0);
  for (int d = 0; d < hn; ) {
    const int left = hn - d;
#if {head_block} >= 4
    if (left >= 4) { mla_quad(&m, h0 + d); d += 4; continue; }
#endif
#if {head_block} >= 2
    if (left >= 2) { mla_pair(&m, h0 + d); d += 2; continue; }
#endif
    mla_head(&m, h0 + d); d += 1;
  }
}
"""


def _program(cap: int, heads: int, nope: int, rope: int, kv: int, vhead: int,
             head_block: int = HEAD_BLOCK) -> UOp:
  key = (cap, heads, nope, rope, kv, vhead, head_block)
  if (prog := _PROGRAMS.get(key)) is None:
    import thread_split
    if not thread_split.pool_ready():
      raise RuntimeError("mla_native needs the pool registered (thread_split.install)")
    kb_blocks, vb_blocks = nope // BLOCK, kv // BLOCK
    kb_bytes, vb_bytes, _ = sizes(heads, nope, kv, rope, vhead)
    src = thread_split.POOL_PRELUDE + _HELPERS + _render(_C,
      heads=heads, nope=nope, rope=rope, kv=kv, vhead=vhead, threads=THREADS, head_block=head_block,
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
                    arg=KernelInfo(f"rockchip_mla_decode_{heads}_{nope}_{rope}_{kv}_{vhead}_{cap}_{head_block}"))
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
