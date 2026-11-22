typedef float float4 __attribute__((aligned(4),ext_vector_type(4)));
void E_131072_4(unsigned char* restrict args_16) {
  unsigned long val0 = (*(((unsigned long*)(args_16))+0));
  unsigned long val1 = (*(((unsigned long*)(args_16))+1));
  for (int Lidx0 = 0; Lidx0 < 131072; Lidx0++) {
    int alu0 = (Lidx0<<2);
    float4 val2 = (*((float4*)((((float*)(val1))+alu0))));
    *((float4*)((((float*)(val0))+alu0))) = val2;
  }
}
