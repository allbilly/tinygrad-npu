typedef float float4 __attribute__((aligned(4),ext_vector_type(4)));
void r_4_140_64_4(unsigned char* restrict args_32) {
  float buf0[1];
  unsigned long val0 = (*(((unsigned long*)(args_32))+0));
  unsigned long val1 = (*(((unsigned long*)(args_32))+1));
  unsigned long val2 = (*(((unsigned long*)(args_32))+2));
  unsigned long val3 = (*(((unsigned long*)(args_32))+3));
  float4 cast0 = (float4){0.0f,0.0f,0.0f,0.0f};
  for (int Lidx1 = 0; Lidx1 < 4; Lidx1++) {
    for (int Lidx2 = 0; Lidx2 < 140; Lidx2++) {
      *(buf0+0) = 0.0f;
      for (int Lidx0 = 0; Lidx0 < 64; Lidx0++) {
        int alu1 = ((Lidx0<<2)+(Lidx1<<8)+(Lidx2*10240));
        float4 val4 = ((Lidx2<64)?*((float4*)((((float*)(val1))+(alu1+8192)))):cast0);
        float4 val5 = (((63<Lidx2)&(Lidx2<128))?*((float4*)((((float*)(val2))+(alu1+-647168)))):cast0);
        float4 val6 = ((127<Lidx2)?*((float4*)((((float*)(val3))+(alu1+-1302528)))):cast0);
        float alu2 = (val4[0]+val5[0]+val6[0]);
        float alu3 = (val4[1]+val5[1]+val6[1]);
        float alu4 = (val4[2]+val5[2]+val6[2]);
        float alu5 = (val4[3]+val5[3]+val6[3]);
        *(buf0+0) = ((*(buf0+0))+(alu2*alu2)+(alu3*alu3)+(alu4*alu4)+(alu5*alu5));
      }
      *(((float*)(val0))+((Lidx1*140)+Lidx2)) = __builtin_sqrtf((((*(buf0+0))*0.00390625f)+9.999999974752427e-07f));
    }
  }
}
