
void E_8_113_64_2_2(unsigned char* restrict args_48) {
  int val0 = (*(((int*)(args_48))+10));
  unsigned long val1 = (*(((unsigned long*)(args_48))+0));
  unsigned long val2 = (*(((unsigned long*)(args_48))+1));
  unsigned long val3 = (*(((unsigned long*)(args_48))+2));
  unsigned long val4 = (*(((unsigned long*)(args_48))+3));
  unsigned long val5 = (*(((unsigned long*)(args_48))+4));
  for (int Lidx1 = 0; Lidx1 < 8; Lidx1++) {
    for (int Lidx2 = 0; Lidx2 < 113; Lidx2++) {
      float val6 = (*(((float*)(val3))+((Lidx1*113)+Lidx2)));
      int alu0 = ((val0<<7)+(Lidx2<<7));
      for (int Lidx3_1 = 0; Lidx3_1 < 64; Lidx3_1++) {
        int alu1 = (Lidx3_1<<2);
        unsigned char val7 = (*(((unsigned char*)(val4))+(alu1+1)));
        unsigned char val8 = (*(((unsigned char*)(val4))+(alu1+2)));
        unsigned char val9 = (*(((unsigned char*)(val4))+(alu1+256)));
        unsigned char val10 = (*(((unsigned char*)(val4))+(alu1+257)));
        unsigned char val11 = (*(((unsigned char*)(val4))+(alu1+258)));
        unsigned char val12 = (*(((unsigned char*)(val4))+(alu1+259)));
        unsigned char val13 = (*(((unsigned char*)(val4))+(alu1+3)));
        unsigned char val14 = (*(((unsigned char*)(val4))+alu1));
        int alu2 = ((Lidx1<<7)+Lidx3_1+(Lidx2<<12));
        float val15 = (*(((float*)(val2))+(alu2+2048)));
        float val16 = (*(((float*)(val2))+(alu2+2112)));
        float val17 = (*(((float*)(val2))+(alu2+3072)));
        float val18 = (*(((float*)(val2))+(alu2+3136)));
        int alu3 = (alu0+Lidx3_1);
        float val19 = (*(((float*)(val5))+(alu3+64)));
        float val20 = (*(((float*)(val5))+alu3));
        int alu4 = (alu0+(Lidx1<<16)+Lidx3_1);
        int alu5 = ((((val0+Lidx2+(Lidx1<<9)+4096)&8191)<<7)+Lidx3_1);
        float alu6 = ((val15/val6)*((float)(((__fp16)(__builtin_bit_cast(float, (unsigned int)((((unsigned int)(val14))+(((unsigned int)(val7))<<8u)+(((unsigned int)(val8))<<16u)+(((unsigned int)(val13))<<24u)))))))));
        float alu7 = ((val16/val6)*((float)(((__fp16)(__builtin_bit_cast(float, (unsigned int)((((unsigned int)(val9))+(((unsigned int)(val10))<<8u)+(((unsigned int)(val11))<<16u)+(((unsigned int)(val12))<<24u)))))))));
        *(((__fp16*)(val1))+(alu4+64)) = ((__fp16)(((alu7*val20)+(alu6*val19))));
        *(((__fp16*)(val1))+alu4) = ((__fp16)(((alu6*val20)-(alu7*val19))));
        *(((__fp16*)(val1))+(alu5+64)) = ((__fp16)(val18));
        *(((__fp16*)(val1))+alu5) = ((__fp16)(val17));
      }
    }
  }
}
