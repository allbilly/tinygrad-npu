typedef float float4 __attribute__((aligned(16),ext_vector_type(4)));
void E_64_8_128_4(float* restrict data0_262144, float* restrict data1_524288, const int toks_) {
  for (int Lidx0 = 0; Lidx0 < 64; Lidx0++) {
    int alu0 = (Lidx0+64);
    for (int Lidx1_0 = 0; Lidx1_0 < 8; Lidx1_0++) {
      for (int Lidx1_1 = 0; Lidx1_1 < 128; Lidx1_1++) {
        int alu1 = (Lidx1_1<<2);
        float4 val0 = ((alu0<toks_)?*((float4*)((data1_524288+(((alu0%toks_)<<9)+alu1+(Lidx1_0<<16))))):(float4){0.0f,0.0f,0.0f,0.0f});
        *((float4*)((data0_262144+((Lidx1_0<<9)+alu1+(Lidx0<<12))))) = val0;
      }
    }
  }
}
