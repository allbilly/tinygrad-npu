typedef __fp16 __fp164 __attribute__((aligned(8),ext_vector_type(4)));
typedef float float4 __attribute__((aligned(16),ext_vector_type(4)));
void r_16_8_2_4_64_4(float* restrict data0_1024, float* restrict data1_32768, __fp16* restrict data2_131072) {
  float buf0[4];
  for (int Lidx1 = 0; Lidx1 < 16; Lidx1++) {
    for (int Lidx2 = 0; Lidx2 < 8; Lidx2++) {
      int alu0 = (Lidx2+1);
      for (int Lidx3 = 0; Lidx3 < 2; Lidx3++) {
        *(buf0+0) = 0.0f;
        *(buf0+1) = 0.0f;
        *(buf0+2) = 0.0f;
        *(buf0+3) = 0.0f;
        for (int Lidx0 = 0; Lidx0 < 64; Lidx0++) {
          int alu5 = (Lidx0<<2);
          int alu6 = (alu5+(Lidx3<<10)+((Lidx1>>2)<<14));
          __fp164 val0 = (*((__fp164*)((data2_131072+(alu6+256)))));
          __fp164 val1 = (*((__fp164*)((data2_131072+(alu6+512)))));
          __fp164 val2 = (*((__fp164*)((data2_131072+(alu6+768)))));
          __fp164 val3 = (*((__fp164*)((data2_131072+alu6))));
          float4 val4 = (*((float4*)((data1_32768+(alu5+(Lidx2<<8)+(Lidx1<<11))))));
          *(buf0+0) = ((*(buf0+0))+(val4[0]*((float)(val3[0])))+(val4[1]*((float)(val3[1])))+(val4[2]*((float)(val3[2])))+(val4[3]*((float)(val3[3]))));
          *(buf0+1) = ((*(buf0+1))+(val4[0]*((float)(val0[0])))+(val4[1]*((float)(val0[1])))+(val4[2]*((float)(val0[2])))+(val4[3]*((float)(val0[3]))));
          *(buf0+2) = ((*(buf0+2))+(val4[0]*((float)(val1[0])))+(val4[1]*((float)(val1[1])))+(val4[2]*((float)(val1[2])))+(val4[3]*((float)(val1[3]))));
          *(buf0+3) = ((*(buf0+3))+(val4[0]*((float)(val2[0])))+(val4[1]*((float)(val2[1])))+(val4[2]*((float)(val2[2])))+(val4[3]*((float)(val2[3]))));
        }
        int alu12 = (Lidx3<<2);
        float alu13 = ((alu12<alu0)?0.0f:((float)(-__builtin_inff())));
        float alu14 = (((alu12+1)<alu0)?0.0f:((float)(-__builtin_inff())));
        float alu15 = (((alu12+2)<alu0)?0.0f:((float)(-__builtin_inff())));
        float alu16 = (((alu12+3)<alu0)?0.0f:((float)(-__builtin_inff())));
        *((float4*)((data0_1024+((Lidx2<<3)+alu12+(Lidx1<<6))))) = (float4){(((*(buf0+0))*0.0625f)+alu13),(((*(buf0+1))*0.0625f)+alu14),(((*(buf0+2))*0.0625f)+alu15),(((*(buf0+3))*0.0625f)+alu16)};
      }
    }
  }
}
