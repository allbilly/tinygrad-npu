typedef float float4 __attribute__((aligned(16),ext_vector_type(4)));
void E_128_640_4(float* restrict data0_327680, float* restrict data1_327680, const int toks_) {
  for (int Lidx0 = 0; Lidx0 < 128; Lidx0++) {
    for (int Lidx1 = 0; Lidx1 < 640; Lidx1++) {
      int alu0 = ((Lidx0*2560)+(Lidx1<<2));
      float4 val0 = ((Lidx0<toks_)?*((float4*)((data1_327680+alu0))):(float4){0.0f,0.0f,0.0f,0.0f});
      *((float4*)((data0_327680+alu0))) = val0;
    }
  }
}
