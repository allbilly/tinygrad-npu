
void E_1048576_3(unsigned char* restrict args_8) {
  unsigned long val0 = (*(((unsigned long*)(args_8))+0));
  for (int Lidx0 = 0; Lidx0 < 1048576; Lidx0++) {
    int alu0 = (Lidx0*3);
    *(((__fp16*)(val0))+(alu0+1)) = ((__fp16)(0.0f));
    *(((__fp16*)(val0))+(alu0+2)) = ((__fp16)(0.0f));
    *(((__fp16*)(val0))+alu0) = ((__fp16)(0.0f));
  }
}
