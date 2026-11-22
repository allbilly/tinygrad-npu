
void r_16_9(float* restrict data0_16, float* restrict data1_144) {
  for (int Lidx1 = 0; Lidx1 < 16; Lidx1++) {
    int alu0 = (Lidx1*9);
    float val0 = (*(data1_144+(alu0+1)));
    float val1 = (*(data1_144+(alu0+2)));
    float val2 = (*(data1_144+(alu0+3)));
    float val3 = (*(data1_144+(alu0+4)));
    float val4 = (*(data1_144+(alu0+5)));
    float val5 = (*(data1_144+(alu0+6)));
    float val6 = (*(data1_144+(alu0+7)));
    float val7 = (*(data1_144+(alu0+8)));
    float val8 = (*(data1_144+alu0));
    float alu1 = ((val8<val0)?val0:val8);
    float alu2 = ((alu1<val1)?val1:alu1);
    float alu3 = ((alu2<val2)?val2:alu2);
    float alu4 = ((alu3<val3)?val3:alu3);
    float alu5 = ((alu4<val4)?val4:alu4);
    float alu6 = ((alu5<val5)?val5:alu5);
    float alu7 = ((alu6<val6)?val6:alu6);
    float alu8 = ((alu7<val7)?val7:alu7);
    *(data0_16+Lidx1) = alu8;
  }
}
