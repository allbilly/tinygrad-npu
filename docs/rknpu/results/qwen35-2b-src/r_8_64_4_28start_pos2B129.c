typedef __fp16 __fp164 __attribute__((aligned(2),ext_vector_type(4)));
typedef float float4 __attribute__((aligned(4),ext_vector_type(4)));
void r_8_64_4_28start_pos2B129(unsigned char* restrict args_40) {
  float buf0[4];
  int val0 = (*(((int*)(args_40))+8));
  unsigned long val1 = (*(((unsigned long*)(args_40))+0));
  unsigned long val2 = (*(((unsigned long*)(args_40))+1));
  unsigned long val3 = (*(((unsigned long*)(args_40))+2));
  unsigned long val4 = (*(((unsigned long*)(args_40))+3));
  for (int Lidx1_0 = 0; Lidx1_0 < 8; Lidx1_0++) {
    int alu0 = (Lidx1_0<<9);
    for (int Lidx1_1 = 0; Lidx1_1 < 64; Lidx1_1++) {
      int alu1 = (Lidx1_1<<2);
      *(buf0+0) = 0.0f;
      *(buf0+1) = 0.0f;
      *(buf0+2) = 0.0f;
      *(buf0+3) = 0.0f;
      for (int Lidx0 = 0; Lidx0 < (val0+1); Lidx0++) {
        __fp164 val5 = (*((__fp164*)((((__fp16*)(val3))+((Lidx0<<8)+alu1+((Lidx1_0>>2)<<17)+262144)))));
        float val6 = (*(((float*)(val2))+(alu0+Lidx0)));
        *(buf0+0) = ((*(buf0+0))+(val6*((float)(val5[0]))));
        *(buf0+1) = ((*(buf0+1))+(val6*((float)(val5[1]))));
        *(buf0+2) = ((*(buf0+2))+(val6*((float)(val5[2]))));
        *(buf0+3) = ((*(buf0+3))+(val6*((float)(val5[3]))));
      }
      float4 val7 = (*((float4*)((((float*)(val4))+(alu0+alu1+256)))));
      float alu11 = (val7[0]*-1.4426950216293335f);
      _Bool alu12 = (alu11!=alu11);
      float alu13 = ((alu11!=((float)(-__builtin_inff())))?alu11:0.0f);
      float alu14 = (alu12?0.0f:alu13);
      float alu15 = ((alu11!=((float)(__builtin_inff())))?alu14:0.0f);
      float alu16 = ((alu15<0.0f)?-0.5f:0.5f);
      int cast0 = ((int)((alu15+alu16)));
      float alu17 = (val7[1]*-1.4426950216293335f);
      _Bool alu18 = (alu17!=alu17);
      float alu19 = ((alu17!=((float)(-__builtin_inff())))?alu17:0.0f);
      float alu20 = (alu18?0.0f:alu19);
      float alu21 = ((alu17!=((float)(__builtin_inff())))?alu20:0.0f);
      float alu22 = ((alu21<0.0f)?-0.5f:0.5f);
      int cast1 = ((int)((alu21+alu22)));
      float alu23 = (val7[2]*-1.4426950216293335f);
      _Bool alu24 = (alu23!=alu23);
      float alu25 = ((alu23!=((float)(-__builtin_inff())))?alu23:0.0f);
      float alu26 = (alu24?0.0f:alu25);
      float alu27 = ((alu23!=((float)(__builtin_inff())))?alu26:0.0f);
      float alu28 = ((alu27<0.0f)?-0.5f:0.5f);
      int cast2 = ((int)((alu27+alu28)));
      float alu29 = (val7[3]*-1.4426950216293335f);
      _Bool alu30 = (alu29!=alu29);
      float alu31 = ((alu29!=((float)(-__builtin_inff())))?alu29:0.0f);
      float alu32 = (alu30?0.0f:alu31);
      float alu33 = ((alu29!=((float)(__builtin_inff())))?alu32:0.0f);
      float alu34 = ((alu33<0.0f)?-0.5f:0.5f);
      int cast3 = ((int)((alu33+alu34)));
      int alu35 = (cast0>>1);
      int alu36 = (cast1>>1);
      int alu37 = (cast2>>1);
      int alu38 = (cast3>>1);
      float alu39 = (alu15-((float)(cast0)));
      float alu40 = (((alu11<128.0f)==0)?((float)(__builtin_inff())):(((((((((((((0.00015359208919107914f*alu39)+0.0013392627006396651f)*alu39)+0.009618384763598442f)*alu39)+0.055503472685813904f)*alu39)+0.24022644758224487f)*alu39)+0.6931471824645996f)*alu39)+1.0f)*__builtin_bit_cast(float, (int)(((alu35+127)<<23)))*__builtin_bit_cast(float, (int)((((cast0-alu35)+127)<<23)))));
      float alu41 = ((alu11<-150.0f)?0.0f:alu40);
      float alu42 = (alu12?((float)(__builtin_nanf(""))):alu41);
      float alu43 = (alu21-((float)(cast1)));
      float alu44 = (((alu17<128.0f)==0)?((float)(__builtin_inff())):(((((((((((((0.00015359208919107914f*alu43)+0.0013392627006396651f)*alu43)+0.009618384763598442f)*alu43)+0.055503472685813904f)*alu43)+0.24022644758224487f)*alu43)+0.6931471824645996f)*alu43)+1.0f)*__builtin_bit_cast(float, (int)(((alu36+127)<<23)))*__builtin_bit_cast(float, (int)((((cast1-alu36)+127)<<23)))));
      float alu45 = ((alu17<-150.0f)?0.0f:alu44);
      float alu46 = (alu18?((float)(__builtin_nanf(""))):alu45);
      float alu47 = (alu27-((float)(cast2)));
      float alu48 = (((alu23<128.0f)==0)?((float)(__builtin_inff())):(((((((((((((0.00015359208919107914f*alu47)+0.0013392627006396651f)*alu47)+0.009618384763598442f)*alu47)+0.055503472685813904f)*alu47)+0.24022644758224487f)*alu47)+0.6931471824645996f)*alu47)+1.0f)*__builtin_bit_cast(float, (int)(((alu37+127)<<23)))*__builtin_bit_cast(float, (int)((((cast2-alu37)+127)<<23)))));
      float alu49 = ((alu23<-150.0f)?0.0f:alu48);
      float alu50 = (alu24?((float)(__builtin_nanf(""))):alu49);
      float alu51 = (alu33-((float)(cast3)));
      float alu52 = (((alu29<128.0f)==0)?((float)(__builtin_inff())):(((((((((((((0.00015359208919107914f*alu51)+0.0013392627006396651f)*alu51)+0.009618384763598442f)*alu51)+0.055503472685813904f)*alu51)+0.24022644758224487f)*alu51)+0.6931471824645996f)*alu51)+1.0f)*__builtin_bit_cast(float, (int)(((alu38+127)<<23)))*__builtin_bit_cast(float, (int)((((cast3-alu38)+127)<<23)))));
      float alu53 = ((alu29<-150.0f)?0.0f:alu52);
      float alu54 = (alu30?((float)(__builtin_nanf(""))):alu53);
      *((float4*)((((float*)(val1))+((Lidx1_0<<8)+alu1)))) = (float4){((*(buf0+0))/(1.0f+alu42)),((*(buf0+1))/(1.0f+alu46)),((*(buf0+2))/(1.0f+alu50)),((*(buf0+3))/(1.0f+alu54))};
    }
  }
}
