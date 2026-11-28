typedef float float4 __attribute__((aligned(4),ext_vector_type(4)));
void E_128_320_4(unsigned char* restrict args_24) {
  unsigned long val0 = (*(((unsigned long*)(args_24))+0));
  unsigned long val1 = (*(((unsigned long*)(args_24))+1));
  unsigned long val2 = (*(((unsigned long*)(args_24))+2));
  for (int Lidx0 = 0; Lidx0 < 128; Lidx0++) {
    float val3 = (*(((float*)(val2))+Lidx0));
    for (int Lidx1 = 0; Lidx1 < 320; Lidx1++) {
      int alu0 = ((Lidx0*1280)+(Lidx1<<2));
      float4 val4 = (*((float4*)((((float*)(val1))+alu0))));
      float alu1 = (val4[0]/val3);
      float alu2 = (alu1+-0.5f);
      float alu3 = __builtin_truncf(alu2);
      float alu4 = (alu1+0.5f);
      float alu5 = __builtin_truncf(alu4);
      float alu6 = (__builtin_truncf(alu1)*0.5f);
      float alu7 = ((alu3<alu2)?(alu3+1.0f):alu3);
      float alu8 = ((alu4<alu5)?(alu5+-1.0f):alu5);
      float alu9 = (((0.0f<alu1)==(__builtin_truncf(alu6)==alu6))?alu7:alu8);
      float alu10 = ((alu9<-127.0f)?-127.0f:alu9);
      float alu11 = (-alu10);
      float alu12 = ((alu11<-127.0f)?-127.0f:alu11);
      float alu13 = (val4[1]/val3);
      float alu14 = (alu13+-0.5f);
      float alu15 = __builtin_truncf(alu14);
      float alu16 = (alu13+0.5f);
      float alu17 = __builtin_truncf(alu16);
      float alu18 = (__builtin_truncf(alu13)*0.5f);
      float alu19 = ((alu15<alu14)?(alu15+1.0f):alu15);
      float alu20 = ((alu16<alu17)?(alu17+-1.0f):alu17);
      float alu21 = (((0.0f<alu13)==(__builtin_truncf(alu18)==alu18))?alu19:alu20);
      float alu22 = ((alu21<-127.0f)?-127.0f:alu21);
      float alu23 = (-alu22);
      float alu24 = ((alu23<-127.0f)?-127.0f:alu23);
      float alu25 = (val4[2]/val3);
      float alu26 = (alu25+-0.5f);
      float alu27 = __builtin_truncf(alu26);
      float alu28 = (alu25+0.5f);
      float alu29 = __builtin_truncf(alu28);
      float alu30 = (__builtin_truncf(alu25)*0.5f);
      float alu31 = ((alu27<alu26)?(alu27+1.0f):alu27);
      float alu32 = ((alu28<alu29)?(alu29+-1.0f):alu29);
      float alu33 = (((0.0f<alu25)==(__builtin_truncf(alu30)==alu30))?alu31:alu32);
      float alu34 = ((alu33<-127.0f)?-127.0f:alu33);
      float alu35 = (-alu34);
      float alu36 = ((alu35<-127.0f)?-127.0f:alu35);
      float alu37 = (val4[3]/val3);
      float alu38 = (alu37+-0.5f);
      float alu39 = __builtin_truncf(alu38);
      float alu40 = (alu37+0.5f);
      float alu41 = __builtin_truncf(alu40);
      float alu42 = (__builtin_truncf(alu37)*0.5f);
      float alu43 = ((alu39<alu38)?(alu39+1.0f):alu39);
      float alu44 = ((alu40<alu41)?(alu41+-1.0f):alu41);
      float alu45 = (((0.0f<alu37)==(__builtin_truncf(alu42)==alu42))?alu43:alu44);
      float alu46 = ((alu45<-127.0f)?-127.0f:alu45);
      float alu47 = (-alu46);
      float alu48 = ((alu47<-127.0f)?-127.0f:alu47);
      *(((signed char*)(val0))+(alu0+1)) = ((signed char)((-alu24)));
      *(((signed char*)(val0))+(alu0+2)) = ((signed char)((-alu36)));
      *(((signed char*)(val0))+(alu0+3)) = ((signed char)((-alu48)));
      *(((signed char*)(val0))+alu0) = ((signed char)((-alu12)));
    }
  }
}
