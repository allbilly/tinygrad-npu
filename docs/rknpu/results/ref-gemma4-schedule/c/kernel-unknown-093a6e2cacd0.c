
void E_toks_512_3(float* restrict data0_196608, float* restrict data1_196608, float* restrict data2_196608, float* restrict data3_128, __fp16* restrict data4_1536, __fp16* restrict data5_1, const int toks_) {
  __fp16 val0 = (*(data5_1+0));
  float cast0 = ((float)(val0));
  for (int Lidx0 = 0; Lidx0 < toks_; Lidx0++) {
    float val1 = (*(data3_128+Lidx0));
    for (int Lidx1 = 0; Lidx1 < 512; Lidx1++) {
      int alu0 = (Lidx1*3);
      __fp16 val2 = (*(data4_1536+(alu0+1)));
      __fp16 val3 = (*(data4_1536+(alu0+2)));
      __fp16 val4 = (*(data4_1536+alu0));
      int alu1 = ((Lidx0*1536)+alu0);
      int alu2 = (alu1+1);
      float val5 = (*(data1_196608+alu2));
      int alu3 = (alu1+2);
      float val6 = (*(data1_196608+alu3));
      float val7 = (*(data1_196608+alu1));
      float val8 = (*(data2_196608+alu2));
      float val9 = (*(data2_196608+alu3));
      float val10 = (*(data2_196608+alu1));
      *(data0_196608+alu2) = ((val5+((val8/val1)*((float)(val2))))*cast0);
      *(data0_196608+alu3) = ((val6+((val9/val1)*((float)(val3))))*cast0);
      *(data0_196608+alu1) = ((val7+((val10/val1)*((float)(val4))))*cast0);
    }
  }
}
