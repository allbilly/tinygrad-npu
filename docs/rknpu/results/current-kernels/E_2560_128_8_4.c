typedef __fp16 __fp164 __attribute__((aligned(2),ext_vector_type(4)));
void E_2560_128_8_4(unsigned char* restrict args_16) {
  unsigned long val0 = (*(((unsigned long*)(args_16))+0));
  unsigned long val1 = (*(((unsigned long*)(args_16))+1));
  for (int Lidx0 = 0; Lidx0 < 2560; Lidx0++) {
    for (int Lidx1_0 = 0; Lidx1_0 < 128; Lidx1_0++) {
      int alu0 = ((Lidx0*9792)+(Lidx1_0*34));
      unsigned char val2 = (*(((unsigned char*)(val1))+(alu0+4352)));
      unsigned char val3 = (*(((unsigned char*)(val1))+(alu0+4353)));
      float cast0 = ((float)(__builtin_bit_cast(__fp16, (unsigned short)(((unsigned short)((((unsigned int)(((unsigned short)(val2))))+((unsigned int)(((unsigned short)((((unsigned int)(((unsigned short)(val3))))<<8u))))))))))));
      for (int Lidx1_1 = 0; Lidx1_1 < 8; Lidx1_1++) {
        int alu1 = (Lidx1_1<<2);
        int alu2 = (alu0+alu1);
        unsigned char val4 = (*(((unsigned char*)(val1))+(alu2+4354)));
        unsigned char val5 = (*(((unsigned char*)(val1))+(alu2+4355)));
        unsigned char val6 = (*(((unsigned char*)(val1))+(alu2+4356)));
        unsigned char val7 = (*(((unsigned char*)(val1))+(alu2+4357)));
        *((__fp164*)((((__fp16*)(val0))+((Lidx1_0<<5)+alu1+(Lidx0<<12))))) = (__fp164){((__fp16)((cast0*((float)(__builtin_bit_cast(signed char, (unsigned char)(val4))))))),((__fp16)((cast0*((float)(__builtin_bit_cast(signed char, (unsigned char)(val5))))))),((__fp16)((cast0*((float)(__builtin_bit_cast(signed char, (unsigned char)(val6))))))),((__fp16)((cast0*((float)(__builtin_bit_cast(signed char, (unsigned char)(val7)))))))};
      }
    }
  }
}
