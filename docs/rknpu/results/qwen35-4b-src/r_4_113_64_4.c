typedef float float4 __attribute__((aligned(4),ext_vector_type(4)));
void r_4_113_64_4(unsigned char* restrict args_24) {
  float buf0[1];
  unsigned long val0 = (*(((unsigned long*)(args_24))+0));
  unsigned long val1 = (*(((unsigned long*)(args_24))+1));
  unsigned long val2 = (*(((unsigned long*)(args_24))+2));
  float4 cast0 = (float4){0.0f,0.0f,0.0f,0.0f};
  for (int Lidx1 = 0; Lidx1 < 4; Lidx1++) {
    for (int Lidx2 = 0; Lidx2 < 113; Lidx2++) {
      _Bool alu0 = (Lidx2<64);
      *(buf0+0) = 0.0f;
      for (int Lidx0 = 0; Lidx0 < 64; Lidx0++) {
        int alu2 = ((Lidx0<<2)+(Lidx1<<8)+(Lidx2*10240));
        float4 val3 = (alu0?*((float4*)((((float*)(val1))+(alu2+8192)))):cast0);
        float4 val4 = ((63<Lidx2)?*((float4*)((((float*)(val2))+(alu2+-647168)))):cast0);
        float alu3 = (alu0?val3[0]:val4[0]);
        float alu4 = (alu0?val3[1]:val4[1]);
        float alu5 = (alu0?val3[2]:val4[2]);
        float alu6 = (alu0?val3[3]:val4[3]);
        *(buf0+0) = ((*(buf0+0))+(alu3*alu3)+(alu4*alu4)+(alu5*alu5)+(alu6*alu6));
      }
      *(((float*)(val0))+((Lidx1*113)+Lidx2)) = __builtin_sqrtf((((*(buf0+0))*0.00390625f)+9.999999974752427e-07f));
    }
  }
}
