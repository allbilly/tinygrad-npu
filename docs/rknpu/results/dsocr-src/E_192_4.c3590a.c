typedef int int4 __attribute__((aligned(4),ext_vector_type(4)));
void E_192_4(unsigned char* restrict args_8) {
  unsigned long val0 = (*(((unsigned long*)(args_8))+0));
  for (int Lidx0 = 0; Lidx0 < 192; Lidx0++) {
    int alu0 = (Lidx0<<2);
    *((int4*)((((int*)(val0))+alu0))) = (int4){alu0,(alu0+1),(alu0+2),(alu0+3)};
  }
}
