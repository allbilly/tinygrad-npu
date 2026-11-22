typedef float float4 __attribute__((aligned(16),ext_vector_type(4)));
void E_64_16_64_4(float* restrict data0_262144, float* restrict data1_524288, float* restrict data2_1310720, const int toks_) {
  float4 cast0 = (float4){0.0f,0.0f,0.0f,0.0f};
  for (int Lidx0 = 0; Lidx0 < 64; Lidx0++) {
    int alu0 = (Lidx0%toks_);
    _Bool alu1 = (Lidx0<toks_);
    for (int Lidx1_0 = 0; Lidx1_0 < 16; Lidx1_0++) {
      for (int Lidx1_1 = 0; Lidx1_1 < 64; Lidx1_1++) {
        int alu2 = (Lidx1_1<<2);
        int alu3 = ((Lidx1_0<<8)+alu2);
        float4 val0 = (alu1?*((float4*)((data1_524288+(alu3+(alu0<<12))))):cast0);
        float4 val1 = (alu1?*((float4*)((data2_1310720+((Lidx1_0<<9)+alu2+(alu0*10240)+256)))):cast0);
        float alu4 = (val1[0]*-1.4426950216293335f);
        _Bool alu5 = (alu4!=alu4);
        float alu6 = ((alu4!=((float)(-__builtin_inff())))?alu4:0.0f);
        float alu7 = (alu5?0.0f:alu6);
        float alu8 = ((alu4!=((float)(__builtin_inff())))?alu7:0.0f);
        float alu9 = ((alu8<0.0f)?-0.5f:0.5f);
        int cast1 = ((int)((alu8+alu9)));
        float alu10 = (val1[1]*-1.4426950216293335f);
        _Bool alu11 = (alu10!=alu10);
        float alu12 = ((alu10!=((float)(-__builtin_inff())))?alu10:0.0f);
        float alu13 = (alu11?0.0f:alu12);
        float alu14 = ((alu10!=((float)(__builtin_inff())))?alu13:0.0f);
        float alu15 = ((alu14<0.0f)?-0.5f:0.5f);
        int cast2 = ((int)((alu14+alu15)));
        float alu16 = (val1[2]*-1.4426950216293335f);
        _Bool alu17 = (alu16!=alu16);
        float alu18 = ((alu16!=((float)(-__builtin_inff())))?alu16:0.0f);
        float alu19 = (alu17?0.0f:alu18);
        float alu20 = ((alu16!=((float)(__builtin_inff())))?alu19:0.0f);
        float alu21 = ((alu20<0.0f)?-0.5f:0.5f);
        int cast3 = ((int)((alu20+alu21)));
        float alu22 = (val1[3]*-1.4426950216293335f);
        _Bool alu23 = (alu22!=alu22);
        float alu24 = ((alu22!=((float)(-__builtin_inff())))?alu22:0.0f);
        float alu25 = (alu23?0.0f:alu24);
        float alu26 = ((alu22!=((float)(__builtin_inff())))?alu25:0.0f);
        float alu27 = ((alu26<0.0f)?-0.5f:0.5f);
        int cast4 = ((int)((alu26+alu27)));
        int alu28 = (cast1>>1);
        int alu29 = (cast2>>1);
        int alu30 = (cast3>>1);
        int alu31 = (cast4>>1);
        float alu32 = (alu8-((float)(cast1)));
        float alu33 = (((alu4<128.0f)!=1)?((float)(__builtin_inff())):(((((((((((((0.00015359208919107914f*alu32)+0.0013392627006396651f)*alu32)+0.009618384763598442f)*alu32)+0.055503472685813904f)*alu32)+0.24022644758224487f)*alu32)+0.6931471824645996f)*alu32)+1.0f)*__builtin_bit_cast(float, (int)(((alu28+127)<<23)))*__builtin_bit_cast(float, (int)((((cast1-alu28)+127)<<23)))));
        float alu34 = ((alu4<-150.0f)?0.0f:alu33);
        float alu35 = (alu5?((float)(__builtin_nanf(""))):alu34);
        float alu36 = (alu14-((float)(cast2)));
        float alu37 = (((alu10<128.0f)!=1)?((float)(__builtin_inff())):(((((((((((((0.00015359208919107914f*alu36)+0.0013392627006396651f)*alu36)+0.009618384763598442f)*alu36)+0.055503472685813904f)*alu36)+0.24022644758224487f)*alu36)+0.6931471824645996f)*alu36)+1.0f)*__builtin_bit_cast(float, (int)(((alu29+127)<<23)))*__builtin_bit_cast(float, (int)((((cast2-alu29)+127)<<23)))));
        float alu38 = ((alu10<-150.0f)?0.0f:alu37);
        float alu39 = (alu11?((float)(__builtin_nanf(""))):alu38);
        float alu40 = (alu20-((float)(cast3)));
        float alu41 = (((alu16<128.0f)!=1)?((float)(__builtin_inff())):(((((((((((((0.00015359208919107914f*alu40)+0.0013392627006396651f)*alu40)+0.009618384763598442f)*alu40)+0.055503472685813904f)*alu40)+0.24022644758224487f)*alu40)+0.6931471824645996f)*alu40)+1.0f)*__builtin_bit_cast(float, (int)(((alu30+127)<<23)))*__builtin_bit_cast(float, (int)((((cast3-alu30)+127)<<23)))));
        float alu42 = ((alu16<-150.0f)?0.0f:alu41);
        float alu43 = (alu17?((float)(__builtin_nanf(""))):alu42);
        float alu44 = (alu26-((float)(cast4)));
        float alu45 = (((alu22<128.0f)!=1)?((float)(__builtin_inff())):(((((((((((((0.00015359208919107914f*alu44)+0.0013392627006396651f)*alu44)+0.009618384763598442f)*alu44)+0.055503472685813904f)*alu44)+0.24022644758224487f)*alu44)+0.6931471824645996f)*alu44)+1.0f)*__builtin_bit_cast(float, (int)(((alu31+127)<<23)))*__builtin_bit_cast(float, (int)((((cast4-alu31)+127)<<23)))));
        float alu46 = ((alu22<-150.0f)?0.0f:alu45);
        float alu47 = (alu23?((float)(__builtin_nanf(""))):alu46);
        float alu48 = (alu1?(val0[0]/(1.0f+alu35)):0.0f);
        float alu49 = (alu1?(val0[1]/(1.0f+alu39)):0.0f);
        float alu50 = (alu1?(val0[2]/(1.0f+alu43)):0.0f);
        float alu51 = (alu1?(val0[3]/(1.0f+alu47)):0.0f);
        *((float4*)((data0_262144+(alu3+(Lidx0<<12))))) = (float4){alu48,alu49,alu50,alu51};
      }
    }
  }
}
