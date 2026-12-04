
void E_128_2_2(__fp16* restrict data0_262144, float* restrict data1_2560, float* restrict data2_1, __fp16* restrict data3_256, float* restrict data4_131072, float* restrict data5_1, const int start_pos_) {
  float val0 = (*(data2_1+0));
  float val1 = (*(data5_1+0));
  for (int Lidx1_1 = 0; Lidx1_1 < 128; Lidx1_1++) {
    __fp16 val2 = (*(data3_256+(Lidx1_1+128)));
    __fp16 val3 = (*(data3_256+Lidx1_1));
    float val4 = (*(data1_2560+(Lidx1_1+2048)));
    float val5 = (*(data1_2560+(Lidx1_1+2176)));
    float val6 = (*(data1_2560+(Lidx1_1+2304)));
    float val7 = (*(data1_2560+(Lidx1_1+2432)));
    int alu0 = ((start_pos_<<8)+Lidx1_1);
    int alu1 = (alu0+128);
    float val8 = (*(data4_131072+alu1));
    float val9 = (*(data4_131072+alu0));
    float alu2 = ((val4/val0)*((float)(val3)));
    float alu3 = ((val5/val0)*((float)(val2)));
    *(data0_262144+alu1) = ((__fp16)(((alu3*val9)+(alu2*val8))));
    *(data0_262144+(alu0+131072)) = ((__fp16)((val6/val1)));
    *(data0_262144+(alu0+131200)) = ((__fp16)((val7/val1)));
    *(data0_262144+alu0) = ((__fp16)(((alu2*val9)-(alu3*val8))));
  }
}
