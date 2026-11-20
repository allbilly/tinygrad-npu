/* Three decode-attention kernels on identical data, one translation unit.
 *
 * A `attn_fp32`  — the shipped `extra/rockchip/attn.c` inner loop: K/V are `const float *` and the
 *                  accumulator is the output buffer in DRAM (read-modify-write per key).
 * B `attn_fp16`  — the same code reading `const __fp16 *` and converting inline (the arm the
 *                  earlier ABBA refuted at median 0.977).
 * C `attn_ref`   — the reference's decode shape (`~/tinygrad/tinygrad/llm/kernels/rockchip_cpu.py`,
 *                  `rockchip_cpu_attention`): fp16 K/V, q hoisted to float4, the value
 *                  accumulator and the softmax held in local arrays, one pass over `used`.
 *
 * All packed-args so they drop into this tree's CPU ABI unchanged. `-DPHASE` adds clock_gettime
 * around the three inner phases and publishes them in `phase_ns` (measurement build only).
 *
 * Every arm computes exactly: out[h] = sum_t softmax((q[h].k[t])/sqrt(256)) v[t]
 */
#include <stddef.h>
#ifdef PHASE
#include <time.h>
static double now_ns(void) {
  struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t);
  return (double)t.tv_sec * 1e9 + (double)t.tv_nsec;
}
double phase_ns[3];   /* 0 score pass, 1 softmax, 2 value pass */
#endif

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

#define H_ 16
#define KVH_ 4
#define D_ 256
#define CAP 512

/* ---- A: shipped, fp32 K/V, accumulator in `out` ---- */
static void row_fp32(float *out, const float *q, const float *k, const float *v,
                     int pos, int bh_q, int bh_kv) {
  float scores[CAP];
  const int last = pos;
  const float inv = 1.0f / 16.0f;
  const float *qi = q + (size_t)bh_q * D_;
  for (int j = 0; j <= last; j++) {
    const float *kj = k + ((size_t)bh_kv * CAP + j) * D_;
    F4 acc = (F4){0, 0, 0, 0};
    for (int d = 0; d < D_; d += 4) acc = acc + *(const F4 *)(qi + d) * *(const F4 *)(kj + d);
    scores[j] = (acc[0] + acc[1] + acc[2] + acc[3]) * inv;
  }
  float mx = scores[0];
  for (int j = 1; j <= last; j++) if (scores[j] > mx) mx = scores[j];
  float sum = 0.0f;
  for (int j = 0; j <= last; j++) { scores[j] = exp2_scalar((scores[j] - mx) * 1.4426950216293335f); sum += scores[j]; }
  const float inv_sum = 1.0f / sum;
  for (int j = 0; j <= last; j++) scores[j] *= inv_sum;
  float *oi = out + (size_t)bh_q * D_;
  for (int d = 0; d < D_; d += 4) *(F4 *)(oi + d) = (F4){0, 0, 0, 0};
  for (int j = 0; j <= last; j++) {
    const float p = scores[j];
    const float *vj = v + ((size_t)bh_kv * CAP + j) * D_;
    const F4 pv = (F4){p, p, p, p};
    for (int d = 0; d < D_; d += 4) *(F4 *)(oi + d) = *(F4 *)(oi + d) + pv * *(const F4 *)(vj + d);
  }
}

void attn_fp32(void *args) {
  float *out = *(float **)args;
  const float *q = *((const float **)args + 1);
  const float *kv = *((const float **)args + 2);
  const int pos = (int)*((const float *)*((const float **)args + 3));
  const float *k = kv, *v = kv + (size_t)KVH_ * CAP * D_;
  for (int h = 0; h < H_; h++) row_fp32(out, q, k, v, pos, h, h / (H_ / KVH_));
}

