
void E_256_2_2(__fp16* restrict data0_524288, float* restrict data1_5120, float* restrict data2_1, __fp16* restrict data3_512, float* restrict data4_262144, float* restrict data5_1, const int start_pos_) {
  float val0 = (*(data2_1+0));
  float val1 = (*(data5_1+0));
  for (int Lidx1_1 = 0; Lidx1_1 < 256; Lidx1_1++) {
    __fp16 val2 = (*(data3_512+(Lidx1_1+256)));
    __fp16 val3 = (*(data3_512+Lidx1_1));
    float val4 = (*(data1_5120+(Lidx1_1+4096)));
    float val5 = (*(data1_5120+(Lidx1_1+4352)));
    float val6 = (*(data1_5120+(Lidx1_1+4608)));
    float val7 = (*(data1_5120+(Lidx1_1+4864)));
    int alu0 = ((start_pos_<<9)+Lidx1_1);
    int alu1 = (alu0+256);
    float val8 = (*(data4_262144+alu1));
    float val9 = (*(data4_262144+alu0));
    float alu2 = ((val4/val0)*((float)(val3)));
    float alu3 = ((val5/val0)*((float)(val2)));
    *(data0_524288+alu1) = ((__fp16)(((alu3*val9)+(alu2*val8))));
    *(data0_524288+(alu0+262144)) = ((__fp16)((val6/val1)));
    *(data0_524288+(alu0+262400)) = ((__fp16)((val7/val1)));
    *(data0_524288+alu0) = ((__fp16)(((alu2*val9)-(alu3*val8))));
  }
}
