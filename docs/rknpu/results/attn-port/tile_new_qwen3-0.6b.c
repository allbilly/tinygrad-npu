/* Causal GQA attention for the CPU host: 16 heads / 4 kv heads / 256 dim, fp16 KV cache.
 *
 * The cache is fp16 and stays fp16: the kernel converts inline in both passes. The earlier
 * `const float *` signature forced `kv.float()` in the graph, which converted the whole
 * (2,4,512,256) buffer -- 243.5 us per call at any key length (measured, spread 0.6%,
 * docs/rknpu/results/attn-port/bench.py) against 13.8 us of actual kernel savings. fp16->fp32 is
 * exact, so the arithmetic below is bitwise identical to the fp32-input version.
 *
 * The generated kernel this replaces costs 252 ms per block at B=1,T=128 -- 1.06 GFLOP/s against
 * the ~11 GFLOP/s these cores reach. This is a straightforward float4 implementation at 15.28
 * GFLOP/s, 17.54 ms per block, within 5.0e-06 of an fp64 reference.
 *
 * Interface note: the KV side is the *whole* cache buffer (2, B, KVH, CAP, D), not the symbolic
 * slice `cache[..., :start_pos+T, :]`. tinygrad cannot build a placeholder for a symbolic extent
 * ("no placeholder-like on symbolic shape"), and the cache buffer is concrete, so the kernel takes
 * the buffer plus `start_pos` as a runtime int and indexes by absolute position.
 *
 *   scores[j] = (q_i . k_j) * (1/sqrt(D))   for j <= pos+i        (causal, absolute positions)
 *   p         = softmax(scores)
 *   out_i     = sum_j p[j] * v_j
 *
 * -nostdlib, so exp comes from a polynomial exp2 (the same coefficients the reference uses).
 * Entry follows the CPU ABI: one packed argument buffer, entry the only non-static function.
 */
#include <stddef.h>

typedef float F4 __attribute__((vector_size(16), aligned(1)));
typedef __fp16 H4 __attribute__((vector_size(8), aligned(1)));

#define EXP2_POLY(s) ((((((0.00015359208919107914f*(s)+0.0013392627006396651f)*(s) \
  +0.009618384763598442f)*(s)+0.055503472685813904f)*(s)+0.24022644758224487f)*(s) \
  +0.6931471824645996f)*(s)+1.0f)

static inline float exp2_scalar(float x) {
  float q = x < 0.0f ? x - 0.5f : x + 0.5f;
  int qi = (int)q;
  float s = x - (float)qi;
  union { float f; int i; } u;
  u.f = EXP2_POLY(s);
  u.i += qi * 0x800000;
  return u.f;
}

#ifndef TOK
#define TOK 128
#endif
#ifndef CAP
#define CAP 512
#endif

#define H_ 16
#define KVH_ 8
#define D_ 128

static void attn_row(float *out, const float *q, const __fp16 *k, const __fp16 *v,
                     int i, int pos, int bh_q, int bh_kv);
/* Four-way split over heads through librkpool. Heads are independent: each writes its own
 * (bh_q, i, :) output rows and reads only the cache, so the partition is exact.
 * The dispatcher address is baked in as an integer because file-scope data in a jit_loader'd
 * kernel resolves to address 0 on this tree (see thread_split.py). */
typedef void rk_fn_t(void **, int, int);
extern int rk_run(rk_fn_t *, void **, int);
static void rockchip_attn_part(void *args, int group);
static void rockchip_attn_group(void **ctx, int unused, int group);
void rockchip_attn(void *args) {
  void *ctx[1];
  ctx[0] = args;
#if 0
  if (((int (*)(rk_fn_t *, void **, int))0ULL)(rockchip_attn_group, ctx, 4) != 0)
#endif
    for (int g = 0; g < 4; g++) rockchip_attn_part(args, g);
}

static void rockchip_attn_group(void **ctx, int unused, int group) {
  (void)unused;
  rockchip_attn_part(ctx[0], group);
}

