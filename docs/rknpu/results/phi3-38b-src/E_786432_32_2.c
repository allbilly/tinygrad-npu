
void E_786432_32_2(unsigned char* restrict args_16) {
  unsigned long val0 = (*(((unsigned long*)(args_16))+0));
  unsigned long val1 = (*(((unsigned long*)(args_16))+1));
  for (int Lidx1 = 0; Lidx1 < 786432; Lidx1++) {
    int alu0 = (Lidx1*34);
    unsigned char val2 = (*(((unsigned char*)(val1))+(alu0+1)));
    unsigned char val3 = (*(((unsigned char*)(val1))+(alu0+26738688)));
    unsigned char val4 = (*(((unsigned char*)(val1))+(alu0+26738689)));
    unsigned char val5 = (*(((unsigned char*)(val1))+alu0));
    for (int Lidx2_1 = 0; Lidx2_1 < 32; Lidx2_1++) {
      int alu1 = (alu0+Lidx2_1);
      unsigned char val6 = (*(((unsigned char*)(val1))+(alu1+2)));
      unsigned char val7 = (*(((unsigned char*)(val1))+(alu1+26738690)));
      int alu2 = ((Lidx1<<5)+Lidx2_1);
      *(((__fp16*)(val0))+(alu2+25165824)) = ((__fp16)((((float)(__builtin_bit_cast(__fp16, (unsigned short)(((unsigned short)((((unsigned int)(((unsigned short)(val3))))+((unsigned int)(((unsigned short)((((unsigned int)(((unsigned short)(val4))))<<8u))))))))))))*((float)(__builtin_bit_cast(signed char, (unsigned char)(val7)))))));
      *(((__fp16*)(val0))+alu2) = ((__fp16)((((float)(__builtin_bit_cast(__fp16, (unsigned short)(((unsigned short)((((unsigned int)(((unsigned short)(val5))))+((unsigned int)(((unsigned short)((((unsigned int)(((unsigned short)(val2))))<<8u))))))))))))*((float)(__builtin_bit_cast(signed char, (unsigned char)(val6)))))));
    }
  }
}
