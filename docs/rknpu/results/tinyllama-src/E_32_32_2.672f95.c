
void E_32_32_2(unsigned char* restrict args_32) {
  int val0 = (*(((int*)(args_32))+6));
  unsigned long val1 = (*(((unsigned long*)(args_32))+0));
  unsigned long val2 = (*(((unsigned long*)(args_32))+1));
  unsigned long val3 = (*(((unsigned long*)(args_32))+2));
  for (int Lidx0 = 0; Lidx0 < 32; Lidx0++) {
    for (int Lidx1_1 = 0; Lidx1_1 < 32; Lidx1_1++) {
      int alu0 = ((Lidx0<<6)+Lidx1_1);
      int alu1 = (alu0+32);
      float val4 = (*(((float*)(val2))+alu1));
      float val5 = (*(((float*)(val2))+alu0));
      int alu2 = ((val0<<6)+Lidx1_1);
      float val6 = (*(((float*)(val3))+(alu2+32)));
      float val7 = (*(((float*)(val3))+alu2));
      *(((float*)(val1))+alu1) = ((val4*val7)+(val5*val6));
      *(((float*)(val1))+alu0) = ((val5*val7)-(val4*val6));
    }
  }
}
