typedef float float4 __attribute__((aligned(4),ext_vector_type(4)));
void r_192_384_4(unsigned char* restrict args_16) {
  float buf0[1];
  unsigned long val0 = (*(((unsigned long*)(args_16))+0));
  unsigned long val1 = (*(((unsigned long*)(args_16))+1));
  for (int Lidx1 = 0; Lidx1 < 192; Lidx1++) {
    *(buf0+0) = ((float)(-__builtin_inff()));
    for (int Lidx0 = 0; Lidx0 < 384; Lidx0++) {
      float val2 = (*(buf0+0));
      float4 val3 = (*((float4*)((((float*)(val1))+((Lidx0<<2)+(Lidx1*1536))))));
      float alu1 = ((val3[0]<0.0f)?-1.0f:1.0f);
      float alu2 = ((val3[0]==0.0f)?0.0f:alu1);
      float alu3 = (val3[0]*alu2);
      float alu4 = ((val3[1]<0.0f)?-1.0f:1.0f);
      float alu5 = ((val3[1]==0.0f)?0.0f:alu4);
      float alu6 = (val3[1]*alu5);
      float alu7 = ((val3[2]<0.0f)?-1.0f:1.0f);
      float alu8 = ((val3[2]==0.0f)?0.0f:alu7);
      float alu9 = (val3[2]*alu8);
      float alu10 = ((val3[3]<0.0f)?-1.0f:1.0f);
      float alu11 = ((val3[3]==0.0f)?0.0f:alu10);
      float alu12 = (val3[3]*alu11);
      float alu13 = ((alu3<alu6)?alu6:alu3);
      float alu14 = ((alu13<alu9)?alu9:alu13);
      float alu15 = ((alu14<alu12)?alu12:alu14);
      float alu16 = ((val2<alu15)?alu15:val2);
      *(buf0+0) = alu16;
    }
    float alu19 = ((*(buf0+0))*0.007874015718698502f);
    float alu20 = ((alu19<9.99999993922529e-09f)?9.99999993922529e-09f:alu19);
    *(((float*)(val0))+Lidx1) = alu20;
  }
}
