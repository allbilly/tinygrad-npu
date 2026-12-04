
void E_2048_3(float* restrict data0_6144, float* restrict data1_12288) {
  for (int Lidx0 = 0; Lidx0 < 2048; Lidx0++) {
    int alu0 = (Lidx0*3);
    float val0 = (*(data1_12288+(alu0+6144)));
    float val1 = (*(data1_12288+(alu0+6145)));
    float val2 = (*(data1_12288+(alu0+6146)));
    *(data0_6144+(alu0+1)) = val1;
    *(data0_6144+(alu0+2)) = val2;
    *(data0_6144+alu0) = val0;
  }
}
