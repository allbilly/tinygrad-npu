#define ROWS_D 128
#define HALF_D 12288

#pragma clang fp contract(off)
static inline float dq(const int *src, float a, const float *w, int j) {
  return (float)src[j] * a * w[j];
}
void dequant(const int *rawg, const int *rawu, const float *a, const float *wg, const float *wu,
             float *outg, float *outu) {
  for (int row = 0; row < ROWS_D; row++) {
    for (int j = 0; j < HALF_D; j++) {
      outg[(long)row*HALF_D + j] = dq(rawg + (long)row*HALF_D, a[row], wg, j);
      outu[(long)row*HALF_D + j] = dq(rawu + (long)row*HALF_D, a[row], wu, j);
    }
  }
}
