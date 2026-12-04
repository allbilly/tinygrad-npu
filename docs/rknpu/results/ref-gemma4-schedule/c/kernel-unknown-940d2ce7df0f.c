
void E_8_128_256_2(float* restrict data0_524288, float* restrict data1_524288, float* restrict data2_262144, const int toks_, const int start_pos_) {
  for (int Lidx0 = 0; Lidx0 < 8; Lidx0++) {
    for (int Lidx1 = 0; Lidx1 < 128; Lidx1++) {
      int alu0 = (Lidx1%toks_);
      _Bool alu1 = (Lidx1<toks_);
      for (int Lidx2_1 = 0; Lidx2_1 < 256; Lidx2_1++) {
        int alu2 = ((alu0<<9)+Lidx2_1+((((Lidx1/toks_)+Lidx0)&7)<<16));
        float val0 = (alu1?*(data1_524288+(alu2+256)):0.0f);
        float val1 = (alu1?*(data1_524288+alu2):0.0f);
        int alu3 = ((((start_pos_+alu0)&511)<<9)+Lidx2_1);
        float val2 = (alu1?*(data2_262144+(alu3+256)):0.0f);
        float val3 = (alu1?*(data2_262144+alu3):0.0f);
        int alu4 = ((Lidx1<<9)+Lidx2_1+(Lidx0<<16));
        float alu5 = (alu1?((val0*val3)+(val1*val2)):0.0f);
        float alu6 = (alu1?((val1*val3)-(val0*val2)):0.0f);
        *(data0_524288+(alu4+256)) = alu5;
        *(data0_524288+alu4) = alu6;
      }
    }
  }
}
