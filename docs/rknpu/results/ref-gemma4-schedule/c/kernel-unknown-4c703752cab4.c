typedef float float4 __attribute__((aligned(16),ext_vector_type(4)));
void E_8_4(float* restrict data0_32) {
  for (int Lidx0 = 0; Lidx0 < 8; Lidx0++) {
    *((float4*)((data0_32+(Lidx0<<2)))) = (float4){1.0f,1.0f,1.0f,1.0f};
  }
}
