typedef __fp16 __fp164 __attribute__((aligned(2),ext_vector_type(4)));
void E_143360_4(unsigned char* restrict args_16) {
  unsigned long val0 = (*(((unsigned long*)(args_16))+0));
  unsigned long val1 = (*(((unsigned long*)(args_16))+1));
  for (int Lidx0 = 0; Lidx0 < 143360; Lidx0++) {
    int alu0 = (Lidx0<<2);
    __fp164 val2 = (*((__fp164*)((((__fp16*)(val1))+alu0))));
    *((__fp164*)((((__fp16*)(val0))+alu0))) = val2;
  }
}
