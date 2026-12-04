typedef __fp16 __fp164 __attribute__((aligned(8),ext_vector_type(4)));
typedef float float4 __attribute__((aligned(16),ext_vector_type(4)));
void E_8_toks_64_4(float* restrict data0_262144, float* restrict data1_327680, float* restrict data2_1024, __fp16* restrict data3_256, const int toks_) {
  for (int Lidx0 = 0; Lidx0 < 8; Lidx0++) {
    for (int Lidx1 = 0; Lidx1 < toks_; Lidx1++) {
      float val0 = (*(data2_1024+((Lidx0<<7)+Lidx1)));
      for (int Lidx2 = 0; Lidx2 < 64; Lidx2++) {
        int alu0 = (Lidx2<<2);
        __fp164 val1 = (*((__fp164*)((data3_256+alu0))));
        float4 val2 = (*((float4*)((data1_327680+((Lidx0<<8)+alu0+(Lidx1*2560))))));
        *((float4*)((data0_262144+((Lidx1<<8)+alu0+(Lidx0<<15))))) = (float4){((val2[0]/val0)*((float)(val1[0]))),((val2[1]/val0)*((float)(val1[1]))),((val2[2]/val0)*((float)(val1[2]))),((val2[3]/val0)*((float)(val1[3])))};
      }
    }
  }
}
