typedef float float4 __attribute__((aligned(4),ext_vector_type(4)));
void r_128_384_4(unsigned char* restrict args_24) {
  float buf0[1];
  unsigned long val0 = (*(((unsigned long*)(args_24))+0));
  unsigned long val1 = (*(((unsigned long*)(args_24))+1));
  unsigned long val2 = (*(((unsigned long*)(args_24))+2));
  for (int Lidx1 = 0; Lidx1 < 128; Lidx1++) {
    *(buf0+0) = 0.0f;
    for (int Lidx0 = 0; Lidx0 < 384; Lidx0++) {
      int alu1 = ((Lidx0<<2)+(Lidx1*1536));
      float4 val3 = (*((float4*)((((float*)(val1))+alu1))));
      float4 val4 = (*((float4*)((((float*)(val2))+alu1))));
      float alu2 = (val3[0]+val4[0]);
      float alu3 = (val3[1]+val4[1]);
      float alu4 = (val3[2]+val4[2]);
      float alu5 = (val3[3]+val4[3]);
      *(buf0+0) = ((*(buf0+0))+(alu2*alu2)+(alu3*alu3)+(alu4*alu4)+(alu5*alu5));
    }
    *(((float*)(val0))+Lidx1) = __builtin_sqrtf((((*(buf0+0))*0.0006510416860692203f)+9.999999974752427e-07f));
  }
}
