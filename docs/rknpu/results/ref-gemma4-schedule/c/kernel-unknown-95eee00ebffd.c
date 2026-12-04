
void E_28toks2A153629(float* restrict data0_196608, __fp16* restrict data1_196608, const int toks_) {
  for (int Lidx0 = 0; Lidx0 < (toks_*1536); Lidx0++) {
    __fp16 val0 = (*(data1_196608+Lidx0));
    *(data0_196608+Lidx0) = (((float)(val0))*39.191837310791016f);
  }
}
