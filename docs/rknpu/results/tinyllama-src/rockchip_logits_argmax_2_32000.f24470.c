#pragma clang fp contract(off)
typedef void lg_fn(void **, int, int);
typedef int lg_dispatch(lg_fn *, void **, int);
static void lg_part(void **ctx, int unused, int group);
/* slots: [0] idx (CALL output), [1..2] raw int32 planes, [3..4] weight scales,
   [5] dbg logits, [6] best[4], [7] gidx[4].
   No file-scope data: jit_loader gives it address 0 here, so the per-group results travel as
   buffers the same way the pool's own state does. */
void rockchip_logits_argmax(void *args) {
  void **ctx = (void **)args;
  int *idx = (int *)ctx[0];
  float *best = (float *)ctx[6];
  int *gidx = (int *)ctx[7];
  lg_dispatch *fp = (lg_dispatch *)547843213808ULL;
  if (fp(lg_part, ctx, 4) != 0) for (int g = 0; g < 4; g++) lg_part(ctx, 0, g);
  float b = best[0];
  int bi = gidx[0];
  for (int g = 1; g < 4; g++)
    if (best[g] > b || (best[g] == b && gidx[g] < bi)) { b = best[g]; bi = gidx[g]; }
  *idx = bi;
}
static void lg_part(void **ctx, int unused, int group) {
  (void)unused;
  const int *const *raw = (const int *const *)(ctx + 1);
  const float *const *wsc = (const float *const *)(ctx + 1 + 2);
  float *dbg = (float *)ctx[5];
  float *best_out = (float *)ctx[6];
  int *gidx_out = (int *)ctx[7];
  const float a = *(const float *)543183507456ULL;
  float best = -__builtin_inff();
  int bidx = 0;
  switch (group) {
  case 0: {
    for (int j = 0; j < 24384; j++) {
      float v = ((float)raw[0][j] * a) * wsc[0][j];
      if (v > best || (v == best && 0 + j < bidx)) { best = v; bidx = 0 + j; }
      if (dbg) dbg[0 + j] = v;
    }
  } break;
  case 1: {
    for (int j = 0; j < 7616; j++) {
      float v = ((float)raw[1][j] * a) * wsc[1][j];
      if (v > best || (v == best && 24384 + j < bidx)) { best = v; bidx = 24384 + j; }
      if (dbg) dbg[24384 + j] = v;
    }
  } break;
  case 2: {
  } break;
  case 3: {
  } break;
  }
  best_out[group] = best;
  gidx_out[group] = bidx;
}