typedef __fp16 __fp164 __attribute__((aligned(2),ext_vector_type(4)));
void E_819200_8_4(unsigned char* restrict args_32) {
  unsigned long val0 = (*(((unsigned long*)(args_32))+0));
  unsigned long val1 = (*(((unsigned long*)(args_32))+1));
  unsigned long val2 = (*(((unsigned long*)(args_32))+2));
  unsigned long val3 = (*(((unsigned long*)(args_32))+3));
  for (int Lidx0 = 0; Lidx0 < 819200; Lidx0++) {
    int alu0 = (Lidx0*34);
    _Bool alu1 = (Lidx0<655360);
    unsigned char val4 = (alu1?*(((unsigned char*)(val1))+(alu0+1)):((unsigned char)(0u)));
    unsigned char val5 = (alu1?*(((unsigned char*)(val1))+alu0):((unsigned char)(0u)));
    _Bool alu2 = (Lidx0<737280);
    _Bool alu3 = ((655359<Lidx0)&alu2);
    unsigned char val6 = (alu3?*(((unsigned char*)(val2))+(alu0+-22282239)):((unsigned char)(0u)));
    unsigned char val7 = (alu3?*(((unsigned char*)(val2))+(alu0+-22282240)):((unsigned char)(0u)));
    _Bool alu4 = (737279<Lidx0);
    unsigned char val8 = (alu4?*(((unsigned char*)(val3))+(alu0+-25067519)):((unsigned char)(0u)));
    unsigned char val9 = (alu4?*(((unsigned char*)(val3))+(alu0+-25067520)):((unsigned char)(0u)));
    float cast0 = ((float)(__builtin_bit_cast(__fp16, (unsigned short)(((unsigned short)((((unsigned int)(((unsigned short)(val5))))+((unsigned int)(((unsigned short)((((unsigned int)(((unsigned short)(val4))))<<8u))))))))))));
    float cast1 = ((float)(__builtin_bit_cast(__fp16, (unsigned short)(((unsigned short)((((unsigned int)(((unsigned short)(val7))))+((unsigned int)(((unsigned short)((((unsigned int)(((unsigned short)(val6))))<<8u))))))))))));
    float cast2 = ((float)(__builtin_bit_cast(__fp16, (unsigned short)(((unsigned short)((((unsigned int)(((unsigned short)(val9))))+((unsigned int)(((unsigned short)((((unsigned int)(((unsigned short)(val8))))<<8u))))))))))));
    for (int Lidx1_1 = 0; Lidx1_1 < 8; Lidx1_1++) {
      int alu5 = (Lidx1_1<<2);
      int alu6 = (alu0+alu5);
      unsigned char val10 = (alu1?*(((unsigned char*)(val1))+(alu6+2)):((unsigned char)(0u)));
      unsigned char val11 = (alu1?*(((unsigned char*)(val1))+(alu6+3)):((unsigned char)(0u)));
      unsigned char val12 = (alu1?*(((unsigned char*)(val1))+(alu6+4)):((unsigned char)(0u)));
      unsigned char val13 = (alu1?*(((unsigned char*)(val1))+(alu6+5)):((unsigned char)(0u)));
      unsigned char val14 = (alu3?*(((unsigned char*)(val2))+(alu6+-22282235)):((unsigned char)(0u)));
      unsigned char val15 = (alu3?*(((unsigned char*)(val2))+(alu6+-22282236)):((unsigned char)(0u)));
      unsigned char val16 = (alu3?*(((unsigned char*)(val2))+(alu6+-22282237)):((unsigned char)(0u)));
      unsigned char val17 = (alu3?*(((unsigned char*)(val2))+(alu6+-22282238)):((unsigned char)(0u)));
      unsigned char val18 = (alu4?*(((unsigned char*)(val3))+(alu6+-25067515)):((unsigned char)(0u)));
      unsigned char val19 = (alu4?*(((unsigned char*)(val3))+(alu6+-25067516)):((unsigned char)(0u)));
      unsigned char val20 = (alu4?*(((unsigned char*)(val3))+(alu6+-25067517)):((unsigned char)(0u)));
      unsigned char val21 = (alu4?*(((unsigned char*)(val3))+(alu6+-25067518)):((unsigned char)(0u)));
      __fp16 alu7 = (alu1?((__fp16)((cast0*((float)(__builtin_bit_cast(signed char, (unsigned char)(val10))))))):((__fp16)(0.0f)));
      __fp16 alu8 = (alu3?((__fp16)((cast1*((float)(__builtin_bit_cast(signed char, (unsigned char)(val17))))))):((__fp16)(0.0f)));
      __fp16 alu9 = (alu2?((__fp16)(0.0f)):((__fp16)((cast2*((float)(__builtin_bit_cast(signed char, (unsigned char)(val21))))))));
      __fp16 alu10 = (alu1?((__fp16)((cast0*((float)(__builtin_bit_cast(signed char, (unsigned char)(val11))))))):((__fp16)(0.0f)));
      __fp16 alu11 = (alu3?((__fp16)((cast1*((float)(__builtin_bit_cast(signed char, (unsigned char)(val16))))))):((__fp16)(0.0f)));
      __fp16 alu12 = (alu2?((__fp16)(0.0f)):((__fp16)((cast2*((float)(__builtin_bit_cast(signed char, (unsigned char)(val20))))))));
      __fp16 alu13 = (alu1?((__fp16)((cast0*((float)(__builtin_bit_cast(signed char, (unsigned char)(val12))))))):((__fp16)(0.0f)));
      __fp16 alu14 = (alu3?((__fp16)((cast1*((float)(__builtin_bit_cast(signed char, (unsigned char)(val15))))))):((__fp16)(0.0f)));
      __fp16 alu15 = (alu2?((__fp16)(0.0f)):((__fp16)((cast2*((float)(__builtin_bit_cast(signed char, (unsigned char)(val19))))))));
      __fp16 alu16 = (alu1?((__fp16)((cast0*((float)(__builtin_bit_cast(signed char, (unsigned char)(val13))))))):((__fp16)(0.0f)));
      __fp16 alu17 = (alu3?((__fp16)((cast1*((float)(__builtin_bit_cast(signed char, (unsigned char)(val14))))))):((__fp16)(0.0f)));
      __fp16 alu18 = (alu2?((__fp16)(0.0f)):((__fp16)((cast2*((float)(__builtin_bit_cast(signed char, (unsigned char)(val18))))))));
      *((__fp164*)((((__fp16*)(val0))+((Lidx0<<5)+alu5)))) = (__fp164){(alu7+alu8+alu9),(alu10+alu11+alu12),(alu13+alu14+alu15),(alu16+alu17+alu18)};
    }
  }
}
