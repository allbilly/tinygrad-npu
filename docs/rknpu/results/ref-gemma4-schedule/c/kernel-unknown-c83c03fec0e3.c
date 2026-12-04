typedef float float4 __attribute__((aligned(16),ext_vector_type(4)));
void r_28toks2A3529_64_4(float* restrict data0_4480, float* restrict data1_1146880, const int toks_) {
  float buf0[1];
  for (int Lidx1 = 0; Lidx1 < (toks_*35); Lidx1++) {
    *(buf0+0) = 0.0f;
    for (int Lidx0 = 0; Lidx0 < 64; Lidx0++) {
      float4 val0 = (*((float4*)((data1_1146880+((Lidx0<<2)+(Lidx1<<8))))));
      *(buf0+0) = ((*(buf0+0))+(val0[0]*val0[0])+(val0[1]*val0[1])+(val0[2]*val0[2])+(val0[3]*val0[3]));
    }
    *(data0_4480+Lidx1) = __builtin_sqrtf((((*(buf0+0))*2.543131586207892e-06f)+9.999999974752427e-07f));
  }
}
