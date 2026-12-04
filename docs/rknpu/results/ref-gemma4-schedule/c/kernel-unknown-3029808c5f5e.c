
void E_8_128_128_2(float* restrict data0_262144, float* restrict data1_327680, float* restrict data2_1024, __fp16* restrict data3_256, float* restrict data4_131072) {
  for (int Lidx0 = 0; Lidx0 < 8; Lidx0++) {
    for (int Lidx1 = 0; Lidx1 < 128; Lidx1++) {
      float val0 = (*(data2_1024+((Lidx0<<7)+Lidx1)));
      for (int Lidx2_1 = 0; Lidx2_1 < 128; Lidx2_1++) {
        __fp16 val1 = (*(data3_256+(Lidx2_1+128)));
        __fp16 val2 = (*(data3_256+Lidx2_1));
        int alu0 = ((Lidx0<<8)+Lidx2_1+(Lidx1*2560));
        float val3 = (*(data1_327680+(alu0+128)));
        float val4 = (*(data1_327680+alu0));
        int alu1 = ((Lidx1<<8)+Lidx2_1);
        float val5 = (*(data4_131072+(alu1+128)));
        float val6 = (*(data4_131072+alu1));
        int alu2 = (alu1+(Lidx0<<15));
        float alu3 = ((val3/val0)*((float)(val1)));
        float alu4 = ((val4/val0)*((float)(val2)));
        *(data0_262144+(alu2+128)) = ((alu3*val6)+(alu4*val5));
        *(data0_262144+alu2) = ((alu4*val6)-(alu3*val5));
      }
    }
  }
}
