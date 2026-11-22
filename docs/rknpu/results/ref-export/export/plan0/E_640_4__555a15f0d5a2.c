typedef __fp16 __fp164 __attribute__((aligned(8),ext_vector_type(4)));
typedef float float4 __attribute__((aligned(16),ext_vector_type(4)));
void E_640_4(float* restrict data0_2560, __fp16* restrict data1_2560) {
  for (int Lidx0 = 0; Lidx0 < 640; Lidx0++) {
    int alu0 = (Lidx0<<2);
    __fp164 val0 = (*((__fp164*)((data1_2560+alu0))));
    *((float4*)((data0_2560+alu0))) = (float4){((float)(val0[0])),((float)(val0[1])),((float)(val0[2])),((float)(val0[3]))};
  }
}
