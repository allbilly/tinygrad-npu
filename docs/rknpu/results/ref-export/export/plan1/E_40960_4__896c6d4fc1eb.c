typedef float float4 __attribute__((aligned(16),ext_vector_type(4)));
void E_40960_4(float* restrict data0_163840, float* restrict data1_327680) {
  for (int Lidx0 = 0; Lidx0 < 40960; Lidx0++) {
    int alu0 = (Lidx0<<2);
    float4 val0 = (*((float4*)((data1_327680+alu0))));
    *((float4*)((data0_163840+alu0))) = val0;
  }
}
