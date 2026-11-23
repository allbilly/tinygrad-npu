typedef float float4 __attribute__((aligned(4),ext_vector_type(4)));
void E_128_6144_4(unsigned char* restrict args_32) {
  unsigned long val0 = (*(((unsigned long*)(args_32))+0));
  unsigned long val1 = (*(((unsigned long*)(args_32))+1));
  unsigned long val2 = (*(((unsigned long*)(args_32))+2));
  unsigned long val3 = (*(((unsigned long*)(args_32))+3));
  float4 cast0 = (float4){0.0f,0.0f,0.0f,0.0f};
  for (int Lidx0 = 0; Lidx0 < 128; Lidx0++) {
    for (int Lidx1 = 0; Lidx1 < 6144; Lidx1++) {
      int alu0 = (Lidx1<<2);
      float4 val4 = ((Lidx1<3072)?*((float4*)((((float*)(val1))+((Lidx0*12288)+alu0)))):cast0);
      float4 val5 = (((3071<Lidx1)&(Lidx1<6096))?*((float4*)((((float*)(val2))+((Lidx0*12096)+alu0+-12288)))):cast0);
      float4 val6 = ((6095<Lidx1)?*((float4*)((((float*)(val3))+((Lidx0*192)+alu0+-24384)))):cast0);
      *((float4*)((((float*)(val0))+((Lidx0*24576)+alu0)))) = (float4){(val4[0]+val5[0]+val6[0]),(val4[1]+val5[1]+val6[1]),(val4[2]+val5[2]+val6[2]),(val4[3]+val5[3]+val6[3])};
    }
  }
}
