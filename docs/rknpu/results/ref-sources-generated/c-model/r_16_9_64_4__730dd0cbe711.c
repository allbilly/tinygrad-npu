typedef __fp16 __fp164 __attribute__((aligned(8),ext_vector_type(4)));
typedef float float4 __attribute__((aligned(16),ext_vector_type(4)));
void r_16_9_64_4(float* restrict data0_144, float* restrict data1_4096, __fp16* restrict data2_131072) {
  float buf0[1];
  for (int Lidx1 = 0; Lidx1 < 16; Lidx1++) {
    for (int Lidx2 = 0; Lidx2 < 9; Lidx2++) {
      *(buf0+0) = 0.0f;
      for (int Lidx0 = 0; Lidx0 < 64; Lidx0++) {
        int alu1 = (Lidx0<<2);
        __fp164 val0 = (*((__fp164*)((data2_131072+(alu1+(Lidx2<<8)+((Lidx1>>2)<<14))))));
        float4 val1 = (*((float4*)((data1_4096+(alu1+(Lidx1<<8))))));
        *(buf0+0) = ((*(buf0+0))+(val1[0]*((float)(val0[0])))+(val1[1]*((float)(val0[1])))+(val1[2]*((float)(val0[2])))+(val1[3]*((float)(val0[3]))));
      }
      *(data0_144+((Lidx1*9)+Lidx2)) = ((*(buf0+0))*0.0625f);
    }
  }
}
