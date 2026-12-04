
void E_512_3(__fp16* restrict data0_1536, unsigned char* restrict data1_6144) {
  for (int Lidx0 = 0; Lidx0 < 512; Lidx0++) {
    int alu0 = (Lidx0*12);
    unsigned char val0 = (*(data1_6144+(alu0+1)));
    unsigned char val1 = (*(data1_6144+(alu0+10)));
    unsigned char val2 = (*(data1_6144+(alu0+11)));
    unsigned char val3 = (*(data1_6144+(alu0+2)));
    unsigned char val4 = (*(data1_6144+(alu0+3)));
    unsigned char val5 = (*(data1_6144+(alu0+4)));
    unsigned char val6 = (*(data1_6144+(alu0+5)));
    unsigned char val7 = (*(data1_6144+(alu0+6)));
    unsigned char val8 = (*(data1_6144+(alu0+7)));
    unsigned char val9 = (*(data1_6144+(alu0+8)));
    unsigned char val10 = (*(data1_6144+(alu0+9)));
    unsigned char val11 = (*(data1_6144+alu0));
    int alu1 = (Lidx0*3);
    *(data0_1536+(alu1+1)) = ((__fp16)(__builtin_bit_cast(float, (unsigned int)((((unsigned int)(val5))+(((unsigned int)(val6))<<8u)+(((unsigned int)(val7))<<16u)+(((unsigned int)(val8))<<24u))))));
    *(data0_1536+(alu1+2)) = ((__fp16)(__builtin_bit_cast(float, (unsigned int)((((unsigned int)(val9))+(((unsigned int)(val10))<<8u)+(((unsigned int)(val1))<<16u)+(((unsigned int)(val2))<<24u))))));
    *(data0_1536+alu1) = ((__fp16)(__builtin_bit_cast(float, (unsigned int)((((unsigned int)(val11))+(((unsigned int)(val0))<<8u)+(((unsigned int)(val3))<<16u)+(((unsigned int)(val4))<<24u))))));
  }
}
