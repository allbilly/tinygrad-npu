typedef float float4 __attribute__((aligned(4),ext_vector_type(4)));
void E_116_2048_4(unsigned char* restrict args_32) {
  int val0 = (*(((int*)(args_32))+6));
  unsigned long val1 = (*(((unsigned long*)(args_32))+0));
  unsigned long val2 = (*(((unsigned long*)(args_32))+1));
  unsigned long val3 = (*(((unsigned long*)(args_32))+2));
  float4 cast0 = (float4){0.0f,0.0f,0.0f,0.0f};
  for (int Lidx0 = 0; Lidx0 < 116; Lidx0++) {
    for (int Lidx1 = 0; Lidx1 < 2048; Lidx1++) {
      int alu0 = (Lidx1<<2);
      int alu1 = ((Lidx0<<13)+alu0);
      float4 val4 = (((Lidx0<3)&(val0!=0))?*((float4*)((((float*)(val2))+alu1))):cast0);
      float4 val5 = ((2<Lidx0)?*((float4*)((((float*)(val3))+((Lidx0*12352)+alu0+-37056)))):cast0);
      *((float4*)((((float*)(val1))+alu1))) = (float4){(val4[0]+val5[0]),(val4[1]+val5[1]),(val4[2]+val5[2]),(val4[3]+val5[3])};
    }
  }
}
