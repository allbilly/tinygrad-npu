typedef int int4 __attribute__((aligned(16),ext_vector_type(4)));
void r_64_4(int* restrict data0_1, int* restrict data1_256) {
  int buf0[1];
  *(buf0+0) = -2147483648;
  for (int Lidx0 = 0; Lidx0 < 64; Lidx0++) {
    int val0 = (*(buf0+0));
    int4 val1 = (*((int4*)((data1_256+(Lidx0<<2)))));
    int alu1 = ((val1[0]<val1[1])?val1[1]:val1[0]);
    int alu2 = ((alu1<val1[2])?val1[2]:alu1);
    int alu3 = ((alu2<val1[3])?val1[3]:alu2);
    int alu4 = ((val0<alu3)?alu3:val0);
    *(buf0+0) = alu4;
  }
  *(data0_1+0) = (262144-(*(buf0+0)));
}
