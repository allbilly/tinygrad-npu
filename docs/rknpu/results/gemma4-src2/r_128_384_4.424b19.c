typedef float float4 __attribute__((aligned(4),ext_vector_type(4)));
void r_128_384_4(unsigned char* restrict args_32) {
  float buf0[1];
  unsigned long val0 = (*(((unsigned long*)(args_32))+0));
  unsigned long val1 = (*(((unsigned long*)(args_32))+1));
  unsigned long val2 = (*(((unsigned long*)(args_32))+2));
  unsigned long val3 = (*(((unsigned long*)(args_32))+3));
  for (int Lidx1 = 0; Lidx1 < 128; Lidx1++) {
    *(buf0+0) = 0.0f;
    for (int Lidx0 = 0; Lidx0 < 384; Lidx0++) {
      int alu1 = ((Lidx0<<2)+(Lidx1*1536));
      float4 val4 = (*((float4*)((((float*)(val1))+alu1))));
      float4 val5 = (*((float4*)((((float*)(val2))+alu1))));
      float4 val6 = (*((float4*)((((float*)(val3))+alu1))));
      float alu2 = (val4[0]+val5[0]+val6[0]);
      float alu3 = (val4[1]+val5[1]+val6[1]);
      float alu4 = (val4[2]+val5[2]+val6[2]);
      float alu5 = (val4[3]+val5[3]+val6[3]);
      *(buf0+0) = ((*(buf0+0))+(alu2*alu2)+(alu3*alu3)+(alu4*alu4)+(alu5*alu5));
    }
    *(((float*)(val0))+Lidx1) = __builtin_sqrtf((((*(buf0+0))*0.0006510416860692203f)+9.999999974752427e-07f));
  }
}
