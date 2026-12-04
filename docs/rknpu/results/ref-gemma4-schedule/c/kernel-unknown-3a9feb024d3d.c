
void E_8_128_2(float* restrict data0_2048, float* restrict data1_2048, float* restrict data2_8, __fp16* restrict data3_256, float* restrict data4_131072, const int start_pos_) {
  for (int Lidx0 = 0; Lidx0 < 8; Lidx0++) {
    float val0 = (*(data2_8+Lidx0));
    for (int Lidx1_1 = 0; Lidx1_1 < 128; Lidx1_1++) {
      __fp16 val1 = (*(data3_256+(Lidx1_1+128)));
      __fp16 val2 = (*(data3_256+Lidx1_1));
      int alu0 = ((Lidx0<<8)+Lidx1_1);
      int alu1 = (alu0+128);
      float val3 = (*(data1_2048+alu1));
      float val4 = (*(data1_2048+alu0));
      int alu2 = ((start_pos_<<8)+Lidx1_1);
      float val5 = (*(data4_131072+(alu2+128)));
      float val6 = (*(data4_131072+alu2));
      float alu3 = ((val3/val0)*((float)(val1)));
      float alu4 = ((val4/val0)*((float)(val2)));
      *(data0_2048+alu1) = ((alu3*val6)+(alu4*val5));
      *(data0_2048+alu0) = ((alu4*val6)-(alu3*val5));
    }
  }
}
