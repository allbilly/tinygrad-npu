
void E_8192_3(unsigned char* restrict args_16) {
  unsigned long val0 = (*(((unsigned long*)(args_16))+0));
  unsigned long val1 = (*(((unsigned long*)(args_16))+1));
  for (int Lidx0 = 0; Lidx0 < 8192; Lidx0++) {
    int alu0 = (Lidx0*3);
    float val2 = (*(((float*)(val1))+(alu0+1048576)));
    float val3 = (*(((float*)(val1))+(alu0+1048577)));
    float val4 = (*(((float*)(val1))+(alu0+1048578)));
    *(((float*)(val0))+(alu0+1)) = val3;
    *(((float*)(val0))+(alu0+2)) = val4;
    *(((float*)(val0))+alu0) = val2;
  }
}
