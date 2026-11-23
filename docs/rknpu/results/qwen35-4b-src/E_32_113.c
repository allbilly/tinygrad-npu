
void E_32_113(unsigned char* restrict args_16) {
  unsigned long val0 = (*(((unsigned long*)(args_16))+0));
  unsigned long val1 = (*(((unsigned long*)(args_16))+1));
  for (int Lidx0 = 0; Lidx0 < 32; Lidx0++) {
    for (int Lidx1 = 0; Lidx1 < 113; Lidx1++) {
      float val2 = (*(((float*)(val1))+((Lidx1*12352)+Lidx0+12288)));
      float alu0 = (val2*-1.4426950216293335f);
      _Bool alu1 = (alu0!=alu0);
      float alu2 = ((alu0!=((float)(-__builtin_inff())))?alu0:0.0f);
      float alu3 = (alu1?0.0f:alu2);
      float alu4 = ((alu0!=((float)(__builtin_inff())))?alu3:0.0f);
      float alu5 = ((alu4<0.0f)?-0.5f:0.5f);
      int cast0 = ((int)((alu4+alu5)));
      int alu6 = (cast0>>1);
      float alu7 = (alu4-((float)(cast0)));
      float alu8 = (((alu0<128.0f)==0)?((float)(__builtin_inff())):(((((((((((((0.00015359208919107914f*alu7)+0.0013392627006396651f)*alu7)+0.009618384763598442f)*alu7)+0.055503472685813904f)*alu7)+0.24022644758224487f)*alu7)+0.6931471824645996f)*alu7)+1.0f)*__builtin_bit_cast(float, (int)(((alu6+127)<<23)))*__builtin_bit_cast(float, (int)((((cast0-alu6)+127)<<23)))));
      float alu9 = ((alu0<-150.0f)?0.0f:alu8);
      float alu10 = (alu1?((float)(__builtin_nanf(""))):alu9);
      *(((float*)(val0))+((Lidx0*113)+Lidx1)) = (1.0f/(1.0f+alu10));
    }
  }
}
