
void E_8_128_256_2(float* restrict data0_524288, float* restrict data1_655360, float* restrict data2_1024, __fp16* restrict data3_512, float* restrict data4_262144) {
  for (int Lidx0 = 0; Lidx0 < 8; Lidx0++) {
    for (int Lidx1 = 0; Lidx1 < 128; Lidx1++) {
      float val0 = (*(data2_1024+((Lidx0<<7)+Lidx1)));
      for (int Lidx2_1 = 0; Lidx2_1 < 256; Lidx2_1++) {
        __fp16 val1 = (*(data3_512+(Lidx2_1+256)));
        __fp16 val2 = (*(data3_512+Lidx2_1));
        int alu0 = ((Lidx0<<9)+Lidx2_1+(Lidx1*5120));
        float val3 = (*(data1_655360+(alu0+256)));
        float val4 = (*(data1_655360+alu0));
        int alu1 = ((Lidx1<<9)+Lidx2_1);
        float val5 = (*(data4_262144+(alu1+256)));
        float val6 = (*(data4_262144+alu1));
        int alu2 = (alu1+(Lidx0<<16));
        float alu3 = ((val3/val0)*((float)(val1)));
        float alu4 = ((val4/val0)*((float)(val2)));
        *(data0_524288+(alu2+256)) = ((alu3*val6)+(alu4*val5));
        *(data0_524288+alu2) = ((alu4*val6)-(alu3*val5));
      }
    }
  }
}
