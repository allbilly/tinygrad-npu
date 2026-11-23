typedef float float4 __attribute__((aligned(4),ext_vector_type(4)));
void E_113_16_64_4(unsigned char* restrict args_32) {
  unsigned long val0 = (*(((unsigned long*)(args_32))+0));
  unsigned long val1 = (*(((unsigned long*)(args_32))+1));
  unsigned long val2 = (*(((unsigned long*)(args_32))+2));
  unsigned long val3 = (*(((unsigned long*)(args_32))+3));
  float4 cast0 = (float4){0.0f,0.0f,0.0f,0.0f};
  for (int Lidx0 = 0; Lidx0 < 113; Lidx0++) {
    _Bool alu0 = (Lidx0<64);
    for (int Lidx1_0 = 0; Lidx1_0 < 16; Lidx1_0++) {
      for (int Lidx1_1 = 0; Lidx1_1 < 64; Lidx1_1++) {
        int alu1 = (Lidx1_1<<2);
        float4 val4 = (*((float4*)((((float*)(val1))+((Lidx0<<8)+alu1+(Lidx1_0*28928))))));
        int alu2 = ((Lidx1_0<<9)+alu1+(Lidx0*10240));
        float4 val5 = (alu0?*((float4*)((((float*)(val2))+(alu2+256)))):cast0);
        float4 val6 = ((63<Lidx0)?*((float4*)((((float*)(val3))+(alu2+-655104)))):cast0);
        float alu3 = (alu0?val5[0]:val6[0]);
        float alu4 = (alu3*-1.4426950216293335f);
        _Bool alu5 = (alu4!=alu4);
        float alu6 = ((alu4!=((float)(-__builtin_inff())))?alu4:0.0f);
        float alu7 = (alu5?0.0f:alu6);
        float alu8 = ((alu4!=((float)(__builtin_inff())))?alu7:0.0f);
        float alu9 = ((alu8<0.0f)?-0.5f:0.5f);
        int cast1 = ((int)((alu8+alu9)));
        float alu10 = (alu0?val5[1]:val6[1]);
        float alu11 = (alu10*-1.4426950216293335f);
        _Bool alu12 = (alu11!=alu11);
        float alu13 = ((alu11!=((float)(-__builtin_inff())))?alu11:0.0f);
        float alu14 = (alu12?0.0f:alu13);
        float alu15 = ((alu11!=((float)(__builtin_inff())))?alu14:0.0f);
        float alu16 = ((alu15<0.0f)?-0.5f:0.5f);
        int cast2 = ((int)((alu15+alu16)));
        float alu17 = (alu0?val5[2]:val6[2]);
        float alu18 = (alu17*-1.4426950216293335f);
        _Bool alu19 = (alu18!=alu18);
        float alu20 = ((alu18!=((float)(-__builtin_inff())))?alu18:0.0f);
        float alu21 = (alu19?0.0f:alu20);
        float alu22 = ((alu18!=((float)(__builtin_inff())))?alu21:0.0f);
        float alu23 = ((alu22<0.0f)?-0.5f:0.5f);
        int cast3 = ((int)((alu22+alu23)));
        float alu24 = (alu0?val5[3]:val6[3]);
        float alu25 = (alu24*-1.4426950216293335f);
        _Bool alu26 = (alu25!=alu25);
        float alu27 = ((alu25!=((float)(-__builtin_inff())))?alu25:0.0f);
        float alu28 = (alu26?0.0f:alu27);
        float alu29 = ((alu25!=((float)(__builtin_inff())))?alu28:0.0f);
        float alu30 = ((alu29<0.0f)?-0.5f:0.5f);
        int cast4 = ((int)((alu29+alu30)));
        int alu31 = (cast1>>1);
        int alu32 = (cast2>>1);
        int alu33 = (cast3>>1);
        int alu34 = (cast4>>1);
        float alu35 = (alu8-((float)(cast1)));
        float alu36 = (((alu4<128.0f)==0)?((float)(__builtin_inff())):(((((((((((((0.00015359208919107914f*alu35)+0.0013392627006396651f)*alu35)+0.009618384763598442f)*alu35)+0.055503472685813904f)*alu35)+0.24022644758224487f)*alu35)+0.6931471824645996f)*alu35)+1.0f)*__builtin_bit_cast(float, (int)(((alu31+127)<<23)))*__builtin_bit_cast(float, (int)((((cast1-alu31)+127)<<23)))));
        float alu37 = ((alu4<-150.0f)?0.0f:alu36);
        float alu38 = (alu5?((float)(__builtin_nanf(""))):alu37);
        float alu39 = (alu15-((float)(cast2)));
        float alu40 = (((alu11<128.0f)==0)?((float)(__builtin_inff())):(((((((((((((0.00015359208919107914f*alu39)+0.0013392627006396651f)*alu39)+0.009618384763598442f)*alu39)+0.055503472685813904f)*alu39)+0.24022644758224487f)*alu39)+0.6931471824645996f)*alu39)+1.0f)*__builtin_bit_cast(float, (int)(((alu32+127)<<23)))*__builtin_bit_cast(float, (int)((((cast2-alu32)+127)<<23)))));
        float alu41 = ((alu11<-150.0f)?0.0f:alu40);
        float alu42 = (alu12?((float)(__builtin_nanf(""))):alu41);
        float alu43 = (alu22-((float)(cast3)));
        float alu44 = (((alu18<128.0f)==0)?((float)(__builtin_inff())):(((((((((((((0.00015359208919107914f*alu43)+0.0013392627006396651f)*alu43)+0.009618384763598442f)*alu43)+0.055503472685813904f)*alu43)+0.24022644758224487f)*alu43)+0.6931471824645996f)*alu43)+1.0f)*__builtin_bit_cast(float, (int)(((alu33+127)<<23)))*__builtin_bit_cast(float, (int)((((cast3-alu33)+127)<<23)))));
        float alu45 = ((alu18<-150.0f)?0.0f:alu44);
        float alu46 = (alu19?((float)(__builtin_nanf(""))):alu45);
        float alu47 = (alu29-((float)(cast4)));
        float alu48 = (((alu25<128.0f)==0)?((float)(__builtin_inff())):(((((((((((((0.00015359208919107914f*alu47)+0.0013392627006396651f)*alu47)+0.009618384763598442f)*alu47)+0.055503472685813904f)*alu47)+0.24022644758224487f)*alu47)+0.6931471824645996f)*alu47)+1.0f)*__builtin_bit_cast(float, (int)(((alu34+127)<<23)))*__builtin_bit_cast(float, (int)((((cast4-alu34)+127)<<23)))));
        float alu49 = ((alu25<-150.0f)?0.0f:alu48);
        float alu50 = (alu26?((float)(__builtin_nanf(""))):alu49);
        *((float4*)((((float*)(val0))+((Lidx1_0<<8)+alu1+(Lidx0<<12))))) = (float4){(val4[0]/(1.0f+alu38)),(val4[1]/(1.0f+alu42)),(val4[2]/(1.0f+alu46)),(val4[3]/(1.0f+alu50))};
      }
    }
  }
}
