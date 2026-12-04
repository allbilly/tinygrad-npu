#pragma clang fp contract(off)

/* Scalar twin of `qz_row` that normalises first: same max scan, same `x * (1/scale)`, same
   `__builtin_nearbyintf` and the same +-127 clamp.
   The rms multiplier is computed HERE, from the activation, not passed in as a tensor: a CPU
   program reads its tensor arguments through a pointer slot, and a tensor produced inside the
   capture is not ordered against that read - the FFN's denominator depends on the attention
   submits, so a passed-in value raced them and read stale memory (mistake.md M391). Computing it
   from `xr` makes the plan depend on nothing but `x`, which IS a scheduled kernel input, and it
   also deletes the graph's own reduce + rsqrt passes.
   params[11] is the fp16 rmsnorm weight, params[12] carries `eps` as its low 32 bits. */
/* SDK prefill layout: the int8 activation lands as (k/16, rows, 16) - sixteen consecutive
   k-values contiguous, interleaved across rows by 16-block - the device's native lhs order,
   instead of the row-major (rows, k) qz_row_n produces. Same arithmetic, same scales; only the
   byte order differs. Selected via qzfn when SDK_PREFILL_PACK is true (default off), so this is
   dead code on the shipped path. The tail zeroes its OWN slots - a row-major tail would land on
   other rows' activations under this layout. */
static void qz_row_n_pack(const float *xr, int depth, int k, signed char *o, float *scale_out,
                          const __fp16 *w, float eps, int r, int rows) {
  float ss = 0.0f;
  for (int i = 0; i < depth; i++) ss += xr[i] * xr[i];
  const float rms = 1.0f / __builtin_sqrtf(ss / (float)depth + eps);
  float largest = 0.0f;
  for (int i = 0; i < depth; i++) {
    float v = (xr[i] * rms) * (float)w[i];
    float a = v < 0.0f ? -v : v;
    if (a > largest) largest = a;
  }
  float scale = largest / 127.0f;
  if (scale < 1e-8f) scale = 1e-8f;
  *scale_out = scale;
  float inv = 1.0f / scale;
  for (int i = 0; i < k; i++) o[((i/16)*rows + r)*16 + i%16] = 0;
  for (int i = 0; i < depth; i++) {
    float v = (xr[i] * rms) * (float)w[i];
    float q = __builtin_nearbyintf(v * inv);
    if (q > 127.0f) q = 127.0f;
    if (q < -127.0f) q = -127.0f;
    o[((i/16)*rows + r)*16 + i%16] = (signed char)q;
  }
}

