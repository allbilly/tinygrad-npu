typedef float float4 __attribute__((aligned(16),ext_vector_type(4)));
void r_1120_4_64_4(float* restrict data0_4480, float* restrict data1_1146880) {
  float buf0[4];
  for (int Lidx1 = 0; Lidx1 < 1120; Lidx1++) {
    *(buf0+0) = 0.0f;
    *(buf0+1) = 0.0f;
    *(buf0+2) = 0.0f;
    *(buf0+3) = 0.0f;
    for (int Lidx0 = 0; Lidx0 < 64; Lidx0++) {
      int alu4 = ((Lidx0<<2)+(Lidx1<<10));
      float4 val0 = (*((float4*)((data1_1146880+(alu4+256)))));
      float4 val1 = (*((float4*)((data1_1146880+(alu4+512)))));
      float4 val2 = (*((float4*)((data1_1146880+(alu4+768)))));
      float4 val3 = (*((float4*)((data1_1146880+alu4))));
      *(buf0+0) = ((*(buf0+0))+(val3[0]*val3[0])+(val3[1]*val3[1])+(val3[2]*val3[2])+(val3[3]*val3[3]));
      *(buf0+1) = ((*(buf0+1))+(val0[0]*val0[0])+(val0[1]*val0[1])+(val0[2]*val0[2])+(val0[3]*val0[3]));
      *(buf0+2) = ((*(buf0+2))+(val1[0]*val1[0])+(val1[1]*val1[1])+(val1[2]*val1[2])+(val1[3]*val1[3]));
      *(buf0+3) = ((*(buf0+3))+(val2[0]*val2[0])+(val2[1]*val2[1])+(val2[2]*val2[2])+(val2[3]*val2[3]));
    }
    *((float4*)((data0_4480+(Lidx1<<2)))) = (float4){__builtin_sqrtf((((*(buf0+0))*2.543131586207892e-06f)+9.999999974752427e-07f)),__builtin_sqrtf((((*(buf0+1))*2.543131586207892e-06f)+9.999999974752427e-07f)),__builtin_sqrtf((((*(buf0+2))*2.543131586207892e-06f)+9.999999974752427e-07f)),__builtin_sqrtf((((*(buf0+3))*2.543131586207892e-06f)+9.999999974752427e-07f))};
  }
}
