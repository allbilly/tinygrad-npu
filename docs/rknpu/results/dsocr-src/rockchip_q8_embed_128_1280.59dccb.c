typedef float F4 __attribute__((aligned(1),ext_vector_type(4)));
typedef signed char C4 __attribute__((aligned(1),ext_vector_type(4)));
typedef __fp16 H4 __attribute__((aligned(1),ext_vector_type(4)));
void rockchip_q8_embed_128_1280(void *args) {
  __fp16 *out = *(__fp16 **)args;
  const unsigned char *table = *((const unsigned char **)args + 1);
  const int *ids = *((const int **)args + 2);
  for (int r = 0; r < 128; r++) {
    int token = ids[r];
    if (token < 0 || token >= 129280) { for (int j = 0; j < 1280; j++) out[(long)r*1280+j] = 0; continue; }
    const unsigned char *p = table + (unsigned long)token * 1360;
    for (int b = 0; b < 40; b++) {
      const float scale = (float)*(const __fp16 *)(p + b*34);
      for (int j = 0; j < 32; j += 4) {
        F4 v = __builtin_convertvector(*(const C4 *)(p + b*34 + 2 + j), F4);
        *(H4 *)(out + (long)r*1280 + b*32 + j) = __builtin_convertvector(v * (F4){scale,scale,scale,scale}, H4);
      }
    }
  }
}