static void qz_row_n(const float *xr, int depth, int k, signed char *o, float *scale_out,
                     const __fp16 *w, float eps) {
  float ss = 0.0f;
  for (int i = 0; i < depth; i++) ss += xr[i] * xr[i];
  const float rms = 1.0f / __builtin_sqrtf(ss / (float)depth + eps);
  float largest = 0.0f;
  for (int i = 0; i < depth; i++) {
    float v = (xr[i] * rms) * (float)w[i];
    float a = v < 0.0f ? -v : v;
    if (a > largest) largest = a;
  }
  float scale = largest / 127.0f;
  if (scale < 1e-8f) scale = 1e-8f;
  *scale_out = scale;
  float inv = 1.0f / scale;
  for (int i = 0; i < depth; i++) {
    float v = (xr[i] * rms) * (float)w[i];
    float q = __builtin_nearbyintf(v * inv);
    if (q > 127.0f) q = 127.0f;
    if (q < -127.0f) q = -127.0f;
    o[i] = (signed char)q;
  }
  for (int i = depth; i < k; i++) o[i] = 0;
}
#if defined(__aarch64__)
#include <arm_neon.h>
static void qz_row(const float *xr, int depth, int k, signed char *o, float *scale_out) {
  float32x4_t vmax = vdupq_n_f32(0.0f);
  const float32x4_t zero = vdupq_n_f32(0.0f);
  int i = 0;
  for (; i + 4 <= depth; i += 4) {
    float32x4_t a = vabsq_f32(vld1q_f32(xr + i));
    /* The scalar loop is `if (a > largest)`, which IGNORES NaN; vmaxq_f32 propagates it, and one
       NaN lane then makes the row's scale NaN, which zeroes every code and collapses the model.
       NaN test is `a != a` (vceqq is false for NaN, so negate it) -- NOT `a < a`, which is also
       false for NaN. Substituting 0 is exact because `largest` starts at 0 and every term is
       |x| >= 0, so a dropped NaN leaves the result unchanged, exactly as the scalar compare does. */
    a = vbslq_f32(vmvnq_u32(vceqq_f32(a, a)), zero, a);
    vmax = vmaxq_f32(vmax, a);
  }
  float largest = vmaxvq_f32(vmax);
  for (; i < depth; i++) { float a = xr[i] < 0.0f ? -xr[i] : xr[i]; if (a > largest) largest = a; }
  float scale = largest / 127.0f;
  if (scale < 1e-8f) scale = 1e-8f;
  *scale_out = scale;
  const float32x4_t vinv = vdupq_n_f32(1.0f / scale);
  const int32x4_t lo = vdupq_n_s32(-127), hi = vdupq_n_s32(127);
  i = 0;
  for (; i + 4 <= depth; i += 4) {
    int32x4_t q = vcvtnq_s32_f32(vmulq_f32(vld1q_f32(xr + i), vinv));
    q = vminq_s32(vmaxq_s32(q, lo), hi);
    int16x4_t n = vmovn_s32(q);
    int8x8_t b = vmovn_s16(vcombine_s16(n, n));
    int32_t packed = vget_lane_s32(vreinterpret_s32_s8(b), 0);
    __builtin_memcpy(o + i, &packed, 4);
  }
  for (; i < depth; i++) {
    float q = __builtin_nearbyintf(xr[i] * (1.0f / scale));
    if (q > 127.0f) q = 127.0f;
    if (q < -127.0f) q = -127.0f;
    o[i] = (signed char)q;
  }
  for (int j = depth; j < k; j++) o[j] = 0;
}
#else
static void qz_row(const float *xr, int depth, int k, signed char *o, float *scale_out) {
  float largest = 0.0f;
  for (int i = 0; i < depth; i++) { float a = xr[i] < 0.0f ? -xr[i] : xr[i]; if (a > largest) largest = a; }
  float scale = largest / 127.0f;
  if (scale < 1e-8f) scale = 1e-8f;
  *scale_out = scale;
  float inv = 1.0f / scale;
  for (int i = 0; i < depth; i++) {
    float q = __builtin_nearbyintf(xr[i] * inv);
    if (q > 127.0f) q = 127.0f;
    if (q < -127.0f) q = -127.0f;
    o[i] = (signed char)q;
  }
  for (int i = depth; i < k; i++) o[i] = 0;
}
#endif

typedef unsigned int U32;
typedef unsigned long long U64;
extern int ioctl(int,unsigned long,...);
extern int clock_gettime(int,void*);
struct Sync {U32 flags,reserved;U64 object,offset,size;} __attribute__((packed));
struct Submit {U32 flags,timeout,start,number,counter;int priority;U64 object,regcfg,base,user;
               U32 mask;int fence;U32 subcores[10];} __attribute__((packed));