/* ---- B: same loop, fp16 K/V converted inline ---- */
static void row_fp16(float *out, const float *q, const __fp16 *k, const __fp16 *v,
                     int pos, int bh_q, int bh_kv) {
  float scores[CAP];
  const int last = pos;
  const float inv = 1.0f / 16.0f;
  const float *qi = q + (size_t)bh_q * D_;
  for (int j = 0; j <= last; j++) {
    const __fp16 *kj = k + ((size_t)bh_kv * CAP + j) * D_;
    F4 acc = (F4){0, 0, 0, 0};
    for (int d = 0; d < D_; d += 4) acc = acc + *(const F4 *)(qi + d) * __builtin_convertvector(*(const H4 *)(kj + d), F4);
    scores[j] = (acc[0] + acc[1] + acc[2] + acc[3]) * inv;
  }
  float mx = scores[0];
  for (int j = 1; j <= last; j++) if (scores[j] > mx) mx = scores[j];
  float sum = 0.0f;
  for (int j = 0; j <= last; j++) { scores[j] = exp2_scalar((scores[j] - mx) * 1.4426950216293335f); sum += scores[j]; }
  const float inv_sum = 1.0f / sum;
  for (int j = 0; j <= last; j++) scores[j] *= inv_sum;
  float *oi = out + (size_t)bh_q * D_;
  for (int d = 0; d < D_; d += 4) *(F4 *)(oi + d) = (F4){0, 0, 0, 0};
  for (int j = 0; j <= last; j++) {
    const float p = scores[j];
    const __fp16 *vj = v + ((size_t)bh_kv * CAP + j) * D_;
    const F4 pv = (F4){p, p, p, p};
    for (int d = 0; d < D_; d += 4) *(F4 *)(oi + d) = *(F4 *)(oi + d) + pv * __builtin_convertvector(*(const H4 *)(vj + d), F4);
  }
}

void attn_fp16(void *args) {
  float *out = *(float **)args;
  const float *q = *((const float **)args + 1);
  const __fp16 *kv = *((const __fp16 **)args + 2);
  const int pos = (int)*((const float *)*((const float **)args + 3));
  const __fp16 *k = kv, *v = kv + (size_t)KVH_ * CAP * D_;
  for (int h = 0; h < H_; h++) row_fp16(out, q, k, v, pos, h, h / (H_ / KVH_));
}

/* ---- C: reference decode shape ---- */
void attn_ref(void *args) {
  float *out = *(float **)args;
  const float *query = *((const float **)args + 1);
  const __fp16 *cache = *((const __fp16 **)args + 2);
  const int used = (int)*((const float *)*((const float **)args + 3)) + 1;
#ifdef PHASE
  double t0 = now_ns(); phase_ns[0] = phase_ns[1] = phase_ns[2] = 0;
#endif
  for (int head = 0; head < H_; head++) {
    const __fp16 *keys = cache + (size_t)(head / (H_ / KVH_)) * CAP * D_;
    const __fp16 *values = keys + (size_t)KVH_ * CAP * D_;
    const F4 *q = (const F4 *)(query + (size_t)head * D_);
    float scores[CAP], maximum = -__builtin_inff(), total = 0.0f;
    for (int t = 0; t < used; t++) {
      const H4 *key = (const H4 *)(keys + (size_t)t * D_);
      F4 acc = {0, 0, 0, 0};
      for (int c = 0; c < D_ / 4; c++) acc = acc + q[c] * __builtin_convertvector(key[c], F4);
      float score = ((acc[0] + acc[1]) + acc[2]) + acc[3];
      scores[t] = score * 0.0625f;                      /* 1/sqrt(256) */
      if (scores[t] > maximum) maximum = scores[t];
    }
#ifdef PHASE
    double t1 = now_ns(); phase_ns[0] += t1 - t0;
#endif
    for (int t = 0; t < used; t++) { scores[t] = exp2_scalar((scores[t] - maximum) * 1.4426950216293335f); total += scores[t]; }
#ifdef PHASE
    double t2 = now_ns(); phase_ns[1] += t2 - t1;
#endif
    F4 accum[D_ / 4];
    for (int c = 0; c < D_ / 4; c++) accum[c] = (F4){0, 0, 0, 0};
    for (int t = 0; t < used; t++) {
      const H4 *value = (const H4 *)(values + (size_t)t * D_);
      float p = scores[t] / total;
      for (int c = 0; c < D_ / 4; c++) accum[c] = accum[c] + (F4){p, p, p, p} * __builtin_convertvector(value[c], F4);
    }
    for (int c = 0; c < D_ / 4; c++) ((F4 *)(out + (size_t)head * D_))[c] = accum[c];
#ifdef PHASE
    double t3 = now_ns(); phase_ns[2] += t3 - t2; t0 = t3;
#endif
  }
}

