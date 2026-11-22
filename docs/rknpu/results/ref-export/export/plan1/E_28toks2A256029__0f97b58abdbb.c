
void E_28toks2A256029(float* restrict data0_327680, __fp16* restrict data1_327680, const int toks_) {
  for (int Lidx0 = 0; Lidx0 < (toks_*2560); Lidx0++) {
    __fp16 val0 = (*(data1_327680+Lidx0));
    *(data0_327680+Lidx0) = ((float)(val0));
  }
}
