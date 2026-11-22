typedef float float4 __attribute__((aligned(16),ext_vector_type(4)));
void r_5120_4_194(float* restrict data0_20480, __fp16* restrict data1_3973120) {
  __fp16 buf0[4];
  for (int Lidx1 = 0; Lidx1 < 5120; Lidx1++) {
    *(buf0+0) = ((__fp16)(0.0f));
    *(buf0+1) = ((__fp16)(0.0f));
    *(buf0+2) = ((__fp16)(0.0f));
    *(buf0+3) = ((__fp16)(0.0f));
    for (int Lidx0 = 0; Lidx0 < 194; Lidx0++) {
      int alu4 = ((Lidx1*776)+Lidx0);
      __fp16 val0 = (*(data1_3973120+(alu4+194)));
      __fp16 val1 = (*(data1_3973120+(alu4+388)));
      __fp16 val2 = (*(data1_3973120+(alu4+582)));
      __fp16 val3 = (*(data1_3973120+alu4));
      *(buf0+0) = ((*(buf0+0))+val3);
      *(buf0+1) = ((*(buf0+1))+val0);
      *(buf0+2) = ((*(buf0+2))+val1);
      *(buf0+3) = ((*(buf0+3))+val2);
    }
    *((float4*)((data0_20480+(Lidx1<<2)))) = (float4){((float)((*(buf0+0)))),((float)((*(buf0+1)))),((float)((*(buf0+2)))),((float)((*(buf0+3))))};
  }
}
