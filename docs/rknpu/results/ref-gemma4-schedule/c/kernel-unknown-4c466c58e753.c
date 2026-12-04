typedef float float4 __attribute__((aligned(16),ext_vector_type(4)));
void r_64_4(float* restrict data0_1, float* restrict data1_256) {
  float buf0[1];
  *(buf0+0) = ((float)(-__builtin_inff()));
  for (int Lidx0 = 0; Lidx0 < 64; Lidx0++) {
    float val0 = (*(buf0+0));
    float4 val1 = (*((float4*)((data1_256+(Lidx0<<2)))));
    float alu1 = ((val1[0]<val1[1])?val1[1]:val1[0]);
    float alu2 = ((alu1<val1[2])?val1[2]:alu1);
    float alu3 = ((alu2<val1[3])?val1[3]:alu2);
    float alu4 = ((val0<alu3)?alu3:val0);
    *(buf0+0) = alu4;
  }
  *(data0_1+0) = (*(buf0+0));
}
