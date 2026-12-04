
void E_toks_256_2_2(__fp16* restrict data0_524288, float* restrict data1_65536, float* restrict data2_262144, float* restrict data3_655360, float* restrict data4_128, const int start_pos_, const int toks_) {
  for (int Lidx1 = 0; Lidx1 < toks_; Lidx1++) {
    float val0 = (*(data4_128+Lidx1));
    int alu0 = (start_pos_+Lidx1);
    int alu1 = (Lidx1<<9);
    for (int Lidx2_1 = 0; Lidx2_1 < 256; Lidx2_1++) {
      int alu2 = (alu1+Lidx2_1);
      float val1 = (*(data1_65536+(alu2+256)));
      float val2 = (*(data1_65536+alu2));
      int alu3 = (((alu0&511)<<9)+Lidx2_1);
      float val3 = (*(data2_262144+(alu3+256)));
      float val4 = (*(data2_262144+alu3));
      int alu4 = ((Lidx1*5120)+Lidx2_1);
      float val5 = (*(data3_655360+(alu4+4608)));
      float val6 = (*(data3_655360+(alu4+4864)));
      int alu5 = ((start_pos_<<9)+alu1+Lidx2_1);
      int alu6 = ((((alu0+512)&1023)<<9)+Lidx2_1);
      *(data0_524288+(alu5+256)) = ((__fp16)(((val1*val4)+(val2*val3))));
      *(data0_524288+alu5) = ((__fp16)(((val2*val4)-(val1*val3))));
      *(data0_524288+(alu6+256)) = ((__fp16)((val6/val0)));
      *(data0_524288+alu6) = ((__fp16)((val5/val0)));
    }
  }
}