static void attn_row(float *out, const float *q, const __fp16 *k, const __fp16 *v,
                     int i, int pos, int bh_q, int bh_kv) {
  float scores[CAP];
  const int last = pos + i;                     /* absolute index of the last visible key */
  const float inv = 0.088388348f;               /* 1/sqrt(256) */
  const float *qi = q + ((size_t)bh_q * TOK + i) * D_;
  for (int j = 0; j <= last; j++) {
    const __fp16 *kj = k + ((size_t)bh_kv * CAP + j) * D_;
    F4 acc = (F4){0, 0, 0, 0};
    for (int d = 0; d < D_; d += 4)
      acc = acc + *(const F4 *)(qi + d) * __builtin_convertvector(*(const H4 *)(kj + d), F4);
    scores[j] = (acc[0] + acc[1] + acc[2] + acc[3]) * inv;
  }
  float mx = scores[0];
  for (int j = 1; j <= last; j++) if (scores[j] > mx) mx = scores[j];
  const float log2e = 1.4426950216293335f;
  float sum = 0.0f;
  for (int j = 0; j <= last; j++) { scores[j] = exp2_scalar((scores[j] - mx) * log2e); sum += scores[j]; }
  const float inv_sum = 1.0f / sum;
  for (int j = 0; j <= last; j++) scores[j] *= inv_sum;
  float *oi = out + ((size_t)bh_q * TOK + i) * D_;
  for (int d = 0; d < D_; d += 4) *(F4 *)(oi + d) = (F4){0, 0, 0, 0};
  for (int j = 0; j <= last; j++) {
    const float p = scores[j];
    const __fp16 *vj = v + ((size_t)bh_kv * CAP + j) * D_;
    const F4 pv = (F4){p, p, p, p};
    for (int d = 0; d < D_; d += 4)
      *(F4 *)(oi + d) = *(F4 *)(oi + d) + pv * __builtin_convertvector(*(const H4 *)(vj + d), F4);
  }
}


/* Four queries share each K/V row. `attn_row` re-read the visible K and V slice for every query, which
 * is ~16 KB of cache traffic per (head, query) row and measured 2.59 ms/layer on Qwen3-0.6B against a
 * ~1.1 ms memory bound. Each query's own arithmetic is unchanged - the dot runs over the same d order,
 * max/exp/sum ascend over the same j range, and the PV accumulation ascends over j - so the result must
 * be bitwise identical, which docs/rknpu/results/attn-port/check_tile.py verifies on identical buffers. */
#define QB 4
static void attn_tile(float *out, const float *q, const __fp16 *k, const __fp16 *v,
                      int i0, int nq, int pos, int bh_q, int bh_kv) {
  float sc[QB][CAP];
  const float inv = 0.088388348f;
  const float log2e = 1.4426950216293335f;
  const float *qp[QB];
  float *op[QB];
  int lastq[QB], lastmax = -1;
  for (int t = 0; t < nq; t++) {
    qp[t] = q + ((size_t)bh_q * TOK + i0 + t) * D_;
    op[t] = out + ((size_t)bh_q * TOK + i0 + t) * D_;
    lastq[t] = pos + i0 + t;
    if (lastq[t] > lastmax) lastmax = lastq[t];
  }
  for (int j = 0; j <= lastmax; j++) {
    const __fp16 *kj = k + ((size_t)bh_kv * CAP + j) * D_;
    for (int t = 0; t < nq; t++) {
      if (j > lastq[t]) continue;
      F4 acc = (F4){0, 0, 0, 0};
      for (int d = 0; d < D_; d += 4)
        acc = acc + *(const F4 *)(qp[t] + d) * __builtin_convertvector(*(const H4 *)(kj + d), F4);
      sc[t][j] = (acc[0] + acc[1] + acc[2] + acc[3]) * inv;
    }
  }
  for (int t = 0; t < nq; t++) {
    float mx = sc[t][0];
    for (int j = 1; j <= lastq[t]; j++) if (sc[t][j] > mx) mx = sc[t][j];
    float sum = 0.0f;
    for (int j = 0; j <= lastq[t]; j++) { sc[t][j] = exp2_scalar((sc[t][j] - mx) * log2e); sum += sc[t][j]; }
    const float inv_sum = 1.0f / sum;
    for (int j = 0; j <= lastq[t]; j++) sc[t][j] *= inv_sum;
    for (int d = 0; d < D_; d += 4) *(F4 *)(op[t] + d) = (F4){0, 0, 0, 0};
  }
  for (int j = 0; j <= lastmax; j++) {
    const __fp16 *vj = v + ((size_t)bh_kv * CAP + j) * D_;
    for (int t = 0; t < nq; t++) {
      if (j > lastq[t]) continue;
      const float p = sc[t][j];
      const F4 pv = (F4){p, p, p, p};
      for (int d = 0; d < D_; d += 4)
        *(F4 *)(op[t] + d) = *(F4 *)(op[t] + d) + pv * __builtin_convertvector(*(const H4 *)(vj + d), F4);
    }
  }
}

static void rockchip_attn_part(void *args, int group) {
  float *out = *(float **)args;
  const float *q = *((const float **)args + 1);
  const __fp16 *kv = *((const __fp16 **)args + 2);
  const int pos = (int)(*(*((const float **)args + 3)));
  const __fp16 *k = kv;
  const __fp16 *v = kv + (size_t)KVH_ * CAP * D_;
  const int first = H_ * group / 4, last = H_ * (group + 1) / 4;
  for (int h = first; h < last; h++) {
    const int bh_q = h, bh_kv = h / (H_ / KVH_);
    for (int i0 = 0; i0 < TOK; i0 += QB)
      attn_tile(out, q, k, v, i0, (TOK - i0 < QB ? TOK - i0 : QB), pos, bh_q, bh_kv);
  }
}

