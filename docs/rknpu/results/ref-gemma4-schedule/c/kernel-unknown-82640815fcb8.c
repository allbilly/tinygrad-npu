
void E_4587520_3(float* restrict data0_13762560, unsigned char* restrict data1_27525120) {
  for (int Lidx0 = 0; Lidx0 < 4587520; Lidx0++) {
    int alu0 = (Lidx0*6);
    unsigned char val0 = (*(data1_27525120+(alu0+1)));
    unsigned char val1 = (*(data1_27525120+(alu0+2)));
    unsigned char val2 = (*(data1_27525120+(alu0+3)));
    unsigned char val3 = (*(data1_27525120+(alu0+4)));
    unsigned char val4 = (*(data1_27525120+(alu0+5)));
    unsigned char val5 = (*(data1_27525120+alu0));
    int alu1 = (Lidx0*3);
    *(data0_13762560+(alu1+1)) = ((float)(((__fp16)(__builtin_bit_cast(float, (unsigned int)((((unsigned int)((((unsigned short)(val1))+(((unsigned short)(val2))<<((unsigned short)(8u))))))<<16u)))))));
    *(data0_13762560+(alu1+2)) = ((float)(((__fp16)(__builtin_bit_cast(float, (unsigned int)((((unsigned int)((((unsigned short)(val3))+(((unsigned short)(val4))<<((unsigned short)(8u))))))<<16u)))))));
    *(data0_13762560+alu1) = ((float)(((__fp16)(__builtin_bit_cast(float, (unsigned int)((((unsigned int)((((unsigned short)(val5))+(((unsigned short)(val0))<<((unsigned short)(8u))))))<<16u)))))));
  }
}
