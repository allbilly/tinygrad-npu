
void E_10_113_64_2_2(unsigned char* restrict args_32) {
  int val0 = (*(((int*)(args_32))+6));
  unsigned long val1 = (*(((unsigned long*)(args_32))+0));
  unsigned long val2 = (*(((unsigned long*)(args_32))+1));
  unsigned long val3 = (*(((unsigned long*)(args_32))+2));
  for (int Lidx1 = 0; Lidx1 < 10; Lidx1++) {
    for (int Lidx2 = 0; Lidx2 < 113; Lidx2++) {
      int alu0 = ((val0<<7)+(Lidx2<<7));
      for (int Lidx3_1 = 0; Lidx3_1 < 64; Lidx3_1++) {
        int alu1 = ((Lidx1<<7)+Lidx3_1+(Lidx2*3840));
        float val4 = (*(((float*)(val2))+(alu1+1280)));
        float val5 = (*(((float*)(val2))+(alu1+1344)));
        float val6 = (*(((float*)(val2))+(alu1+2560)));
        float val7 = (*(((float*)(val2))+(alu1+2624)));
        int alu2 = (alu0+Lidx3_1);
        float val8 = (*(((float*)(val3))+(alu2+64)));
        float val9 = (*(((float*)(val3))+alu2));
        int alu3 = (alu0+(Lidx1<<16)+Lidx3_1);
        int alu4 = ((((val0+Lidx2+(Lidx1<<9)+5120)%10240)<<7)+Lidx3_1);
        *(((__fp16*)(val1))+(alu3+64)) = ((__fp16)(((val5*val9)+(val4*val8))));
        *(((__fp16*)(val1))+alu3) = ((__fp16)(((val4*val9)-(val5*val8))));
        *(((__fp16*)(val1))+(alu4+64)) = ((__fp16)(val7));
        *(((__fp16*)(val1))+alu4) = ((__fp16)(val6));
      }
    }
  }
}
