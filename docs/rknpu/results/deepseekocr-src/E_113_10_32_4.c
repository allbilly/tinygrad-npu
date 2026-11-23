typedef float float4 __attribute__((aligned(4),ext_vector_type(4)));
void E_113_10_32_4(unsigned char* restrict args_16) {
  unsigned long val0 = (*(((unsigned long*)(args_16))+0));
  unsigned long val1 = (*(((unsigned long*)(args_16))+1));
  for (int Lidx0 = 0; Lidx0 < 113; Lidx0++) {
    for (int Lidx1_0 = 0; Lidx1_0 < 10; Lidx1_0++) {
      for (int Lidx1_1 = 0; Lidx1_1 < 32; Lidx1_1++) {
        int alu0 = (Lidx1_1<<2);
        float4 val2 = (*((float4*)((((float*)(val1))+((Lidx0<<7)+alu0+(Lidx1_0*14464))))));
        *((float4*)((((float*)(val0))+((Lidx1_0<<7)+alu0+(Lidx0*1280))))) = val2;
      }
    }
  }
}
