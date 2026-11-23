#pragma clang fp contract(off)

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

#if defined(__aarch64__)
#include <arm_neon.h>
static void qz_row_h(const __fp16 *xr, int depth, int k, signed char *o, float *scale_out) {
  float32x4_t vmax = vdupq_n_f32(0.0f);
  const float32x4_t zero = vdupq_n_f32(0.0f);
  int i = 0;
  for (; i + 4 <= depth; i += 4) {
    float32x4_t a = vabsq_f32(vcvt_f32_f16(vld1_f16(xr + i)));
    /* NaN handling must match qz_row exactly: drop a NaN lane instead of propagating it. */
    a = vbslq_f32(vmvnq_u32(vceqq_f32(a, a)), zero, a);
    vmax = vmaxq_f32(vmax, a);
  }
  float largest = vmaxvq_f32(vmax);
  for (; i < depth; i++) { float a = (float)xr[i]; a = a < 0.0f ? -a : a; if (a > largest) largest = a; }
  float scale = largest / 127.0f;
  if (scale < 1e-8f) scale = 1e-8f;
  *scale_out = scale;
  const float32x4_t vinv = vdupq_n_f32(1.0f / scale);
  const int32x4_t lo = vdupq_n_s32(-127), hi = vdupq_n_s32(127);
  i = 0;
  for (; i + 4 <= depth; i += 4) {
    int32x4_t q = vcvtnq_s32_f32(vmulq_f32(vcvt_f32_f16(vld1_f16(xr + i)), vinv));
    q = vminq_s32(vmaxq_s32(q, lo), hi);
    int16x4_t n = vmovn_s32(q);
    int8x8_t b = vmovn_s16(vcombine_s16(n, n));
    int32_t packed = vget_lane_s32(vreinterpret_s32_s8(b), 0);
    __builtin_memcpy(o + i, &packed, 4);
  }
  for (; i < depth; i++) {
    float q = __builtin_nearbyintf((float)xr[i] * (1.0f / scale));
    if (q > 127.0f) q = 127.0f;
    if (q < -127.0f) q = -127.0f;
    o[i] = (signed char)q;
  }
  for (int j = depth; j < k; j++) o[j] = 0;
}
#else
static void qz_row_h(const __fp16 *xr, int depth, int k, signed char *o, float *scale_out) {
  float largest = 0.0f;
  for (int i = 0; i < depth; i++) { float a = (float)xr[i]; a = a < 0.0f ? -a : a; if (a > largest) largest = a; }
  float scale = largest / 127.0f;
  if (scale < 1e-8f) scale = 1e-8f;
  *scale_out = scale;
  float inv = 1.0f / scale;
  for (int i = 0; i < depth; i++) {
    float q = __builtin_nearbyintf((float)xr[i] * inv);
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
typedef void rkq_fn_t(void **,int,int);
typedef int rkq_dispatch_t(rkq_fn_t *,void **,int);
static void rockchip_linear_qz(void **ctx,int unused,int group);
struct Sync {U32 flags,reserved;U64 object,offset,size;} __attribute__((packed));
struct Submit {U32 flags,timeout,start,number,counter;int priority;U64 object,regcfg,base,user;
               U32 mask;int fence;U32 subcores[10];} __attribute__((packed));
static __attribute__((always_inline)) inline int sync_mem(int fd,U32 flags,U64 object,U64 size) {
  struct Sync sync={flags,0,object,0,size};
  return ioctl(fd,3223348293UL,&sync);
}
void rockchip_linear(void *args) {
  float *out = *(float**)args;
  const __fp16 *x = *((const __fp16**)args + 1);
  const U64 *params = *((const U64**)args + 2);
  int fd = (int)params[7];
  U64 *stats = (U64*)params[8];
  unsigned char *payload = (unsigned char*)params[0];
  const int *raw = (const int*)params[1];
  const float *w_scale = (const float*)params[2];
  volatile int *status = (volatile int*)params[3];
  float *scales = (float*)payload;
  signed char *codes = (signed char*)(payload + 256);
  int err = 0;
  if ((int)params[9] == 0) { long q0[2], q1[2];
  clock_gettime(1,q0);
  {
    void *qctx[4];
    qctx[0] = (void *)x; qctx[1] = (void *)codes; qctx[2] = (void *)scales;
    qctx[3] = (void *)params;
    volatile unsigned long qt[2];
    qt[0] = 547645557232ULL >> 32; qt[1] = 547645557232ULL & 0xFFFFFFFFUL;
    unsigned long qaddr = (qt[0] << 32) | qt[1];
    rkq_dispatch_t *qfp = (rkq_dispatch_t *)qaddr;
    if (qfp(rockchip_linear_qz,qctx,4) != 0) {
  for (int row = 0; row < 64; row++) {
    const __fp16 *xr = x + (long)(0+row)*2560 + 0;
    signed char *o = codes + (long)row*2560;
    qz_row_h(xr, 2560, 2560, o, scales + row);
    if (params[12]) { float *d = (float*)params[12];
      for (int i = 0; i < 2560; i++) d[(long)row*2560 + i] = (float)xr[i]; }
  }} else stats[3] += 1;
  }
  clock_gettime(1,q1);
  stats[4] += (U64)(q1[0]-q0[0])*1000000000ULL + (U64)(q1[1]-q0[1]); }
  if (!err) {
    long y0[2], y1[2];
    clock_gettime(1,y0);
    err = sync_mem(fd,1,params[5],167936ULL);
    clock_gettime(1,y1);
    stats[5] += (U64)(y1[0]-y0[0])*1000000000ULL + (U64)(y1[1]-y0[1]);
  }

  if (!err) {
    long t0[2], t1[2];
    clock_gettime(1,t0);
    struct Submit submit={5,6000,0,3,0,0,params[4],0,0,0,7,-1,{0,0,0,0,0,1,1,1,2,1}};
    err = ioctl(fd,3228066881UL,&submit);
    clock_gettime(1,t1);
    stats[0] += (U64)(t1[0]-t0[0])*1000000000ULL + (U64)(t1[1]-t0[1]);
    stats[7] += (U64)submit.user;
    { if (-1 >= 0) { stats[16 + -1] += (U64)submit.user; stats[56 + -1] += 1; } }
    stats[1] += 1;
    stats[2] += 3;
  }

  if (!err) {
    long y0[2], y1[2];
    clock_gettime(1,y0);
    err = sync_mem(fd,2,params[6],3145728ULL);
    clock_gettime(1,y1);
    stats[5] += (U64)(y1[0]-y0[0])*1000000000ULL + (U64)(y1[1]-y0[1]);
  }
  if (err) { *status = err; return; }
  { long d0[2], d1[2];
  clock_gettime(1,d0);
  for (int g = 0; g < 1; g++) {
  for (int row = 0; row < 64; row++) {
    const int *src = raw + g*786432 + 0 + (long)row*4096;
    float *dst = out + (long)(g*64+row)*12288 + 0;
    float a = scales[g*64+row];
    for (int j = 0; j < 4096; j++) dst[j] = (float)src[j] * a * w_scale[0 + j];
  }}
  for (int g = 0; g < 1; g++) {
  for (int row = 0; row < 64; row++) {
    const int *src = raw + g*786432 + 262144 + (long)row*4096;
    float *dst = out + (long)(g*64+row)*12288 + 4096;
    float a = scales[g*64+row];
    for (int j = 0; j < 4096; j++) dst[j] = (float)src[j] * a * w_scale[4096 + j];
  }}
  for (int g = 0; g < 1; g++) {
  for (int row = 0; row < 64; row++) {
    const int *src = raw + g*786432 + 524288 + (long)row*4096;
    float *dst = out + (long)(g*64+row)*12288 + 8192;
    float a = scales[g*64+row];
    for (int j = 0; j < 4096; j++) dst[j] = (float)src[j] * a * w_scale[8192 + j];
  }}
  clock_gettime(1,d1);
  stats[6] += (U64)(d1[0]-d0[0])*1000000000ULL + (U64)(d1[1]-d0[1]); }
}
static void rockchip_linear_qz(void **ctx,int unused,int group) {
  (void)unused;
  const __fp16 *qx = (const __fp16 *)ctx[0];
  signed char *qc = (signed char *)ctx[1];
  float *qs = (float *)ctx[2];
  const U64 *qp = (const U64 *)ctx[3];
  int lo = 64*group/4, hi = 64*(group+1)/4;
  for (int row = lo; row < hi; row++) {
    const __fp16 *xr = qx + (long)(0+row)*2560 + 0;
    qz_row_h(xr, 2560, 2560, qc + (long)row*2560, qs + row);
    if (qp[12]) { float *d = (float*)qp[12];
      for (int i = 0; i < 2560; i++) d[(long)row*2560 + i] = (float)xr[i]; }
  }
}
