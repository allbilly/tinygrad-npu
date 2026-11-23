
void E_1024_3(unsigned char* restrict args_32) {
  unsigned long val0 = (*(((unsigned long*)(args_32))+0));
  unsigned long val1 = (*(((unsigned long*)(args_32))+1));
  unsigned long val2 = (*(((unsigned long*)(args_32))+2));
  unsigned long val3 = (*(((unsigned long*)(args_32))+3));
  float val4 = (*(((float*)(val2))+0));
  for (int Lidx0 = 0; Lidx0 < 1024; Lidx0++) {
    int alu0 = (Lidx0*12);
    unsigned char val5 = (*(((unsigned char*)(val3))+(alu0+1)));
    unsigned char val6 = (*(((unsigned char*)(val3))+(alu0+10)));
    unsigned char val7 = (*(((unsigned char*)(val3))+(alu0+11)));
    unsigned char val8 = (*(((unsigned char*)(val3))+(alu0+2)));
    unsigned char val9 = (*(((unsigned char*)(val3))+(alu0+3)));
    unsigned char val10 = (*(((unsigned char*)(val3))+(alu0+4)));
    unsigned char val11 = (*(((unsigned char*)(val3))+(alu0+5)));
    unsigned char val12 = (*(((unsigned char*)(val3))+(alu0+6)));
    unsigned char val13 = (*(((unsigned char*)(val3))+(alu0+7)));
    unsigned char val14 = (*(((unsigned char*)(val3))+(alu0+8)));
    unsigned char val15 = (*(((unsigned char*)(val3))+(alu0+9)));
    unsigned char val16 = (*(((unsigned char*)(val3))+alu0));
    int alu1 = (Lidx0*3);
    float val17 = (*(((float*)(val1))+(alu1+390144)));
    float val18 = (*(((float*)(val1))+(alu1+390145)));
    float val19 = (*(((float*)(val1))+(alu1+390146)));
    *(((float*)(val0))+(alu1+1)) = ((val18/val4)*((float)(((__fp16)(__builtin_bit_cast(float, (unsigned int)((((unsigned int)(val10))+(((unsigned int)(val11))<<8u)+(((unsigned int)(val12))<<16u)+(((unsigned int)(val13))<<24u)))))))));
    *(((float*)(val0))+(alu1+2)) = ((val19/val4)*((float)(((__fp16)(__builtin_bit_cast(float, (unsigned int)((((unsigned int)(val14))+(((unsigned int)(val15))<<8u)+(((unsigned int)(val6))<<16u)+(((unsigned int)(val7))<<24u)))))))));
    *(((float*)(val0))+alu1) = ((val17/val4)*((float)(((__fp16)(__builtin_bit_cast(float, (unsigned int)((((unsigned int)(val16))+(((unsigned int)(val5))<<8u)+(((unsigned int)(val8))<<16u)+(((unsigned int)(val9))<<24u)))))))));
  }
}
