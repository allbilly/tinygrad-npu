typedef float float4 __attribute__((aligned(16),ext_vector_type(4)));
void E_131072_4(float* restrict data0_524288, float* restrict data1_524288) {
  for (int Lidx0 = 0; Lidx0 < 131072; Lidx0++) {
    int alu0 = (Lidx0<<2);
    float4 val0 = (*((float4*)((data1_524288+alu0))));
    *((float4*)((data0_524288+alu0))) = val0;
  }
}
