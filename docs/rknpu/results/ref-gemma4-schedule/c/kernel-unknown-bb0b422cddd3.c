typedef float float4 __attribute__((aligned(16),ext_vector_type(4)));
void E_1024_4(float* restrict data0_4096, float* restrict data1_12288) {
  for (int Lidx0 = 0; Lidx0 < 1024; Lidx0++) {
    int alu0 = (Lidx0<<2);
    float4 val0 = (*((float4*)((data1_12288+(alu0+4096)))));
    *((float4*)((data0_4096+alu0))) = val0;
  }
}
