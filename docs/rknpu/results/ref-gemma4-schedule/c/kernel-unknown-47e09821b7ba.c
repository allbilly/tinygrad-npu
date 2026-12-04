typedef __fp16 __fp164 __attribute__((aligned(8),ext_vector_type(4)));
typedef float float4 __attribute__((aligned(16),ext_vector_type(4)));
void E_toks_64_4(float* restrict data0_32768, float* restrict data1_327680, float* restrict data2_128, __fp16* restrict data3_256, const int toks_) {
  for (int Lidx0 = 0; Lidx0 < toks_; Lidx0++) {
    float val0 = (*(data2_128+Lidx0));
    for (int Lidx1 = 0; Lidx1 < 64; Lidx1++) {
      int alu0 = (Lidx1<<2);
      __fp164 val1 = (*((__fp164*)((data3_256+alu0))));
      float4 val2 = (*((float4*)((data1_327680+((Lidx0*2560)+alu0+2048)))));
      *((float4*)((data0_32768+((Lidx0<<8)+alu0)))) = (float4){((val2[0]/val0)*((float)(val1[0]))),((val2[1]/val0)*((float)(val1[1]))),((val2[2]/val0)*((float)(val1[2]))),((val2[3]/val0)*((float)(val1[3])))};
    }
  }
}
