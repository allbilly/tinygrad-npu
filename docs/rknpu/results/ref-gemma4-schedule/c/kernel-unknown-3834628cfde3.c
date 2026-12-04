
void E_3(float* restrict data0_3, float* restrict data1_3) {
  for (int Lidx0 = 0; Lidx0 < 3; Lidx0++) {
    float val0 = (*(data1_3+Lidx0));
    *(data0_3+Lidx0) = (val0+1.0f);
  }
}
