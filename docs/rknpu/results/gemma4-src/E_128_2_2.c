
void E_128_2_2(unsigned char* restrict args_56) {
  int val0 = (*(((int*)(args_56))+12));
  unsigned long val1 = (*(((unsigned long*)(args_56))+0));
  unsigned long val2 = (*(((unsigned long*)(args_56))+1));
  unsigned long val3 = (*(((unsigned long*)(args_56))+2));
  unsigned long val4 = (*(((unsigned long*)(args_56))+3));
  unsigned long val5 = (*(((unsigned long*)(args_56))+4));
  unsigned long val6 = (*(((unsigned long*)(args_56))+5));
  float val7 = (*(((float*)(val3))+0));
  float val8 = (*(((float*)(val6))+0));
  for (int Lidx1_1 = 0; Lidx1_1 < 128; Lidx1_1++) {
    float val9 = (*(((float*)(val2))+(Lidx1_1+2048)));
    float val10 = (*(((float*)(val2))+(Lidx1_1+2176)));
    float val11 = (*(((float*)(val2))+(Lidx1_1+2304)));
    float val12 = (*(((float*)(val2))+(Lidx1_1+2432)));
    float val13 = (*(((float*)(val4))+(Lidx1_1+128)));
    float val14 = (*(((float*)(val4))+Lidx1_1));
    int alu0 = ((val0<<8)+Lidx1_1);
    int alu1 = (alu0+128);
    float val15 = (*(((float*)(val5))+alu1));
    float val16 = (*(((float*)(val5))+alu0));
    float alu2 = ((val9/val7)*val14);
    float alu3 = ((val10/val7)*val13);
    *(((__fp16*)(val1))+alu1) = ((__fp16)(((alu3*val16)+(alu2*val15))));
    *(((__fp16*)(val1))+(alu0+131072)) = ((__fp16)((val11/val8)));
    *(((__fp16*)(val1))+(alu0+131200)) = ((__fp16)((val12/val8)));
    *(((__fp16*)(val1))+alu0) = ((__fp16)(((alu2*val16)-(alu3*val15))));
  }
}
