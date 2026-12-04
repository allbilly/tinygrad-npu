
void E_4_32_2_2(unsigned char* restrict args_32) {
  int val0 = (*(((int*)(args_32))+6));
  unsigned long val1 = (*(((unsigned long*)(args_32))+0));
  unsigned long val2 = (*(((unsigned long*)(args_32))+1));
  unsigned long val3 = (*(((unsigned long*)(args_32))+2));
  for (int Lidx1 = 0; Lidx1 < 4; Lidx1++) {
    for (int Lidx2_1 = 0; Lidx2_1 < 32; Lidx2_1++) {
      int alu0 = ((Lidx1<<6)+Lidx2_1);
      float val4 = (*(((float*)(val2))+(alu0+2048)));
      float val5 = (*(((float*)(val2))+(alu0+2080)));
      float val6 = (*(((float*)(val2))+(alu0+2304)));
      float val7 = (*(((float*)(val2))+(alu0+2336)));
      int alu1 = ((val0<<6)+Lidx2_1);
      float val8 = (*(((float*)(val3))+(alu1+32)));
      float val9 = (*(((float*)(val3))+alu1));
      int alu2 = (alu1+(Lidx1<<15));
      *(((__fp16*)(val1))+(alu2+131072)) = ((__fp16)(val6));
      *(((__fp16*)(val1))+(alu2+131104)) = ((__fp16)(val7));
      *(((__fp16*)(val1))+(alu2+32)) = ((__fp16)(((val5*val9)+(val4*val8))));
      *(((__fp16*)(val1))+alu2) = ((__fp16)(((val4*val9)-(val5*val8))));
    }
  }
}
