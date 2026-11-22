typedef float float4 __attribute__((aligned(4),ext_vector_type(4)));
void r_640_4(unsigned char* restrict args_24) {
  float buf0[1];
  unsigned long val0 = (*(((unsigned long*)(args_24))+1));
  unsigned long val1 = (*(((unsigned long*)(args_24))+2));
  *(buf0+0) = 0.0f;
  for (int Lidx0 = 0; Lidx0 < 640; Lidx0++) {
    int alu1 = (Lidx0<<2);
    float4 val2 = (*((float4*)((((float*)(val0))+alu1))));
    float4 val3 = (*((float4*)((((float*)(val1))+alu1))));
    float alu2 = (val2[0]+val3[0]);
    float alu3 = (val2[1]+val3[1]);
    float alu4 = (val2[2]+val3[2]);
    float alu5 = (val2[3]+val3[3]);
    *(buf0+0) = ((*(buf0+0))+(alu2*alu2)+(alu3*alu3)+(alu4*alu4)+(alu5*alu5));
  }
  unsigned long val4 = (*(((unsigned long*)(args_24))+0));
  *(((float*)(val4))+0) = __builtin_sqrtf((((*(buf0+0))*0.0003906250058207661f)+9.999999974752427e-07f));
}
