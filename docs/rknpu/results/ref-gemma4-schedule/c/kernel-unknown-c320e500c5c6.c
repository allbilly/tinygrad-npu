typedef float float4 __attribute__((aligned(16),ext_vector_type(4)));
void E_32_4(float* restrict data0_128, float* restrict data1_256) {
  for (int Lidx0 = 0; Lidx0 < 32; Lidx0++) {
    int alu0 = (Lidx0<<2);
    float4 val0 = (*((float4*)((data1_256+(alu0+128)))));
    *((float4*)((data0_128+alu0))) = val0;
  }
}