/* ---- D: the reference's dispatch shape -- the same kernel, 4 KV-group parts through the pool ----
 * Each part owns heads [4g, 4g+4) and writes disjoint output rows, so the split is bit-exact. */
typedef void rk_fn_t(void **, int, int);
extern int rk_run(rk_fn_t *, void **, int);
static void attn_part(void **ctx, int unused, int group) {
  (void)unused;
  float *out = *(float **)ctx[0];
  const float *query = *((const float **)ctx[0] + 1);
  const __fp16 *cache = *((const __fp16 **)ctx[0] + 2);
  const int used = (int)*((const float *)*((const float **)ctx[0] + 3)) + 1;
  for (int head = group * (H_ / 4); head < (group + 1) * (H_ / 4); head++) {
    const __fp16 *keys = cache + (size_t)(head / (H_ / KVH_)) * CAP * D_;
    const __fp16 *values = keys + (size_t)KVH_ * CAP * D_;
    const F4 *q = (const F4 *)(query + (size_t)head * D_);
    float scores[CAP], maximum = -__builtin_inff(), total = 0.0f;
    for (int t = 0; t < used; t++) {
      const H4 *key = (const H4 *)(keys + (size_t)t * D_);
      F4 acc = {0, 0, 0, 0};
      for (int c = 0; c < D_ / 4; c++) acc = acc + q[c] * __builtin_convertvector(key[c], F4);
      float score = ((acc[0] + acc[1]) + acc[2]) + acc[3];
      scores[t] = score * 0.0625f;
      if (scores[t] > maximum) maximum = scores[t];
    }
    for (int t = 0; t < used; t++) { scores[t] = exp2_scalar((scores[t] - maximum) * 1.4426950216293335f); total += scores[t]; }
    F4 accum[D_ / 4];
    for (int c = 0; c < D_ / 4; c++) accum[c] = (F4){0, 0, 0, 0};
    for (int t = 0; t < used; t++) {
      const H4 *value = (const H4 *)(values + (size_t)t * D_);
      float p = scores[t] / total;
      for (int c = 0; c < D_ / 4; c++) accum[c] = accum[c] + (F4){p, p, p, p} * __builtin_convertvector(value[c], F4);
    }
    for (int c = 0; c < D_ / 4; c++) ((F4 *)(out + (size_t)head * D_))[c] = accum[c];
  }
}

void attn_ref_split(void *args) {
  void *ctx[1] = {args};
  if (((int (*)(rk_fn_t *, void **, int))RK_POOL_ADDR_ULL)(attn_part, ctx, 4) != 0)
    for (int g = 0; g < 4; g++) attn_part(ctx, 0, g);
}

/* ---- E: the pool floor, measured in this process: 4 no-op parts, no kernel work ---- */
static void noop_part(void **ctx, int unused, int group) { (void)ctx; (void)unused; (void)group; }
void attn_noop(void *args) {
  void *ctx[1] = {args};
  if (((int (*)(rk_fn_t *, void **, int))RK_POOL_ADDR_ULL)(noop_part, ctx, 4) != 0)
    for (int g = 0; g < 4; g++) noop_part(ctx, 0, g);
}

/* ---- the cast the shipped path pays before every call: fp16 (2,KVH,CAP,D) -> fp32 ---- */
void cast_kv(void *args) {
  const float *dst = *(const float **)args;
  const __fp16 *src = *((const __fp16 **)args + 1);
  const size_t n = 2 * KVH_ * CAP * D_;
  for (size_t i = 0; i < n; i += 4)
    *(F4 *)(dst + i) = __builtin_convertvector(*(const H4 *)(src + i), F4);
}
