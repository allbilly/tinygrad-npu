typedef __fp16 __fp164 __attribute__((aligned(8),ext_vector_type(4)));
void E_131072_4(__fp16* restrict data0_524288) {
  for (int Lidx0 = 0; Lidx0 < 131072; Lidx0++) {
    *((__fp164*)((data0_524288+(Lidx0<<2)))) = (__fp164){((__fp16)(0.0f)),((__fp16)(0.0f)),((__fp16)(0.0f)),((__fp16)(0.0f))};
  }
}
