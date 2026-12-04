typedef float float4 __attribute__((aligned(16),ext_vector_type(4)));
void E_toks_64_4(float* restrict data0_32768, float* restrict data1_1146880, const int toks_) {
  for (int Lidx0 = 0; Lidx0 < toks_; Lidx0++) {
    for (int Lidx1 = 0; Lidx1 < 64; Lidx1++) {
      int alu0 = (Lidx1<<2);
      float4 val0 = (*((float4*)((data1_1146880+((Lidx0*8960)+alu0+5632)))));
      *((float4*)((data0_32768+((Lidx0<<8)+alu0)))) = val0;
    }
  }
}