static __attribute__((always_inline)) inline int sync_mem(int fd,U32 flags,U64 object,U64 size) {
  struct Sync sync={flags,0,object,0,size};
  return ioctl(fd,3223348293UL,&sync);
}
void rockchip_linear(void *args) {
  float *out = *(float**)args;
  const float *x = *((const float**)args + 1);
  const U64 *params = *((const U64**)args + 2);
  int fd = (int)params[7];
  U64 *stats = (U64*)params[8];
  unsigned char *payload = (unsigned char*)params[0];
  const int *raw = (const int*)params[1];
  const float *r = *((const float **)args + 3);
  const float *w_scale = (const float*)params[2];
  volatile int *status = (volatile int*)params[3];
  float *scales = (float*)payload;
  signed char *codes = (signed char*)(payload + 64);
  int err = 0;
  if ((int)params[9] == 0) { long q0[2], q1[2];
  clock_gettime(1,q0);
  for (int row = 0; row < 1; row++) {
    const float *xr = x + (long)(0+row)*2048 + 0;
    signed char *o = codes + (long)row*2048;
    qz_row(xr, 2048, 2048, o, scales + row);
    if (params[12]) { float *d = (float*)params[12];
      for (int i = 0; i < 2048; i++) d[(long)row*2048 + i] = (float)xr[i]; }
  }
  clock_gettime(1,q1);
  stats[4] += (U64)(q1[0]-q0[0])*1000000000ULL + (U64)(q1[1]-q0[1]);; if (3 >= 0) stats[32 + 3] += (U64)(q1[0]-q0[0])*1000000000ULL + (U64)(q1[1]-q0[1]); }
  if (!err) {
    long y0[2], y1[2];
    clock_gettime(1,y0);
    err = sync_mem(fd,1,params[5],4096ULL);
    clock_gettime(1,y1);
    stats[5] += (U64)(y1[0]-y0[0])*1000000000ULL + (U64)(y1[1]-y0[1]);; if (3 >= 0) stats[40 + 3] += (U64)(y1[0]-y0[0])*1000000000ULL + (U64)(y1[1]-y0[1]);
  }

  if (!err) {
    long t0[2], t1[2];
    clock_gettime(1,t0);
    struct Submit submit={5,6000,0,3,0,0,params[4],0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};
    err = ioctl(fd,3228066881UL,&submit);
    clock_gettime(1,t1);
    stats[0] += (U64)(t1[0]-t0[0])*1000000000ULL + (U64)(t1[1]-t0[1]);; if (3 >= 0) stats[24 + 3] += (U64)(t1[0]-t0[0])*1000000000ULL + (U64)(t1[1]-t0[1]);
    stats[7] += (U64)submit.user;
    { if (3 >= 0) { stats[16 + 3] += (U64)submit.user; stats[56 + 3] += 1; } }
    stats[1] += 1;
    stats[2] += 3;
  }

  if (!err) {
    long y0[2], y1[2];
    clock_gettime(1,y0);
    err = sync_mem(fd,2,params[6],8192ULL);
    clock_gettime(1,y1);
    stats[5] += (U64)(y1[0]-y0[0])*1000000000ULL + (U64)(y1[1]-y0[1]);; if (3 >= 0) stats[40 + 3] += (U64)(y1[0]-y0[0])*1000000000ULL + (U64)(y1[1]-y0[1]);
  }
  if (err) { *status = err; return; }
  { long d0[2], d1[2];
  clock_gettime(1,d0);
  for (int g = 0; g < 1; g++) {
  for (int row = 0; row < 1; row++) {
    const int *src = raw + g*2048 + 0 + (long)row*704;
    float *dst = out + (long)(g*1+row)*2048 + 0;
    float a = scales[g*1+row];
    for (int j = 0; j < 704; j++) dst[j] = (float)src[j] * a * w_scale[0 + j] + r[(long)(g*1+row)*2048 + 0 + j];
  }}
  for (int g = 0; g < 1; g++) {
  for (int row = 0; row < 1; row++) {
    const int *src = raw + g*2048 + 704 + (long)row*704;
    float *dst = out + (long)(g*1+row)*2048 + 704;
    float a = scales[g*1+row];
    for (int j = 0; j < 704; j++) dst[j] = (float)src[j] * a * w_scale[704 + j] + r[(long)(g*1+row)*2048 + 704 + j];
  }}
  for (int g = 0; g < 1; g++) {
  for (int row = 0; row < 1; row++) {
    const int *src = raw + g*2048 + 1408 + (long)row*640;
    float *dst = out + (long)(g*1+row)*2048 + 1408;
    float a = scales[g*1+row];
    for (int j = 0; j < 640; j++) dst[j] = (float)src[j] * a * w_scale[1408 + j] + r[(long)(g*1+row)*2048 + 1408 + j];
  }}
  clock_gettime(1,d1);
  stats[6] += (U64)(d1[0]-d0[0])*1000000000ULL + (U64)(d1[1]-d0[1]);; if (3 >= 0) stats[48 + 3] += (U64)(d1[0]-d0[0])*1000000000ULL + (U64)(d1[1]-d0[1]); }
}
