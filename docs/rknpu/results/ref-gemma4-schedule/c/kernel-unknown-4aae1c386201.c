
void E_294912_32_2(float* restrict data0_18874368, unsigned char* restrict data1_10027008, unsigned char* restrict data2_10027008) {
  for (int Lidx0_1 = 0; Lidx0_1 < 294912; Lidx0_1++) {
    int alu0 = (Lidx0_1*34);
    int alu1 = (alu0+1);
    unsigned char val0 = (*(data1_10027008+alu1));
    unsigned char val1 = (*(data1_10027008+alu0));
    unsigned char val2 = (*(data2_10027008+alu1));
    unsigned char val3 = (*(data2_10027008+alu0));
    for (int Lidx1_1 = 0; Lidx1_1 < 32; Lidx1_1++) {
      int alu2 = (alu0+Lidx1_1+2);
      unsigned char val4 = (*(data1_10027008+alu2));
      unsigned char val5 = (*(data2_10027008+alu2));
      int alu3 = ((Lidx0_1<<5)+Lidx1_1);
      *(data0_18874368+(alu3+9437184)) = ((float)(((__fp16)((((float)(__builtin_bit_cast(__fp16, (unsigned short)((((unsigned short)(val3))+(((unsigned short)(val2))<<((unsigned short)(8u))))))))*((float)(__builtin_bit_cast(signed char, (unsigned char)(val5)))))))));
      *(data0_18874368+alu3) = ((float)(((__fp16)((((float)(__builtin_bit_cast(__fp16, (unsigned short)((((unsigned short)(val1))+(((unsigned short)(val0))<<((unsigned short)(8u))))))))*((float)(__builtin_bit_cast(signed char, (unsigned char)(val4)))))))));
    }
  }
}
