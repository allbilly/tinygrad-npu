
void E_6144_3(unsigned char* restrict args_16) {
  unsigned long val0 = (*(((unsigned long*)(args_16))+0));
  unsigned long val1 = (*(((unsigned long*)(args_16))+1));
  for (int Lidx0 = 0; Lidx0 < 6144; Lidx0++) {
    int alu0 = (Lidx0*3);
    float val2 = (*(((float*)(val1))+(alu0+6144)));
    float val3 = (*(((float*)(val1))+(alu0+6145)));
    float val4 = (*(((float*)(val1))+(alu0+6146)));
    *(((float*)(val0))+(alu0+1)) = val3;
    *(((float*)(val0))+(alu0+2)) = val4;
    *(((float*)(val0))+alu0) = val2;
  }
}
