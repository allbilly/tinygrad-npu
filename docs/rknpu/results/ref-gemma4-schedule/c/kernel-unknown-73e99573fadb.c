
void E_65536_3(float* restrict data0_196608, float* restrict data1_196608) {
  for (int Lidx0 = 0; Lidx0 < 65536; Lidx0++) {
    int alu0 = (Lidx0*3);
    int alu1 = (alu0+1);
    float val0 = (*(data1_196608+alu1));
    int alu2 = (alu0+2);
    float val1 = (*(data1_196608+alu2));
    float val2 = (*(data1_196608+alu0));
    *(data0_196608+alu1) = val0;
    *(data0_196608+alu2) = val1;
    *(data0_196608+alu0) = val2;
  }
}
