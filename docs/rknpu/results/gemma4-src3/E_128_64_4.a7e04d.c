typedef float float4 __attribute__((aligned(4),ext_vector_type(4)));
void E_128_64_4(unsigned char* restrict args_16) {
  unsigned long val0 = (*(((unsigned long*)(args_16))+0));
  unsigned long val1 = (*(((unsigned long*)(args_16))+1));
  for (int Lidx0 = 0; Lidx0 < 128; Lidx0++) {
    for (int Lidx1 = 0; Lidx1 < 64; Lidx1++) {
      int alu0 = (Lidx1<<2);
      float4 val2 = (*((float4*)((((float*)(val1))+((Lidx0*8960)+alu0+1280)))));
      *((float4*)((((float*)(val0))+((Lidx0<<8)+alu0)))) = val2;
    }
  }
}
