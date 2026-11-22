typedef __fp16 __fp164 __attribute__((aligned(8),ext_vector_type(4)));
typedef float float4 __attribute__((aligned(16),ext_vector_type(4)));
void E_64_1024_4(float* restrict data0_262144, __fp16* restrict data1_524288, const int toks_) {
  for (int Lidx0 = 0; Lidx0 < 64; Lidx0++) {
    for (int Lidx1 = 0; Lidx1 < 1024; Lidx1++) {
      int alu0 = (Lidx1<<2);
      __fp164 val0 = ((Lidx0<toks_)?*((__fp164*)((data1_524288+(((Lidx0%toks_)<<12)+alu0)))):(__fp164){((__fp16)(0.0f)),((__fp16)(0.0f)),((__fp16)(0.0f)),((__fp16)(0.0f))});
      *((float4*)((data0_262144+((Lidx0<<12)+alu0)))) = (float4){((float)(val0[0])),((float)(val0[1])),((float)(val0[2])),((float)(val0[3]))};
    }
  }
}
