typedef float float4 __attribute__((aligned(16),ext_vector_type(4)));
void r_128_32_32_4(float* restrict data0_4096, float* restrict data1_524288) {
  float buf0[1];
  for (int Lidx1 = 0; Lidx1 < 128; Lidx1++) {
    for (int Lidx2 = 0; Lidx2 < 32; Lidx2++) {
      *(buf0+0) = 0.0f;
      for (int Lidx0 = 0; Lidx0 < 32; Lidx0++) {
        float4 val0 = (*((float4*)((data1_524288+((Lidx0<<2)+(Lidx1<<7)+(Lidx2<<14))))));
        *(buf0+0) = ((*(buf0+0))+(val0[0]*val0[0])+(val0[1]*val0[1])+(val0[2]*val0[2])+(val0[3]*val0[3]));
      }
      *(data0_4096+((Lidx1<<5)+Lidx2)) = __builtin_sqrtf((((*(buf0+0))*0.0078125f)+9.999999974752427e-07f));
    }
  }
}
