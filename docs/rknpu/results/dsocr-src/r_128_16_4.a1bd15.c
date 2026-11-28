typedef float float4 __attribute__((aligned(4),ext_vector_type(4)));
void r_128_16_4(unsigned char* restrict args_16) {
  float buf0[1];
  unsigned long val0 = (*(((unsigned long*)(args_16))+0));
  unsigned long val1 = (*(((unsigned long*)(args_16))+1));
  for (int Lidx1 = 0; Lidx1 < 128; Lidx1++) {
    *(buf0+0) = ((float)(-__builtin_inff()));
    for (int Lidx0 = 0; Lidx0 < 16; Lidx0++) {
      float val2 = (*(buf0+0));
      float4 val3 = (*((float4*)((((float*)(val1))+((Lidx0<<2)+(Lidx1<<6))))));
      float alu1 = ((val3[0]<val3[1])?val3[1]:val3[0]);
      float alu2 = ((alu1<val3[2])?val3[2]:alu1);
      float alu3 = ((alu2<val3[3])?val3[3]:alu2);
      float alu4 = ((val2<alu3)?alu3:val2);
      *(buf0+0) = alu4;
    }
    *(((float*)(val0))+Lidx1) = (*(buf0+0));
  }
}
