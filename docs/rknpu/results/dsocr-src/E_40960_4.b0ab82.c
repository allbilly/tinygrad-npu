typedef float float4 __attribute__((aligned(4),ext_vector_type(4)));
void E_40960_4(unsigned char* restrict args_32) {
  unsigned long val0 = (*(((unsigned long*)(args_32))+0));
  unsigned long val1 = (*(((unsigned long*)(args_32))+1));
  unsigned long val2 = (*(((unsigned long*)(args_32))+2));
  unsigned long val3 = (*(((unsigned long*)(args_32))+3));
  for (int Lidx0 = 0; Lidx0 < 40960; Lidx0++) {
    int alu0 = (Lidx0<<2);
    float4 val4 = (*((float4*)((((float*)(val1))+alu0))));
    float4 val5 = (*((float4*)((((float*)(val2))+alu0))));
    float4 val6 = (*((float4*)((((float*)(val3))+alu0))));
    *((float4*)((((float*)(val0))+alu0))) = (float4){(val4[0]+val5[0]+val6[0]),(val4[1]+val5[1]+val6[1]),(val4[2]+val5[2]+val6[2]),(val4[3]+val5[3]+val6[3])};
  }
}
