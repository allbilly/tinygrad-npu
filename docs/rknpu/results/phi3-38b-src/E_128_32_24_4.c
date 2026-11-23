typedef float float4 __attribute__((aligned(4),ext_vector_type(4)));
void E_128_32_24_4(unsigned char* restrict args_16) {
  unsigned long val0 = (*(((unsigned long*)(args_16))+0));
  unsigned long val1 = (*(((unsigned long*)(args_16))+1));
  for (int Lidx0 = 0; Lidx0 < 128; Lidx0++) {
    for (int Lidx1_0 = 0; Lidx1_0 < 32; Lidx1_0++) {
      for (int Lidx1_1 = 0; Lidx1_1 < 24; Lidx1_1++) {
        int alu0 = (Lidx1_1<<2);
        float4 val2 = (*((float4*)((((float*)(val1))+((Lidx0*96)+alu0+(Lidx1_0*12288))))));
        *((float4*)((((float*)(val0))+((Lidx1_0*96)+alu0+(Lidx0*3072))))) = val2;
      }
    }
  }
}
