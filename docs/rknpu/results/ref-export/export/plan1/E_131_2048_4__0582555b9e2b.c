typedef __fp16 __fp164 __attribute__((aligned(8),ext_vector_type(4)));
typedef float float4 __attribute__((aligned(16),ext_vector_type(4)));
void E_131_2048_4(float* restrict data0_1073152, float* restrict data1_24576, __fp16* restrict data2_1581056, const int toks_, const int start_pos_) {
  for (int Lidx0 = 0; Lidx0 < 131; Lidx0++) {
    _Bool alu0 = (Lidx0<(toks_+3));
    for (int Lidx1 = 0; Lidx1 < 2048; Lidx1++) {
      int alu1 = (Lidx1<<2);
      __fp164 val0 = ((alu0&(2<Lidx0))?*((__fp164*)((data2_1581056+((Lidx0*12352)+alu1+-37056)))):(__fp164){((__fp16)(0.0f)),((__fp16)(0.0f)),((__fp16)(0.0f)),((__fp16)(0.0f))});
      int alu2 = ((Lidx0<<13)+alu1);
      float4 val1 = (((Lidx0<3)&(start_pos_!=0))?*((float4*)((data1_24576+alu2))):(float4){0.0f,0.0f,0.0f,0.0f});
      float alu3 = (alu0?(val1[0]+((float)(val0[0]))):0.0f);
      float alu4 = (alu0?(val1[1]+((float)(val0[1]))):0.0f);
      float alu5 = (alu0?(val1[2]+((float)(val0[2]))):0.0f);
      float alu6 = (alu0?(val1[3]+((float)(val0[3]))):0.0f);
      *((float4*)((data0_1073152+alu2))) = (float4){alu3,alu4,alu5,alu6};
    }
  }
}
