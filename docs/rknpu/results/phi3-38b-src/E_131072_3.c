
void E_131072_3(unsigned char* restrict args_16) {
  unsigned long val0 = (*(((unsigned long*)(args_16))+0));
  unsigned long val1 = (*(((unsigned long*)(args_16))+1));
  for (int Lidx0 = 0; Lidx0 < 131072; Lidx0++) {
    int alu0 = (Lidx0*3);
    int alu1 = (alu0+1);
    __fp16 val2 = (*(((__fp16*)(val1))+alu1));
    int alu2 = (alu0+2);
    __fp16 val3 = (*(((__fp16*)(val1))+alu2));
    __fp16 val4 = (*(((__fp16*)(val1))+alu0));
    *(((float*)(val0))+alu1) = ((float)(val2));
    *(((float*)(val0))+alu2) = ((float)(val3));
    *(((float*)(val0))+alu0) = ((float)(val4));
  }
}
