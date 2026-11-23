
void E_4_128_128_2_2(unsigned char* restrict args_32) {
  int val0 = (*(((int*)(args_32))+6));
  unsigned long val1 = (*(((unsigned long*)(args_32))+0));
  unsigned long val2 = (*(((unsigned long*)(args_32))+1));
  unsigned long val3 = (*(((unsigned long*)(args_32))+2));
  for (int Lidx1 = 0; Lidx1 < 4; Lidx1++) {
    for (int Lidx2 = 0; Lidx2 < 128; Lidx2++) {
      int alu0 = ((val0<<8)+(Lidx2<<8));
      for (int Lidx3_1 = 0; Lidx3_1 < 128; Lidx3_1++) {
        int alu1 = ((Lidx1<<8)+Lidx3_1+(Lidx2<<12));
        float val4 = (*(((float*)(val2))+(alu1+2048)));
        float val5 = (*(((float*)(val2))+(alu1+2176)));
        float val6 = (*(((float*)(val2))+(alu1+3072)));
        float val7 = (*(((float*)(val2))+(alu1+3200)));
        int alu2 = (alu0+Lidx3_1);
        float val8 = (*(((float*)(val3))+(alu2+128)));
        float val9 = (*(((float*)(val3))+alu2));
        int alu3 = (alu0+(Lidx1<<17)+Lidx3_1);
        int alu4 = ((((val0+Lidx2+(Lidx1<<9)+2048)&4095)<<8)+Lidx3_1);
        *(((__fp16*)(val1))+(alu3+128)) = ((__fp16)(((val5*val9)+(val4*val8))));
        *(((__fp16*)(val1))+alu3) = ((__fp16)(((val4*val9)-(val5*val8))));
        *(((__fp16*)(val1))+(alu4+128)) = ((__fp16)(val7));
        *(((__fp16*)(val1))+alu4) = ((__fp16)(val6));
      }
    }
  }
}
