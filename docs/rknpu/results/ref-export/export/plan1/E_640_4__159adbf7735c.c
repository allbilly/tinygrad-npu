typedef __fp16 __fp164 __attribute__((aligned(8),ext_vector_type(4)));
void E_640_4(__fp16* restrict data0_2560, unsigned char* restrict data1_10240) {
  for (int Lidx0 = 0; Lidx0 < 640; Lidx0++) {
    int alu0 = (Lidx0<<4);
    unsigned char val0 = (*(data1_10240+(alu0+1)));
    unsigned char val1 = (*(data1_10240+(alu0+10)));
    unsigned char val2 = (*(data1_10240+(alu0+11)));
    unsigned char val3 = (*(data1_10240+(alu0+12)));
    unsigned char val4 = (*(data1_10240+(alu0+13)));
    unsigned char val5 = (*(data1_10240+(alu0+14)));
    unsigned char val6 = (*(data1_10240+(alu0+15)));
    unsigned char val7 = (*(data1_10240+(alu0+2)));
    unsigned char val8 = (*(data1_10240+(alu0+3)));
    unsigned char val9 = (*(data1_10240+(alu0+4)));
    unsigned char val10 = (*(data1_10240+(alu0+5)));
    unsigned char val11 = (*(data1_10240+(alu0+6)));
    unsigned char val12 = (*(data1_10240+(alu0+7)));
    unsigned char val13 = (*(data1_10240+(alu0+8)));
    unsigned char val14 = (*(data1_10240+(alu0+9)));
    unsigned char val15 = (*(data1_10240+alu0));
    *((__fp164*)((data0_2560+(Lidx0<<2)))) = (__fp164){((__fp16)(__builtin_bit_cast(float, (unsigned int)((((unsigned int)(val15))+(((unsigned int)(val0))<<8u)+(((unsigned int)(val7))<<16u)+(((unsigned int)(val8))<<24u)))))),((__fp16)(__builtin_bit_cast(float, (unsigned int)((((unsigned int)(val9))+(((unsigned int)(val10))<<8u)+(((unsigned int)(val11))<<16u)+(((unsigned int)(val12))<<24u)))))),((__fp16)(__builtin_bit_cast(float, (unsigned int)((((unsigned int)(val13))+(((unsigned int)(val14))<<8u)+(((unsigned int)(val1))<<16u)+(((unsigned int)(val2))<<24u)))))),((__fp16)(__builtin_bit_cast(float, (unsigned int)((((unsigned int)(val3))+(((unsigned int)(val4))<<8u)+(((unsigned int)(val5))<<16u)+(((unsigned int)(val6))<<24u))))))};
  }
}
