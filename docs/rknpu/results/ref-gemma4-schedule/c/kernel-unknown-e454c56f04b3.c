
void E_28toks2A153629(float* restrict data0_196608, float* restrict data1_196608, float* restrict data2_196608, float* restrict data3_196608, const int toks_) {
  for (int Lidx0 = 0; Lidx0 < (toks_*1536); Lidx0++) {
    float val0 = (*(data1_196608+Lidx0));
    float val1 = (*(data2_196608+Lidx0));
    float val2 = (*(data3_196608+Lidx0));
    *(data0_196608+Lidx0) = (val0+val1+val2);
  }
}
