
void E_272_4(unsigned char* restrict data0_1088, unsigned char* restrict data1_9408) {
  for (int Lidx0 = 0; Lidx0 < 272; Lidx0++) {
    int alu0 = (Lidx0<<2);
    unsigned char val0 = (*(data1_9408+(alu0+8320)));
    unsigned char val1 = (*(data1_9408+(alu0+8321)));
    unsigned char val2 = (*(data1_9408+(alu0+8322)));
    unsigned char val3 = (*(data1_9408+(alu0+8323)));
    *(data0_1088+(alu0+1)) = val1;
    *(data0_1088+(alu0+2)) = val2;
    *(data0_1088+(alu0+3)) = val3;
    *(data0_1088+alu0) = val0;
  }
}
