
void E_toks_128_2_2(__fp16* restrict data0_262144, float* restrict data1_32768, float* restrict data2_131072, float* restrict data3_327680, float* restrict data4_128, const int start_pos_, const int toks_) {
  for (int Lidx1 = 0; Lidx1 < toks_; Lidx1++) {
    float val0 = (*(data4_128+Lidx1));
    int alu0 = (start_pos_+Lidx1);
    int alu1 = (Lidx1<<8);
    for (int Lidx2_1 = 0; Lidx2_1 < 128; Lidx2_1++) {
      int alu2 = (alu1+Lidx2_1);
      float val1 = (*(data1_32768+(alu2+128)));
      float val2 = (*(data1_32768+alu2));
      int alu3 = (((alu0&511)<<8)+Lidx2_1);
      float val3 = (*(data2_131072+(alu3+128)));
      float val4 = (*(data2_131072+alu3));
      int alu4 = ((Lidx1*2560)+Lidx2_1);
      float val5 = (*(data3_327680+(alu4+2304)));
      float val6 = (*(data3_327680+(alu4+2432)));
      int alu5 = ((start_pos_<<8)+alu1+Lidx2_1);
      int alu6 = ((((alu0+512)&1023)<<8)+Lidx2_1);
      *(data0_262144+(alu5+128)) = ((__fp16)(((val1*val4)+(val2*val3))));
      *(data0_262144+alu5) = ((__fp16)(((val2*val4)-(val1*val3))));
      *(data0_262144+(alu6+128)) = ((__fp16)((val6/val0)));
      *(data0_262144+alu6) = ((__fp16)((val5/val0)));
    }
  }
}
