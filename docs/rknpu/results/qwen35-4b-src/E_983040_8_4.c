typedef __fp16 __fp164 __attribute__((aligned(2),ext_vector_type(4)));
void E_983040_8_4(unsigned char* restrict args_24) {
  unsigned long val0 = (*(((unsigned long*)(args_24))+0));
  unsigned long val1 = (*(((unsigned long*)(args_24))+1));
  unsigned long val2 = (*(((unsigned long*)(args_24))+2));
  for (int Lidx0 = 0; Lidx0 < 983040; Lidx0++) {
    int alu0 = (Lidx0*34);
    _Bool alu1 = (Lidx0<655360);
    unsigned char val3 = (alu1?*(((unsigned char*)(val1))+(alu0+1)):((unsigned char)(0u)));
    unsigned char val4 = (alu1?*(((unsigned char*)(val1))+alu0):((unsigned char)(0u)));
    _Bool alu2 = (655359<Lidx0);
    unsigned char val5 = (alu2?*(((unsigned char*)(val2))+(alu0+-22282239)):((unsigned char)(0u)));
    unsigned char val6 = (alu2?*(((unsigned char*)(val2))+(alu0+-22282240)):((unsigned char)(0u)));
    float cast0 = ((float)(__builtin_bit_cast(__fp16, (unsigned short)(((unsigned short)((((unsigned int)(((unsigned short)(val4))))+((unsigned int)(((unsigned short)((((unsigned int)(((unsigned short)(val3))))<<8u))))))))))));
    float cast1 = ((float)(__builtin_bit_cast(__fp16, (unsigned short)(((unsigned short)((((unsigned int)(((unsigned short)(val6))))+((unsigned int)(((unsigned short)((((unsigned int)(((unsigned short)(val5))))<<8u))))))))))));
    for (int Lidx1_1 = 0; Lidx1_1 < 8; Lidx1_1++) {
      int alu3 = (Lidx1_1<<2);
      int alu4 = (alu0+alu3);
      unsigned char val7 = (alu1?*(((unsigned char*)(val1))+(alu4+2)):((unsigned char)(0u)));
      unsigned char val8 = (alu1?*(((unsigned char*)(val1))+(alu4+3)):((unsigned char)(0u)));
      unsigned char val9 = (alu1?*(((unsigned char*)(val1))+(alu4+4)):((unsigned char)(0u)));
      unsigned char val10 = (alu1?*(((unsigned char*)(val1))+(alu4+5)):((unsigned char)(0u)));
      unsigned char val11 = (alu2?*(((unsigned char*)(val2))+(alu4+-22282235)):((unsigned char)(0u)));
      unsigned char val12 = (alu2?*(((unsigned char*)(val2))+(alu4+-22282236)):((unsigned char)(0u)));
      unsigned char val13 = (alu2?*(((unsigned char*)(val2))+(alu4+-22282237)):((unsigned char)(0u)));
      unsigned char val14 = (alu2?*(((unsigned char*)(val2))+(alu4+-22282238)):((unsigned char)(0u)));
      __fp16 alu5 = (alu1?((__fp16)((cast0*((float)(__builtin_bit_cast(signed char, (unsigned char)(val7))))))):((__fp16)((cast1*((float)(__builtin_bit_cast(signed char, (unsigned char)(val14))))))));
      __fp16 alu6 = (alu1?((__fp16)((cast0*((float)(__builtin_bit_cast(signed char, (unsigned char)(val8))))))):((__fp16)((cast1*((float)(__builtin_bit_cast(signed char, (unsigned char)(val13))))))));
      __fp16 alu7 = (alu1?((__fp16)((cast0*((float)(__builtin_bit_cast(signed char, (unsigned char)(val9))))))):((__fp16)((cast1*((float)(__builtin_bit_cast(signed char, (unsigned char)(val12))))))));
      __fp16 alu8 = (alu1?((__fp16)((cast0*((float)(__builtin_bit_cast(signed char, (unsigned char)(val10))))))):((__fp16)((cast1*((float)(__builtin_bit_cast(signed char, (unsigned char)(val11))))))));
      *((__fp164*)((((__fp16*)(val0))+((Lidx0<<5)+alu3)))) = (__fp164){alu5,alu6,alu7,alu8};
    }
  }
}
