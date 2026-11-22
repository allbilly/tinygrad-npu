typedef float float4 __attribute__((aligned(16),ext_vector_type(4)));
typedef __fp16 __fp164 __attribute__((aligned(8),ext_vector_type(4)));
void E_toks_3088_4(__fp16* restrict data0_1581056, float* restrict data1_786432, float* restrict data2_4096, float* restrict data3_786432, float* restrict data4_4096, const int toks_) {
  float4 cast0 = (float4){0.0f,0.0f,0.0f,0.0f};
  for (int Lidx0 = 0; Lidx0 < toks_; Lidx0++) {
    int alu0 = (Lidx0&63);
    _Bool alu1 = (Lidx0<64);
    for (int Lidx1 = 0; Lidx1 < 3088; Lidx1++) {
      int alu2 = (Lidx1<<2);
      int alu3 = ((alu0*12288)+alu2);
      _Bool alu4 = (Lidx1<3072);
      float4 val0 = (alu4?*((float4*)((data1_786432+alu3))):cast0);
      int alu5 = ((alu0<<6)+alu2+-12288);
      _Bool alu6 = (3071<Lidx1);
      float4 val1 = (alu6?*((float4*)((data2_4096+alu5))):cast0);
      float4 val2 = (alu4?*((float4*)((data3_786432+alu3))):cast0);
      float4 val3 = (alu6?*((float4*)((data4_4096+alu5))):cast0);
      float alu7 = (alu4?val0[0]:val1[0]);
      float alu8 = (alu4?val2[0]:val3[0]);
      float alu9 = (alu1?alu7:alu8);
      float alu10 = (alu4?val0[1]:val1[1]);
      float alu11 = (alu4?val2[1]:val3[1]);
      float alu12 = (alu1?alu10:alu11);
      float alu13 = (alu4?val0[2]:val1[2]);
      float alu14 = (alu4?val2[2]:val3[2]);
      float alu15 = (alu1?alu13:alu14);
      float alu16 = (alu4?val0[3]:val1[3]);
      float alu17 = (alu4?val2[3]:val3[3]);
      float alu18 = (alu1?alu16:alu17);
      *((__fp164*)((data0_1581056+((Lidx0*12352)+alu2)))) = (__fp164){((__fp16)(alu9)),((__fp16)(alu12)),((__fp16)(alu15)),((__fp16)(alu18))};
    }
  }
}
