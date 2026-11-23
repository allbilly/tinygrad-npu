typedef float float4 __attribute__((aligned(4),ext_vector_type(4)));
void E_128_4608_4(unsigned char* restrict args_24) {
  unsigned long val0 = (*(((unsigned long*)(args_24))+0));
  unsigned long val1 = (*(((unsigned long*)(args_24))+1));
  unsigned long val2 = (*(((unsigned long*)(args_24))+2));
  float4 cast0 = (float4){0.0f,0.0f,0.0f,0.0f};
  for (int Lidx0 = 0; Lidx0 < 128; Lidx0++) {
    for (int Lidx1 = 0; Lidx1 < 4608; Lidx1++) {
      int alu0 = (Lidx1<<2);
      _Bool alu1 = (Lidx1<3072);
      float4 val3 = (alu1?*((float4*)((((float*)(val1))+((Lidx0*12288)+alu0)))):cast0);
      float4 val4 = ((3071<Lidx1)?*((float4*)((((float*)(val2))+((Lidx0*6144)+alu0+-12288)))):cast0);
      float alu2 = (alu1?val3[0]:val4[0]);
      float alu3 = (alu1?val3[1]:val4[1]);
      float alu4 = (alu1?val3[2]:val4[2]);
      float alu5 = (alu1?val3[3]:val4[3]);
      *((float4*)((((float*)(val0))+((Lidx0*18432)+alu0)))) = (float4){alu2,alu3,alu4,alu5};
    }
  }
}
