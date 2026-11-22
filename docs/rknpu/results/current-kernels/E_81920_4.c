typedef float float4 __attribute__((aligned(4),ext_vector_type(4)));
void E_81920_4(unsigned char* restrict args_48) {
  unsigned long val0 = (*(((unsigned long*)(args_48))+0));
  unsigned long val1 = (*(((unsigned long*)(args_48))+1));
  unsigned long val2 = (*(((unsigned long*)(args_48))+2));
  unsigned long val3 = (*(((unsigned long*)(args_48))+3));
  unsigned long val4 = (*(((unsigned long*)(args_48))+4));
  unsigned long val5 = (*(((unsigned long*)(args_48))+5));
  for (int Lidx0 = 0; Lidx0 < 81920; Lidx0++) {
    int alu0 = (Lidx0<<2);
    float4 val6 = (*((float4*)((((float*)(val1))+alu0))));
    float4 val7 = (*((float4*)((((float*)(val2))+alu0))));
    float4 val8 = (*((float4*)((((float*)(val3))+alu0))));
    float4 val9 = (*((float4*)((((float*)(val4))+alu0))));
    float4 val10 = (*((float4*)((((float*)(val5))+alu0))));
    *((float4*)((((float*)(val0))+alu0))) = (float4){(val6[0]+val7[0]+val8[0]+val9[0]+val10[0]),(val6[1]+val7[1]+val8[1]+val9[1]+val10[1]),(val6[2]+val7[2]+val8[2]+val9[2]+val10[2]),(val6[3]+val7[3]+val8[3]+val9[3]+val10[3])};
  }
}
