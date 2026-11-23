
void E_32_128_48_2_2(unsigned char* restrict args_32) {
  int val0 = (*(((int*)(args_32))+6));
  unsigned long val1 = (*(((unsigned long*)(args_32))+0));
  unsigned long val2 = (*(((unsigned long*)(args_32))+1));
  unsigned long val3 = (*(((unsigned long*)(args_32))+2));
  for (int Lidx1 = 0; Lidx1 < 32; Lidx1++) {
    for (int Lidx2 = 0; Lidx2 < 128; Lidx2++) {
      int alu0 = ((val0*96)+(Lidx2*96));
      for (int Lidx3_1 = 0; Lidx3_1 < 48; Lidx3_1++) {
        int alu1 = ((Lidx1*96)+Lidx3_1+(Lidx2*9216));
        float val4 = (*(((float*)(val2))+(alu1+3072)));
        float val5 = (*(((float*)(val2))+(alu1+3120)));
        float val6 = (*(((float*)(val2))+(alu1+6144)));
        float val7 = (*(((float*)(val2))+(alu1+6192)));
        int alu2 = (alu0+Lidx3_1);
        float val8 = (*(((float*)(val3))+(alu2+48)));
        float val9 = (*(((float*)(val3))+alu2));
        int alu3 = (alu0+(Lidx1*49152)+Lidx3_1);
        int alu4 = ((((val0+Lidx2+(Lidx1<<9)+16384)&32767)*96)+Lidx3_1);
        *(((__fp16*)(val1))+(alu3+48)) = ((__fp16)(((val5*val9)+(val4*val8))));
        *(((__fp16*)(val1))+alu3) = ((__fp16)(((val4*val9)-(val5*val8))));
        *(((__fp16*)(val1))+(alu4+48)) = ((__fp16)(val7));
        *(((__fp16*)(val1))+alu4) = ((__fp16)(val6));
      }
    }
  }
}
