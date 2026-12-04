
void E_8_128_256_2(unsigned char* restrict args_48) {
  int val0 = (*(((int*)(args_48))+10));
  unsigned long val1 = (*(((unsigned long*)(args_48))+0));
  unsigned long val2 = (*(((unsigned long*)(args_48))+1));
  unsigned long val3 = (*(((unsigned long*)(args_48))+2));
  unsigned long val4 = (*(((unsigned long*)(args_48))+3));
  unsigned long val5 = (*(((unsigned long*)(args_48))+4));
  for (int Lidx0 = 0; Lidx0 < 8; Lidx0++) {
    for (int Lidx1 = 0; Lidx1 < 128; Lidx1++) {
      float val6 = (*(((float*)(val3))+((Lidx0<<7)+Lidx1)));
      for (int Lidx2_1 = 0; Lidx2_1 < 256; Lidx2_1++) {
        int alu0 = ((Lidx0<<9)+Lidx2_1+(Lidx1*5120));
        float val7 = (*(((float*)(val2))+(alu0+256)));
        float val8 = (*(((float*)(val2))+alu0));
        float val9 = (*(((float*)(val4))+(Lidx2_1+256)));
        float val10 = (*(((float*)(val4))+Lidx2_1));
        int alu1 = ((((val0+Lidx1)&511)<<9)+Lidx2_1);
        float val11 = (*(((float*)(val5))+(alu1+256)));
        float val12 = (*(((float*)(val5))+alu1));
        int alu2 = ((Lidx1<<9)+Lidx2_1+(Lidx0<<16));
        float alu3 = ((val7/val6)*val9);
        float alu4 = ((val8/val6)*val10);
        *(((float*)(val1))+(alu2+256)) = (((alu3*val12)+(alu4*val11))*22.627416610717773f);
        *(((float*)(val1))+alu2) = (((alu4*val12)-(alu3*val11))*22.627416610717773f);
      }
    }
  }
}
