
void E_toks_512_3(float* restrict data0_196608, float* restrict data1_196608, float* restrict data2_196608, float* restrict data3_196608, float* restrict data4_128, __fp16* restrict data5_1536, const int toks_) {
  for (int Lidx0 = 0; Lidx0 < toks_; Lidx0++) {
    float val0 = (*(data4_128+Lidx0));
    for (int Lidx1 = 0; Lidx1 < 512; Lidx1++) {
      int alu0 = (Lidx1*3);
      __fp16 val1 = (*(data5_1536+(alu0+1)));
      __fp16 val2 = (*(data5_1536+(alu0+2)));
      __fp16 val3 = (*(data5_1536+alu0));
      int alu1 = ((Lidx0*1536)+alu0);
      int alu2 = (alu1+1);
      float val4 = (*(data1_196608+alu2));
      int alu3 = (alu1+2);
      float val5 = (*(data1_196608+alu3));
      float val6 = (*(data1_196608+alu1));
      float val7 = (*(data2_196608+alu2));
      float val8 = (*(data2_196608+alu3));
      float val9 = (*(data2_196608+alu1));
      float val10 = (*(data3_196608+alu2));
      float val11 = (*(data3_196608+alu3));
      float val12 = (*(data3_196608+alu1));
      *(data0_196608+alu2) = (val4+(((val7+val10)/val0)*((float)(val1))));
      *(data0_196608+alu3) = (val5+(((val8+val11)/val0)*((float)(val2))));
      *(data0_196608+alu1) = (val6+(((val9+val12)/val0)*((float)(val3))));
    }
  }
}
