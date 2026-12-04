typedef float float4 __attribute__((aligned(16),ext_vector_type(4)));
void r_384_4(float* restrict data0_1, float* restrict data1_196608, const int toks_) {
  float buf0[1];
  *(buf0+0) = 0.0f;
  for (int Lidx0 = 0; Lidx0 < 384; Lidx0++) {
    float4 val0 = (*((float4*)((data1_196608+((toks_*1536)+(Lidx0<<2)+-1536)))));
    *(buf0+0) = ((*(buf0+0))+(val0[0]*val0[0])+(val0[1]*val0[1])+(val0[2]*val0[2])+(val0[3]*val0[3]));
  }
  *(data0_1+0) = __builtin_sqrtf((((*(buf0+0))*0.0006510416860692203f)+9.999999974752427e-07f));
}
