typedef float float4 __attribute__((aligned(16),ext_vector_type(4)));
void E_512_4(float* restrict data0_2048, float* restrict data1_6144) {
  for (int Lidx0 = 0; Lidx0 < 512; Lidx0++) {
    int alu0 = (Lidx0<<2);
    float4 val0 = (*((float4*)((data1_6144+(alu0+4096)))));
    *((float4*)((data0_2048+alu0))) = val0;
  }
}
