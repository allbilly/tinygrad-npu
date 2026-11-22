
void E_8192_3(float* restrict data0_24576) {
  for (int Lidx0 = 0; Lidx0 < 8192; Lidx0++) {
    int alu0 = (Lidx0*3);
    *(data0_24576+(alu0+1)) = 0.0f;
    *(data0_24576+(alu0+2)) = 0.0f;
    *(data0_24576+alu0) = 0.0f;
  }
}
