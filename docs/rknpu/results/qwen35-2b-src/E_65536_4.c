typedef float float4 __attribute__((aligned(4),ext_vector_type(4)));
void E_65536_4(unsigned char* restrict args_40) {
  unsigned long val0 = (*(((unsigned long*)(args_40))+0));
  unsigned long val1 = (*(((unsigned long*)(args_40))+1));
  unsigned long val2 = (*(((unsigned long*)(args_40))+2));
  unsigned long val3 = (*(((unsigned long*)(args_40))+3));
  unsigned long val4 = (*(((unsigned long*)(args_40))+4));
  for (int Lidx0 = 0; Lidx0 < 65536; Lidx0++) {
    int alu0 = (Lidx0<<2);
    float4 val5 = (*((float4*)((((float*)(val1))+alu0))));
    float4 val6 = (*((float4*)((((float*)(val2))+alu0))));
    float4 val7 = (*((float4*)((((float*)(val3))+alu0))));
    float4 val8 = (*((float4*)((((float*)(val4))+alu0))));
    *((float4*)((((float*)(val0))+alu0))) = (float4){(val5[0]+val6[0]+val7[0]+val8[0]),(val5[1]+val6[1]+val7[1]+val8[1]),(val5[2]+val6[2]+val7[2]+val8[2]),(val5[3]+val6[3]+val7[3]+val8[3])};
  }
}
