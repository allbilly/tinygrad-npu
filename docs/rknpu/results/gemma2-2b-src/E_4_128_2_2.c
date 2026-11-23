
void E_4_128_2_2(unsigned char* restrict args_32) {
  int val0 = (*(((int*)(args_32))+6));
  unsigned long val1 = (*(((unsigned long*)(args_32))+0));
  unsigned long val2 = (*(((unsigned long*)(args_32))+1));
  unsigned long val3 = (*(((unsigned long*)(args_32))+2));
  for (int Lidx1 = 0; Lidx1 < 4; Lidx1++) {
    for (int Lidx2_1 = 0; Lidx2_1 < 128; Lidx2_1++) {
      int alu0 = ((Lidx1<<8)+Lidx2_1);
      float val4 = (*(((float*)(val2))+(alu0+2048)));
      float val5 = (*(((float*)(val2))+(alu0+2176)));
      float val6 = (*(((float*)(val2))+(alu0+3072)));
      float val7 = (*(((float*)(val2))+(alu0+3200)));
      int alu1 = ((val0<<8)+Lidx2_1);
      float val8 = (*(((float*)(val3))+(alu1+128)));
      float val9 = (*(((float*)(val3))+alu1));
      int alu2 = (alu1+(Lidx1<<17));
      *(((__fp16*)(val1))+(alu2+128)) = ((__fp16)(((val5*val9)+(val4*val8))));
      *(((__fp16*)(val1))+(alu2+524288)) = ((__fp16)(val6));
      *(((__fp16*)(val1))+(alu2+524416)) = ((__fp16)(val7));
      *(((__fp16*)(val1))+alu2) = ((__fp16)(((val4*val9)-(val5*val8))));
    }
  }
}
