#pragma clang fp contract(off)
typedef void lg_fn(void **, int, int);
typedef int lg_dispatch(lg_fn *, void **, int);
static void lg_part(void **ctx, int unused, int group);
/* slots: [0] idx (CALL output), [1..6] raw int32 planes, [7..12] weight scales,
   [13] dbg logits, [14] best[4], [15] gidx[4].
   No file-scope data: jit_loader gives it address 0 here, so the per-group results travel as
   buffers the same way the pool's own state does. */
void rockchip_logits_argmax(void *args) {
  void **ctx = (void **)args;
  int *idx = (int *)ctx[0];
  float *best = (float *)ctx[14];
  int *gidx = (int *)ctx[15];
  lg_dispatch *fp = (lg_dispatch *)547999582704ULL;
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
  const float *const *wsc = (const float *const *)(ctx + 1 + 6);
  float *dbg = (float *)ctx[13];
  float *best_out = (float *)ctx[14];
  int *gidx_out = (int *)ctx[15];
  const float a = *(const float *)547035668480ULL;
  float best = -__builtin_inff();
  int bidx = 0;
  switch (group) {
  case 0: {
    for (int j = 0; j < 24384; j++) {
      float v = ((float)raw[0][j] * a) * wsc[0][j];
      if (v > best || (v == best && 0 + j < bidx)) { best = v; bidx = 0 + j; }
      if (dbg) dbg[0 + j] = v;
    }
    for (int j = 0; j < 24384; j++) {
      float v = ((float)raw[4][j] * a) * wsc[4][j];
      if (v > best || (v == best && 97536 + j < bidx)) { best = v; bidx = 97536 + j; }
      if (dbg) dbg[97536 + j] = v;
    }
  } break;
  case 1: {
    for (int j = 0; j < 24384; j++) {
      float v = ((float)raw[1][j] * a) * wsc[1][j];
      if (v > best || (v == best && 24384 + j < bidx)) { best = v; bidx = 24384 + j; }
      if (dbg) dbg[24384 + j] = v;
    }
    for (int j = 0; j < 7360; j++) {
      float v = ((float)raw[5][j] * a) * wsc[5][j];
      if (v > best || (v == best && 121920 + j < bidx)) { best = v; bidx = 121920 + j; }
      if (dbg) dbg[121920 + j] = v;
    }
  } break;
  case 2: {
    for (int j = 0; j < 24384; j++) {
      float v = ((float)raw[2][j] * a) * wsc[2][j];
      if (v > best || (v == best && 48768 + j < bidx)) { best = v; bidx = 48768 + j; }
      if (dbg) dbg[48768 + j] = v;
    }
  } break;
  case 3: {
    for (int j = 0; j < 24384; j++) {
      float v = ((float)raw[3][j] * a) * wsc[3][j];
      if (v > best || (v == best && 73152 + j < bidx)) { best = v; bidx = 73152 + j; }
      if (dbg) dbg[73152 + j] = v;
    }
  } break;
  }
  best_out[group] = best;
  gidx_out[group] = bidx;
}