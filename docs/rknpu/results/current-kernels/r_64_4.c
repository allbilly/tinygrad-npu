typedef int int4 __attribute__((aligned(4),ext_vector_type(4)));
void r_64_4(unsigned char* restrict args_16) {
  int buf0[1];
  unsigned long val0 = (*(((unsigned long*)(args_16))+1));
  *(buf0+0) = -2147483648;
  for (int Lidx0 = 0; Lidx0 < 64; Lidx0++) {
    int val1 = (*(buf0+0));
    int4 val2 = (*((int4*)((((int*)(val0))+(Lidx0<<2)))));
    int alu1 = ((val2[0]<val2[1])?val2[1]:val2[0]);
    int alu2 = ((alu1<val2[2])?val2[2]:alu1);
    int alu3 = ((alu2<val2[3])?val2[3]:alu2);
    int alu4 = ((val1<alu3)?alu3:val1);
    *(buf0+0) = alu4;
  }
  unsigned long val3 = (*(((unsigned long*)(args_16))+0));
  *(((int*)(val3))+0) = (248320-(*(buf0+0)));
}
