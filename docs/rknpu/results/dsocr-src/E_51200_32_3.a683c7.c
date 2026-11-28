
void E_51200_32_3(unsigned char* restrict args_32) {
  unsigned long val0 = (*(((unsigned long*)(args_32))+0));
  unsigned long val1 = (*(((unsigned long*)(args_32))+1));
  unsigned long val2 = (*(((unsigned long*)(args_32))+2));
  unsigned long val3 = (*(((unsigned long*)(args_32))+3));
  for (int Lidx1 = 0; Lidx1 < 51200; Lidx1++) {
    int alu0 = (Lidx1*34);
    int alu1 = (alu0+1);
    unsigned char val4 = (*(((unsigned char*)(val1))+alu1));
    unsigned char val5 = (*(((unsigned char*)(val1))+alu0));
    unsigned char val6 = (*(((unsigned char*)(val2))+alu1));
    unsigned char val7 = (*(((unsigned char*)(val2))+alu0));
    unsigned char val8 = (*(((unsigned char*)(val3))+alu1));
    unsigned char val9 = (*(((unsigned char*)(val3))+alu0));
    for (int Lidx2_1 = 0; Lidx2_1 < 32; Lidx2_1++) {
      int alu2 = (alu0+Lidx2_1+2);
      unsigned char val10 = (*(((unsigned char*)(val1))+alu2));
      unsigned char val11 = (*(((unsigned char*)(val2))+alu2));
      unsigned char val12 = (*(((unsigned char*)(val3))+alu2));
      int alu3 = ((Lidx1<<5)+Lidx2_1);
      *(((__fp16*)(val0))+(alu3+1638400)) = ((__fp16)((((float)(__builtin_bit_cast(__fp16, (unsigned short)(((unsigned short)((((unsigned int)(((unsigned short)(val7))))+((unsigned int)(((unsigned short)((((unsigned int)(((unsigned short)(val6))))<<8u))))))))))))*((float)(__builtin_bit_cast(signed char, (unsigned char)(val11)))))));
      *(((__fp16*)(val0))+(alu3+3276800)) = ((__fp16)((((float)(__builtin_bit_cast(__fp16, (unsigned short)(((unsigned short)((((unsigned int)(((unsigned short)(val9))))+((unsigned int)(((unsigned short)((((unsigned int)(((unsigned short)(val8))))<<8u))))))))))))*((float)(__builtin_bit_cast(signed char, (unsigned char)(val12)))))));
      *(((__fp16*)(val0))+alu3) = ((__fp16)((((float)(__builtin_bit_cast(__fp16, (unsigned short)(((unsigned short)((((unsigned int)(((unsigned short)(val5))))+((unsigned int)(((unsigned short)((((unsigned int)(((unsigned short)(val4))))<<8u))))))))))))*((float)(__builtin_bit_cast(signed char, (unsigned char)(val10)))))));
    }
  }
}
