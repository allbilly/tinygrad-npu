
void E_4096_3(float* restrict data0_12288, float* restrict data1_24576) {
  for (int Lidx0 = 0; Lidx0 < 4096; Lidx0++) {
    int alu0 = (Lidx0*3);
    float val0 = (*(data1_24576+(alu0+12288)));
    float val1 = (*(data1_24576+(alu0+12289)));
    float val2 = (*(data1_24576+(alu0+12290)));
    *(data0_12288+(alu0+1)) = val1;
    *(data0_12288+(alu0+2)) = val2;
    *(data0_12288+alu0) = val0;
  }
}
