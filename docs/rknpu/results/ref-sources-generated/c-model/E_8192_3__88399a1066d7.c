
void E_8192_3(float* restrict data0_24576, float* restrict data1_90112) {
  for (int Lidx0 = 0; Lidx0 < 8192; Lidx0++) {
    int alu0 = (Lidx0*3);
    float val0 = (*(data1_90112+(alu0+65536)));
    float val1 = (*(data1_90112+(alu0+65537)));
    float val2 = (*(data1_90112+(alu0+65538)));
    *(data0_24576+(alu0+1)) = val1;
    *(data0_24576+(alu0+2)) = val2;
    *(data0_24576+alu0) = val0;
  }
}
