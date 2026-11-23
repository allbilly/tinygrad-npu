typedef __fp16 __fp164 __attribute__((aligned(2),ext_vector_type(4)));
void E_20480_4(unsigned char* restrict args_16) {
  unsigned long val0 = (*(((unsigned long*)(args_16))+0));
  unsigned long val1 = (*(((unsigned long*)(args_16))+1));
  for (int Lidx0 = 0; Lidx0 < 20480; Lidx0++) {
    int alu0 = (Lidx0<<4);
    unsigned char val2 = (*(((unsigned char*)(val1))+(alu0+1)));
    unsigned char val3 = (*(((unsigned char*)(val1))+(alu0+10)));
    unsigned char val4 = (*(((unsigned char*)(val1))+(alu0+11)));
    unsigned char val5 = (*(((unsigned char*)(val1))+(alu0+12)));
    unsigned char val6 = (*(((unsigned char*)(val1))+(alu0+13)));
    unsigned char val7 = (*(((unsigned char*)(val1))+(alu0+14)));
    unsigned char val8 = (*(((unsigned char*)(val1))+(alu0+15)));
    unsigned char val9 = (*(((unsigned char*)(val1))+(alu0+2)));
    unsigned char val10 = (*(((unsigned char*)(val1))+(alu0+3)));
    unsigned char val11 = (*(((unsigned char*)(val1))+(alu0+4)));
    unsigned char val12 = (*(((unsigned char*)(val1))+(alu0+5)));
    unsigned char val13 = (*(((unsigned char*)(val1))+(alu0+6)));
    unsigned char val14 = (*(((unsigned char*)(val1))+(alu0+7)));
    unsigned char val15 = (*(((unsigned char*)(val1))+(alu0+8)));
    unsigned char val16 = (*(((unsigned char*)(val1))+(alu0+9)));
    unsigned char val17 = (*(((unsigned char*)(val1))+alu0));
    *((__fp164*)((((__fp16*)(val0))+(Lidx0<<2)))) = (__fp164){((__fp16)(__builtin_bit_cast(float, (unsigned int)((((unsigned int)(val17))+(((unsigned int)(val2))<<8u)+(((unsigned int)(val9))<<16u)+(((unsigned int)(val10))<<24u)))))),((__fp16)(__builtin_bit_cast(float, (unsigned int)((((unsigned int)(val11))+(((unsigned int)(val12))<<8u)+(((unsigned int)(val13))<<16u)+(((unsigned int)(val14))<<24u)))))),((__fp16)(__builtin_bit_cast(float, (unsigned int)((((unsigned int)(val15))+(((unsigned int)(val16))<<8u)+(((unsigned int)(val3))<<16u)+(((unsigned int)(val4))<<24u)))))),((__fp16)(__builtin_bit_cast(float, (unsigned int)((((unsigned int)(val5))+(((unsigned int)(val6))<<8u)+(((unsigned int)(val7))<<16u)+(((unsigned int)(val8))<<24u))))))};
  }
}
