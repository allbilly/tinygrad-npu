typedef float float4 __attribute__((aligned(16),ext_vector_type(4)));
typedef __fp16 __fp164 __attribute__((aligned(8),ext_vector_type(4)));
void E_256_4(__fp16* restrict data0_1024, float* restrict data1_1024) {
  for (int Lidx0 = 0; Lidx0 < 256; Lidx0++) {
    int alu0 = (Lidx0<<2);
    float4 val0 = (*((float4*)((data1_1024+alu0))));
    *((__fp164*)((data0_1024+alu0))) = (__fp164){((__fp16)(val0[0])),((__fp16)(val0[1])),((__fp16)(val0[2])),((__fp16)(val0[3]))};
  }
}
