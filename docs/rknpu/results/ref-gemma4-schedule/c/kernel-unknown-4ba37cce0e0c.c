typedef __fp16 __fp164 __attribute__((aligned(8),ext_vector_type(4)));
typedef float float4 __attribute__((aligned(16),ext_vector_type(4)));
void E_128_384_4(float* restrict data0_196608, __fp16* restrict data1_196608, const int toks_) {
  for (int Lidx0 = 0; Lidx0 < 128; Lidx0++) {
    _Bool alu0 = (Lidx0<toks_);
    for (int Lidx1 = 0; Lidx1 < 384; Lidx1++) {
      int alu1 = ((Lidx0*1536)+(Lidx1<<2));
      __fp164 val0 = (alu0?*((__fp164*)((data1_196608+alu1))):(__fp164){((__fp16)(0.0f)),((__fp16)(0.0f)),((__fp16)(0.0f)),((__fp16)(0.0f))});
      float alu2 = (alu0?(((float)(val0[0]))*39.191837310791016f):0.0f);
      float alu3 = (alu0?(((float)(val0[1]))*39.191837310791016f):0.0f);
      float alu4 = (alu0?(((float)(val0[2]))*39.191837310791016f):0.0f);
      float alu5 = (alu0?(((float)(val0[3]))*39.191837310791016f):0.0f);
      *((float4*)((data0_196608+alu1))) = (float4){alu2,alu3,alu4,alu5};
    }
  }
}
