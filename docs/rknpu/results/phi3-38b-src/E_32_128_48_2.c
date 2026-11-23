
void E_32_128_48_2(unsigned char* restrict args_32) {
  int val0 = (*(((int*)(args_32))+6));
  unsigned long val1 = (*(((unsigned long*)(args_32))+0));
  unsigned long val2 = (*(((unsigned long*)(args_32))+1));
  unsigned long val3 = (*(((unsigned long*)(args_32))+2));
  for (int Lidx0 = 0; Lidx0 < 32; Lidx0++) {
    for (int Lidx1 = 0; Lidx1 < 128; Lidx1++) {
      int alu0 = (Lidx1*96);
      for (int Lidx2_1 = 0; Lidx2_1 < 48; Lidx2_1++) {
        int alu1 = ((Lidx0*96)+Lidx2_1+(Lidx1*9216));
        float val4 = (*(((float*)(val2))+(alu1+48)));
        float val5 = (*(((float*)(val2))+alu1));
        int alu2 = ((val0*96)+alu0+Lidx2_1);
        float val6 = (*(((float*)(val3))+(alu2+48)));
        float val7 = (*(((float*)(val3))+alu2));
        int alu3 = (alu0+Lidx2_1+(Lidx0*12288));
        *(((float*)(val1))+(alu3+48)) = ((val4*val7)+(val5*val6));
        *(((float*)(val1))+alu3) = ((val5*val7)-(val4*val6));
      }
    }
  }
}
