
void E_512_3(float* restrict data0_1536, float* restrict data1_1536, float* restrict data2_1, unsigned char* restrict data3_6144) {
  float val0 = (*(data2_1+0));
  for (int Lidx0 = 0; Lidx0 < 512; Lidx0++) {
    int alu0 = (Lidx0*12);
    unsigned char val1 = (*(data3_6144+(alu0+1)));
    unsigned char val2 = (*(data3_6144+(alu0+10)));
    unsigned char val3 = (*(data3_6144+(alu0+11)));
    unsigned char val4 = (*(data3_6144+(alu0+2)));
    unsigned char val5 = (*(data3_6144+(alu0+3)));
    unsigned char val6 = (*(data3_6144+(alu0+4)));
    unsigned char val7 = (*(data3_6144+(alu0+5)));
    unsigned char val8 = (*(data3_6144+(alu0+6)));
    unsigned char val9 = (*(data3_6144+(alu0+7)));
    unsigned char val10 = (*(data3_6144+(alu0+8)));
    unsigned char val11 = (*(data3_6144+(alu0+9)));
    unsigned char val12 = (*(data3_6144+alu0));
    int alu1 = (Lidx0*3);
    int alu2 = (alu1+1);
    float val13 = (*(data1_1536+alu2));
    int alu3 = (alu1+2);
    float val14 = (*(data1_1536+alu3));
    float val15 = (*(data1_1536+alu1));
    *(data0_1536+alu2) = ((val13/val0)*((float)(((__fp16)(__builtin_bit_cast(float, (unsigned int)((((unsigned int)(val6))+(((unsigned int)(val7))<<8u)+(((unsigned int)(val8))<<16u)+(((unsigned int)(val9))<<24u)))))))));
    *(data0_1536+alu3) = ((val14/val0)*((float)(((__fp16)(__builtin_bit_cast(float, (unsigned int)((((unsigned int)(val10))+(((unsigned int)(val11))<<8u)+(((unsigned int)(val2))<<16u)+(((unsigned int)(val3))<<24u)))))))));
    *(data0_1536+alu1) = ((val15/val0)*((float)(((__fp16)(__builtin_bit_cast(float, (unsigned int)((((unsigned int)(val12))+(((unsigned int)(val1))<<8u)+(((unsigned int)(val4))<<16u)+(((unsigned int)(val5))<<24u)))))))));
  }
}
