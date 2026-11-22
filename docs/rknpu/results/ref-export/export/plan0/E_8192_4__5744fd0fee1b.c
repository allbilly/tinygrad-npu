
void E_8192_4(float* restrict data0_32768, float* restrict data1_24576, float* restrict data2_12352) {
  for (int Lidx1 = 0; Lidx1 < 8192; Lidx1++) {
    int alu0 = (Lidx1+16384);
    float val0 = (*(data1_24576+alu0));
    int alu1 = (Lidx1+8192);
    float val1 = (*(data1_24576+alu1));
    float val2 = (*(data1_24576+Lidx1));
    float val3 = (*(data2_12352+Lidx1));
    *(data0_32768+alu0) = val0;
    *(data0_32768+(Lidx1+24576)) = ((float)(((__fp16)(val3))));
    *(data0_32768+alu1) = val1;
    *(data0_32768+Lidx1) = val2;
  }
}
