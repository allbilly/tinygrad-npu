typedef __fp16 __fp164 __attribute__((aligned(2),ext_vector_type(4)));
void E_128_64_32_4_4(unsigned char* restrict args_24) {
  unsigned long val0 = (*(((unsigned long*)(args_24))+0));
  unsigned long val1 = (*(((unsigned long*)(args_24))+1));
  unsigned long val2 = (*(((unsigned long*)(args_24))+2));
  for (int Lidx1 = 0; Lidx1 < 128; Lidx1++) {
    int val3 = (*(((int*)(val1))+Lidx1));
    for (int Lidx2_0 = 0; Lidx2_0 < 64; Lidx2_0++) {
      int alu0 = ((val3*2176)+(Lidx2_0*34));
      for (int Lidx2_1 = 0; Lidx2_1 < 32; Lidx2_1++) {
        for (int Lidx3 = 0; Lidx3 < 4; Lidx3++) {
          int alu1 = (Lidx3*62080);
          _Bool alu2 = (val3<(alu1+15520));
          _Bool alu3 = (val3<(alu1+31040));
          _Bool alu4 = ((alu2==0)&alu3);
          unsigned char val4 = (alu4?*(((unsigned char*)(val2))+(alu0+Lidx2_1+2)):((unsigned char)(0u)));
          _Bool alu5 = (val3<(alu1+46560));
          _Bool alu6 = ((alu3==0)&alu5);
          unsigned char val5 = (alu6?*(((unsigned char*)(val2))+(alu0+Lidx2_1+2)):((unsigned char)(0u)));
          _Bool alu7 = ((alu5==0)&(val3<(alu1+62080)));
          unsigned char val6 = (alu7?*(((unsigned char*)(val2))+(alu0+Lidx2_1+2)):((unsigned char)(0u)));
          _Bool alu8 = (((val3<alu1)==0)&alu2);
          unsigned char val7 = (alu8?*(((unsigned char*)(val2))+(alu0+Lidx2_1+2)):((unsigned char)(0u)));
          unsigned char val8 = (alu4?*(((unsigned char*)(val2))+(alu0+1)):((unsigned char)(0u)));
          unsigned char val9 = (alu6?*(((unsigned char*)(val2))+(alu0+1)):((unsigned char)(0u)));
          unsigned char val10 = (alu7?*(((unsigned char*)(val2))+(alu0+1)):((unsigned char)(0u)));
          unsigned char val11 = (alu8?*(((unsigned char*)(val2))+(alu0+1)):((unsigned char)(0u)));
          unsigned char val12 = (alu4?*(((unsigned char*)(val2))+alu0):((unsigned char)(0u)));
          unsigned char val13 = (alu6?*(((unsigned char*)(val2))+alu0):((unsigned char)(0u)));
          unsigned char val14 = (alu7?*(((unsigned char*)(val2))+alu0):((unsigned char)(0u)));
          unsigned char val15 = (alu8?*(((unsigned char*)(val2))+alu0):((unsigned char)(0u)));
          __fp16 alu9 = (alu4?((__fp16)((((float)(__builtin_bit_cast(__fp16, (unsigned short)(((unsigned short)((((unsigned int)(((unsigned short)(val12))))+((unsigned int)(((unsigned short)((((unsigned int)(((unsigned short)(val8))))<<8u))))))))))))*((float)(__builtin_bit_cast(signed char, (unsigned char)(val4))))))):((__fp16)(0.0f)));
          __fp16 alu10 = (alu6?((__fp16)((((float)(__builtin_bit_cast(__fp16, (unsigned short)(((unsigned short)((((unsigned int)(((unsigned short)(val13))))+((unsigned int)(((unsigned short)((((unsigned int)(((unsigned short)(val9))))<<8u))))))))))))*((float)(__builtin_bit_cast(signed char, (unsigned char)(val5))))))):((__fp16)(0.0f)));
          __fp16 alu11 = (alu7?((__fp16)((((float)(__builtin_bit_cast(__fp16, (unsigned short)(((unsigned short)((((unsigned int)(((unsigned short)(val14))))+((unsigned int)(((unsigned short)((((unsigned int)(((unsigned short)(val10))))<<8u))))))))))))*((float)(__builtin_bit_cast(signed char, (unsigned char)(val6))))))):((__fp16)(0.0f)));
          __fp16 alu12 = (alu8?((__fp16)((((float)(__builtin_bit_cast(__fp16, (unsigned short)(((unsigned short)((((unsigned int)(((unsigned short)(val15))))+((unsigned int)(((unsigned short)((((unsigned int)(((unsigned short)(val11))))<<8u))))))))))))*((float)(__builtin_bit_cast(signed char, (unsigned char)(val7))))))):((__fp16)(0.0f)));
          *((__fp164*)((((__fp16*)(val0))+((Lidx2_0<<9)+(Lidx2_1<<4)+(Lidx3<<2)+(Lidx1<<15))))) = (__fp164){alu12,alu9,alu10,alu11};
        }
      }
    }
  }
}
