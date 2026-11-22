typedef float float4 __attribute__((aligned(16),ext_vector_type(4)));
void r_64_4_970(float* restrict data0_256, float* restrict data1_248320) {
  float buf0[4];
  for (int Lidx1 = 0; Lidx1 < 64; Lidx1++) {
    *(buf0+0) = ((float)(-__builtin_inff()));
    *(buf0+1) = ((float)(-__builtin_inff()));
    *(buf0+2) = ((float)(-__builtin_inff()));
    *(buf0+3) = ((float)(-__builtin_inff()));
    for (int Lidx0 = 0; Lidx0 < 970; Lidx0++) {
      int alu4 = ((Lidx1*3880)+Lidx0);
      float val0 = (*(data1_248320+(alu4+1940)));
      float val1 = (*(data1_248320+(alu4+2910)));
      float val2 = (*(data1_248320+(alu4+970)));
      float val3 = (*(data1_248320+alu4));
      float val4 = (*(buf0+0));
      float val5 = (*(buf0+1));
      float val6 = (*(buf0+2));
      float val7 = (*(buf0+3));
      float alu5 = ((val4<val3)?val3:val4);
      float alu6 = ((val5<val2)?val2:val5);
      float alu7 = ((val6<val0)?val0:val6);
      float alu8 = ((val7<val1)?val1:val7);
      *(buf0+0) = alu5;
      *(buf0+1) = alu6;
      *(buf0+2) = alu7;
      *(buf0+3) = alu8;
    }
    *((float4*)((data0_256+(Lidx1<<2)))) = (float4){(*(buf0+0)),(*(buf0+1)),(*(buf0+2)),(*(buf0+3))};
  }
}
