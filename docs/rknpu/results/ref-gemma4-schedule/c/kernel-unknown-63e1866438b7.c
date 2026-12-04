typedef __fp16 __fp164 __attribute__((aligned(8),ext_vector_type(4)));
typedef float float4 __attribute__((aligned(16),ext_vector_type(4)));
void E_2_toks_128_4_4(float* restrict data0_524288, float* restrict data1_655360, float* restrict data2_1024, __fp16* restrict data3_512, const int toks_) {
  for (int Lidx0 = 0; Lidx0 < 2; Lidx0++) {
    for (int Lidx1 = 0; Lidx1 < toks_; Lidx1++) {
      int alu0 = ((Lidx0<<9)+Lidx1);
      float val0 = (*(data2_1024+(alu0+128)));
      float val1 = (*(data2_1024+(alu0+256)));
      float val2 = (*(data2_1024+(alu0+384)));
      float val3 = (*(data2_1024+alu0));
      for (int Lidx2 = 0; Lidx2 < 128; Lidx2++) {
        int alu1 = (Lidx2<<2);
        __fp164 val4 = (*((__fp164*)((data3_512+alu1))));
        int alu2 = ((Lidx0<<11)+alu1+(Lidx1*5120));
        float4 val5 = (*((float4*)((data1_655360+(alu2+1024)))));
        float4 val6 = (*((float4*)((data1_655360+(alu2+1536)))));
        float4 val7 = (*((float4*)((data1_655360+(alu2+512)))));
        float4 val8 = (*((float4*)((data1_655360+alu2))));
        float cast0 = ((float)(val4[0]));
        float cast1 = ((float)(val4[1]));
        float cast2 = ((float)(val4[2]));
        float cast3 = ((float)(val4[3]));
        int alu3 = ((Lidx1<<9)+alu1+(Lidx0<<18));
        *((float4*)((data0_524288+(alu3+131072)))) = (float4){((val5[0]/val1)*cast0),((val5[1]/val1)*cast1),((val5[2]/val1)*cast2),((val5[3]/val1)*cast3)};
        *((float4*)((data0_524288+(alu3+196608)))) = (float4){((val6[0]/val2)*cast0),((val6[1]/val2)*cast1),((val6[2]/val2)*cast2),((val6[3]/val2)*cast3)};
        *((float4*)((data0_524288+(alu3+65536)))) = (float4){((val7[0]/val0)*cast0),((val7[1]/val0)*cast1),((val7[2]/val0)*cast2),((val7[3]/val0)*cast3)};
        *((float4*)((data0_524288+alu3))) = (float4){((val8[0]/val3)*cast0),((val8[1]/val3)*cast1),((val8[2]/val3)*cast2),((val8[3]/val3)*cast3)};
      }
    }
  }
}
