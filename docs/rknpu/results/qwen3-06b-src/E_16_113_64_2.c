
void E_16_113_64_2(unsigned char* restrict args_48) {
  int val0 = (*(((int*)(args_48))+10));
  unsigned long val1 = (*(((unsigned long*)(args_48))+0));
  unsigned long val2 = (*(((unsigned long*)(args_48))+1));
  unsigned long val3 = (*(((unsigned long*)(args_48))+2));
  unsigned long val4 = (*(((unsigned long*)(args_48))+3));
  unsigned long val5 = (*(((unsigned long*)(args_48))+4));
  for (int Lidx0 = 0; Lidx0 < 16; Lidx0++) {
    for (int Lidx1 = 0; Lidx1 < 113; Lidx1++) {
      float val6 = (*(((float*)(val3))+((Lidx0*113)+Lidx1)));
      int alu0 = (Lidx1<<7);
      for (int Lidx2_1 = 0; Lidx2_1 < 64; Lidx2_1++) {
        int alu1 = (Lidx2_1<<2);
        unsigned char val7 = (*(((unsigned char*)(val4))+(alu1+1)));
        unsigned char val8 = (*(((unsigned char*)(val4))+(alu1+2)));
        unsigned char val9 = (*(((unsigned char*)(val4))+(alu1+256)));
        unsigned char val10 = (*(((unsigned char*)(val4))+(alu1+257)));
        unsigned char val11 = (*(((unsigned char*)(val4))+(alu1+258)));
        unsigned char val12 = (*(((unsigned char*)(val4))+(alu1+259)));
        unsigned char val13 = (*(((unsigned char*)(val4))+(alu1+3)));
        unsigned char val14 = (*(((unsigned char*)(val4))+alu1));
        int alu2 = ((Lidx0<<7)+Lidx2_1+(Lidx1<<12));
        float val15 = (*(((float*)(val2))+(alu2+64)));
        float val16 = (*(((float*)(val2))+alu2));
        int alu3 = ((val0<<7)+alu0+Lidx2_1);
        float val17 = (*(((float*)(val5))+(alu3+64)));
        float val18 = (*(((float*)(val5))+alu3));
        int alu4 = (alu0+Lidx2_1+(Lidx0*14464));
        float alu5 = ((val15/val6)*((float)(((__fp16)(__builtin_bit_cast(float, (unsigned int)((((unsigned int)(val9))+(((unsigned int)(val10))<<8u)+(((unsigned int)(val11))<<16u)+(((unsigned int)(val12))<<24u)))))))));
        float alu6 = ((val16/val6)*((float)(((__fp16)(__builtin_bit_cast(float, (unsigned int)((((unsigned int)(val14))+(((unsigned int)(val7))<<8u)+(((unsigned int)(val8))<<16u)+(((unsigned int)(val13))<<24u)))))))));
        *(((float*)(val1))+(alu4+64)) = ((alu5*val18)+(alu6*val17));
        *(((float*)(val1))+alu4) = ((alu6*val18)-(alu5*val17));
      }
    }
  }
}
