
void E_140_80_8_10_4(unsigned char* restrict args_24) {
  unsigned long val0 = (*(((unsigned long*)(args_24))+0));
  unsigned long val1 = (*(((unsigned long*)(args_24))+1));
  unsigned long val2 = (*(((unsigned long*)(args_24))+2));
  for (int Lidx1 = 0; Lidx1 < 140; Lidx1++) {
    int val3 = (*(((int*)(val1))+Lidx1));
    for (int Lidx2_0 = 0; Lidx2_0 < 80; Lidx2_0++) {
      int alu0 = ((val3*2720)+(Lidx2_0*34));
      for (int Lidx2_1 = 0; Lidx2_1 < 8; Lidx2_1++) {
        int alu1 = (alu0+(Lidx2_1<<2));
        for (int Lidx3 = 0; Lidx3 < 10; Lidx3++) {
          int alu2 = (Lidx3*24832);
          _Bool alu3 = (((val3<alu2)==0)&(val3<(alu2+24832)));
          unsigned char val4 = (alu3?*(((unsigned char*)(val2))+(alu1+2)):((unsigned char)(0u)));
          unsigned char val5 = (alu3?*(((unsigned char*)(val2))+(alu1+3)):((unsigned char)(0u)));
          unsigned char val6 = (alu3?*(((unsigned char*)(val2))+(alu1+4)):((unsigned char)(0u)));
          unsigned char val7 = (alu3?*(((unsigned char*)(val2))+(alu1+5)):((unsigned char)(0u)));
          unsigned char val8 = (alu3?*(((unsigned char*)(val2))+(alu0+1)):((unsigned char)(0u)));
          unsigned char val9 = (alu3?*(((unsigned char*)(val2))+alu0):((unsigned char)(0u)));
          int alu4 = ((Lidx2_0*320)+(Lidx2_1*40)+Lidx3+(Lidx1*25600));
          float cast0 = ((float)(__builtin_bit_cast(__fp16, (unsigned short)(((unsigned short)((((unsigned int)(((unsigned short)(val9))))+((unsigned int)(((unsigned short)((((unsigned int)(((unsigned short)(val8))))<<8u))))))))))));
          __fp16 alu5 = (alu3?((__fp16)((cast0*((float)(__builtin_bit_cast(signed char, (unsigned char)(val4))))))):((__fp16)(0.0f)));
          __fp16 alu6 = (alu3?((__fp16)((cast0*((float)(__builtin_bit_cast(signed char, (unsigned char)(val5))))))):((__fp16)(0.0f)));
          __fp16 alu7 = (alu3?((__fp16)((cast0*((float)(__builtin_bit_cast(signed char, (unsigned char)(val6))))))):((__fp16)(0.0f)));
          __fp16 alu8 = (alu3?((__fp16)((cast0*((float)(__builtin_bit_cast(signed char, (unsigned char)(val7))))))):((__fp16)(0.0f)));
          *(((__fp16*)(val0))+(alu4+10)) = alu6;
          *(((__fp16*)(val0))+(alu4+20)) = alu7;
          *(((__fp16*)(val0))+(alu4+30)) = alu8;
          *(((__fp16*)(val0))+alu4) = alu5;
        }
      }
    }
  }
}
