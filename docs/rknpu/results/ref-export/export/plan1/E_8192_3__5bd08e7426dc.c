
void E_8192_3(float* restrict data0_24576, float* restrict data1_1073152, const int toks_) {
  for (int Lidx0 = 0; Lidx0 < 8192; Lidx0++) {
    int alu0 = (Lidx0*3);
    int alu1 = ((toks_<<13)+alu0);
    float val0 = (*(data1_1073152+(alu1+1)));
    float val1 = (*(data1_1073152+(alu1+2)));
    float val2 = (*(data1_1073152+alu1));
    *(data0_24576+(alu0+1)) = val0;
    *(data0_24576+(alu0+2)) = val1;
    *(data0_24576+alu0) = val2;
  }
}
