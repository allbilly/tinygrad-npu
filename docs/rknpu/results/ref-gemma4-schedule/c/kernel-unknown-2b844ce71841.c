
void E_128_256_2_2(__fp16* restrict data0_524288, float* restrict data1_655360, float* restrict data2_128, __fp16* restrict data3_512, float* restrict data4_262144, float* restrict data5_128) {
  for (int Lidx1 = 0; Lidx1 < 128; Lidx1++) {
    float val0 = (*(data2_128+Lidx1));
    float val1 = (*(data5_128+Lidx1));
    for (int Lidx2_1 = 0; Lidx2_1 < 256; Lidx2_1++) {
      __fp16 val2 = (*(data3_512+(Lidx2_1+256)));
      __fp16 val3 = (*(data3_512+Lidx2_1));
      int alu0 = ((Lidx1*5120)+Lidx2_1);
      float val4 = (*(data1_655360+(alu0+4096)));
      float val5 = (*(data1_655360+(alu0+4352)));
      float val6 = (*(data1_655360+(alu0+4608)));
      float val7 = (*(data1_655360+(alu0+4864)));
      int alu1 = ((Lidx1<<9)+Lidx2_1);
      int alu2 = (alu1+256);
      float val8 = (*(data4_262144+alu2));
      float val9 = (*(data4_262144+alu1));
      float alu3 = ((val4/val0)*((float)(val3)));
      float alu4 = ((val5/val0)*((float)(val2)));
      *(data0_524288+alu2) = ((__fp16)(((alu4*val9)+(alu3*val8))));
      *(data0_524288+(alu1+262144)) = ((__fp16)((val6/val1)));
      *(data0_524288+(alu1+262400)) = ((__fp16)((val7/val1)));
      *(data0_524288+alu1) = ((__fp16)(((alu3*val9)-(alu4*val8))));
    }
  }
}
