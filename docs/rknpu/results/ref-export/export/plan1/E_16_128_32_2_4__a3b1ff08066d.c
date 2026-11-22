
void E_16_128_32_2_4(float* restrict data0_524288, float* restrict data1_524288, float* restrict data2_32768, const int toks_, const int start_pos_) {
  for (int Lidx0 = 0; Lidx0 < 16; Lidx0++) {
    for (int Lidx1 = 0; Lidx1 < 128; Lidx1++) {
      int alu0 = (Lidx1%toks_);
      _Bool alu1 = (Lidx1<toks_);
      for (int Lidx2_1 = 0; Lidx2_1 < 32; Lidx2_1++) {
        int alu2 = ((alu0<<8)+Lidx2_1+((((Lidx1/toks_)+Lidx0)&15)<<15));
        float val0 = (alu1?*(data1_524288+(alu2+32)):0.0f);
        int alu3 = ((Lidx1<<8)+Lidx2_1+(Lidx0<<15));
        int alu4 = (alu3+128);
        float val1 = (alu1?*(data1_524288+alu4):0.0f);
        int alu5 = (alu3+160);
        float val2 = (alu1?*(data1_524288+alu5):0.0f);
        int alu6 = (alu3+192);
        float val3 = (alu1?*(data1_524288+alu6):0.0f);
        int alu7 = (alu3+224);
        float val4 = (alu1?*(data1_524288+alu7):0.0f);
        int alu8 = (alu3+64);
        float val5 = (alu1?*(data1_524288+alu8):0.0f);
        int alu9 = (alu3+96);
        float val6 = (alu1?*(data1_524288+alu9):0.0f);
        float val7 = (alu1?*(data1_524288+alu2):0.0f);
        int alu10 = ((((start_pos_+alu0)&511)<<6)+Lidx2_1);
        float val8 = (alu1?*(data2_32768+(alu10+32)):0.0f);
        float val9 = (alu1?*(data2_32768+alu10):0.0f);
        float alu11 = (alu1?((val0*val9)+(val7*val8)):0.0f);
        float alu12 = (alu1?((val7*val9)-(val0*val8)):0.0f);
        *(data0_524288+alu4) = val1;
        *(data0_524288+alu5) = val2;
        *(data0_524288+alu6) = val3;
        *(data0_524288+alu7) = val4;
        *(data0_524288+(alu3+32)) = alu11;
        *(data0_524288+alu8) = val5;
        *(data0_524288+alu9) = val6;
        *(data0_524288+alu3) = alu12;
      }
    }
  }
}
