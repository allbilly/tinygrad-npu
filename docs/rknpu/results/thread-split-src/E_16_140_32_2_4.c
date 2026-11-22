
void E_16_140_32_2_4(unsigned char* restrict args_32) {
  int val0 = (*(((int*)(args_32))+6));
  unsigned long val1 = (*(((unsigned long*)(args_32))+0));
  unsigned long val2 = (*(((unsigned long*)(args_32))+1));
  unsigned long val3 = (*(((unsigned long*)(args_32))+2));
  for (int Lidx0 = 0; Lidx0 < 16; Lidx0++) {
    for (int Lidx1 = 0; Lidx1 < 140; Lidx1++) {
      for (int Lidx2_1 = 0; Lidx2_1 < 32; Lidx2_1++) {
        int alu0 = ((Lidx1<<8)+Lidx2_1+(Lidx0*35840));
        int alu1 = (alu0+128);
        float val4 = (*(((float*)(val2))+alu1));
        int alu2 = (alu0+160);
        float val5 = (*(((float*)(val2))+alu2));
        int alu3 = (alu0+192);
        float val6 = (*(((float*)(val2))+alu3));
        int alu4 = (alu0+224);
        float val7 = (*(((float*)(val2))+alu4));
        int alu5 = (alu0+32);
        float val8 = (*(((float*)(val2))+alu5));
        int alu6 = (alu0+64);
        float val9 = (*(((float*)(val2))+alu6));
        int alu7 = (alu0+96);
        float val10 = (*(((float*)(val2))+alu7));
        float val11 = (*(((float*)(val2))+alu0));
        int alu8 = ((val0<<6)+(Lidx1<<6)+Lidx2_1);
        float val12 = (*(((float*)(val3))+(alu8+32)));
        float val13 = (*(((float*)(val3))+alu8));
        *(((float*)(val1))+alu1) = val4;
        *(((float*)(val1))+alu2) = val5;
        *(((float*)(val1))+alu3) = val6;
        *(((float*)(val1))+alu4) = val7;
        *(((float*)(val1))+alu5) = ((val8*val13)+(val11*val12));
        *(((float*)(val1))+alu6) = val9;
        *(((float*)(val1))+alu7) = val10;
        *(((float*)(val1))+alu0) = ((val11*val13)-(val8*val12));
      }
    }
  }
}
