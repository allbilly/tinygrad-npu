
void E_128_128_2_2(unsigned char* restrict args_56) {
  int val0 = (*(((int*)(args_56))+12));
  unsigned long val1 = (*(((unsigned long*)(args_56))+0));
  unsigned long val2 = (*(((unsigned long*)(args_56))+1));
  unsigned long val3 = (*(((unsigned long*)(args_56))+2));
  unsigned long val4 = (*(((unsigned long*)(args_56))+3));
  unsigned long val5 = (*(((unsigned long*)(args_56))+4));
  unsigned long val6 = (*(((unsigned long*)(args_56))+5));
  for (int Lidx1 = 0; Lidx1 < 128; Lidx1++) {
    float val7 = (*(((float*)(val3))+Lidx1));
    float val8 = (*(((float*)(val6))+Lidx1));
    int alu0 = (val0+Lidx1);
    for (int Lidx2_1 = 0; Lidx2_1 < 128; Lidx2_1++) {
      int alu1 = ((Lidx1*2560)+Lidx2_1);
      float val9 = (*(((float*)(val2))+(alu1+2048)));
      float val10 = (*(((float*)(val2))+(alu1+2176)));
      float val11 = (*(((float*)(val2))+(alu1+2304)));
      float val12 = (*(((float*)(val2))+(alu1+2432)));
      float val13 = (*(((float*)(val4))+(Lidx2_1+128)));
      float val14 = (*(((float*)(val4))+Lidx2_1));
      int alu2 = (((alu0&511)<<8)+Lidx2_1);
      float val15 = (*(((float*)(val5))+(alu2+128)));
      float val16 = (*(((float*)(val5))+alu2));
      int alu3 = ((val0<<8)+(Lidx1<<8)+Lidx2_1);
      int alu4 = ((((alu0+512)&1023)<<8)+Lidx2_1);
      float alu5 = ((val9/val7)*val14);
      float alu6 = ((val10/val7)*val13);
      *(((__fp16*)(val1))+(alu3+128)) = ((__fp16)(((alu6*val16)+(alu5*val15))));
      *(((__fp16*)(val1))+alu3) = ((__fp16)(((alu5*val16)-(alu6*val15))));
      *(((__fp16*)(val1))+(alu4+128)) = ((__fp16)((val12/val8)));
      *(((__fp16*)(val1))+alu4) = ((__fp16)((val11/val8)));
    }
  }
}
