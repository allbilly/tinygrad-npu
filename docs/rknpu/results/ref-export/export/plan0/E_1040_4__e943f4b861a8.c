
void E_1040_4(unsigned char* restrict data0_4160, unsigned char* restrict data1_9408) {
  for (int Lidx0 = 0; Lidx0 < 1040; Lidx0++) {
    int alu0 = (Lidx0<<2);
    int alu1 = (alu0+1);
    unsigned char val0 = (*(data1_9408+alu1));
    int alu2 = (alu0+2);
    unsigned char val1 = (*(data1_9408+alu2));
    int alu3 = (alu0+3);
    unsigned char val2 = (*(data1_9408+alu3));
    unsigned char val3 = (*(data1_9408+alu0));
    *(data0_4160+alu1) = val0;
    *(data0_4160+alu2) = val1;
    *(data0_4160+alu3) = val2;
    *(data0_4160+alu0) = val3;
  }
}
