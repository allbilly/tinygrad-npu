
void E_393216_32_2(unsigned char* restrict args_24) {
  unsigned long val0 = (*(((unsigned long*)(args_24))+0));
  unsigned long val1 = (*(((unsigned long*)(args_24))+1));
  unsigned long val2 = (*(((unsigned long*)(args_24))+2));
  for (int Lidx1 = 0; Lidx1 < 393216; Lidx1++) {
    int alu0 = (Lidx1*34);
    int alu1 = (alu0+1);
    unsigned char val3 = (*(((unsigned char*)(val1))+alu1));
    unsigned char val4 = (*(((unsigned char*)(val1))+alu0));
    unsigned char val5 = (*(((unsigned char*)(val2))+alu1));
    unsigned char val6 = (*(((unsigned char*)(val2))+alu0));
    for (int Lidx2_1 = 0; Lidx2_1 < 32; Lidx2_1++) {
      int alu2 = (alu0+Lidx2_1+2);
      unsigned char val7 = (*(((unsigned char*)(val1))+alu2));
      unsigned char val8 = (*(((unsigned char*)(val2))+alu2));
      int alu3 = ((Lidx1<<5)+Lidx2_1);
      *(((__fp16*)(val0))+(alu3+12582912)) = ((__fp16)((((float)(__builtin_bit_cast(__fp16, (unsigned short)(((unsigned short)((((unsigned int)(((unsigned short)(val6))))+((unsigned int)(((unsigned short)((((unsigned int)(((unsigned short)(val5))))<<8u))))))))))))*((float)(__builtin_bit_cast(signed char, (unsigned char)(val8)))))));
      *(((__fp16*)(val0))+alu3) = ((__fp16)((((float)(__builtin_bit_cast(__fp16, (unsigned short)(((unsigned short)((((unsigned int)(((unsigned short)(val4))))+((unsigned int)(((unsigned short)((((unsigned int)(((unsigned short)(val3))))<<8u))))))))))))*((float)(__builtin_bit_cast(signed char, (unsigned char)(val7)))))));
    }
  }
}
