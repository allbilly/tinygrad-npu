typedef __fp16 __fp164 __attribute__((aligned(2),ext_vector_type(4)));
void E_762_48_32_8_4(unsigned char* restrict args_24) {
  unsigned long val0 = (*(((unsigned long*)(args_24))+0));
  unsigned long val1 = (*(((unsigned long*)(args_24))+1));
  unsigned long val2 = (*(((unsigned long*)(args_24))+2));
  for (int Lidx0 = 0; Lidx0 < 762; Lidx0++) {
    for (int Lidx1 = 0; Lidx1 < 48; Lidx1++) {
      for (int Lidx2 = 0; Lidx2 < 32; Lidx2++) {
        float val3 = (*(((float*)(val2))+((Lidx0<<5)+Lidx2)));
        for (int Lidx3 = 0; Lidx3 < 8; Lidx3++) {
          int alu0 = (Lidx3<<2);
          __fp164 val4 = ((Lidx1<40)?*((__fp164*)((((__fp16*)(val1))+((Lidx0*40960)+(Lidx2*1280)+((Lidx1<<5)+alu0))))):(__fp164){((__fp16)(0.0f)),((__fp16)(0.0f)),((__fp16)(0.0f)),((__fp16)(0.0f))});
          int alu1 = ((Lidx2<<5)+alu0+(Lidx1<<10)+(Lidx0*49152));
          float alu2 = (((float)(val4[0]))/val3);
          float alu3 = (alu2+-0.5f);
          float alu4 = __builtin_truncf(alu3);
          float alu5 = (alu2+0.5f);
          float alu6 = __builtin_truncf(alu5);
          float alu7 = (__builtin_truncf(alu2)*0.5f);
          float alu8 = ((alu4<alu3)?(alu4+1.0f):alu4);
          float alu9 = ((alu5<alu6)?(alu6+-1.0f):alu6);
          float alu10 = (((0.0f<alu2)==(__builtin_truncf(alu7)==alu7))?alu8:alu9);
          float alu11 = ((alu10<-127.0f)?-127.0f:alu10);
          float alu12 = (-alu11);
          float alu13 = ((alu12<-127.0f)?-127.0f:alu12);
          float alu14 = (((float)(val4[1]))/val3);
          float alu15 = (alu14+-0.5f);
          float alu16 = __builtin_truncf(alu15);
          float alu17 = (alu14+0.5f);
          float alu18 = __builtin_truncf(alu17);
          float alu19 = (__builtin_truncf(alu14)*0.5f);
          float alu20 = ((alu16<alu15)?(alu16+1.0f):alu16);
          float alu21 = ((alu17<alu18)?(alu18+-1.0f):alu18);
          float alu22 = (((0.0f<alu14)==(__builtin_truncf(alu19)==alu19))?alu20:alu21);
          float alu23 = ((alu22<-127.0f)?-127.0f:alu22);
          float alu24 = (-alu23);
          float alu25 = ((alu24<-127.0f)?-127.0f:alu24);
          float alu26 = (((float)(val4[2]))/val3);
          float alu27 = (alu26+-0.5f);
          float alu28 = __builtin_truncf(alu27);
          float alu29 = (alu26+0.5f);
          float alu30 = __builtin_truncf(alu29);
          float alu31 = (__builtin_truncf(alu26)*0.5f);
          float alu32 = ((alu28<alu27)?(alu28+1.0f):alu28);
          float alu33 = ((alu29<alu30)?(alu30+-1.0f):alu30);
          float alu34 = (((0.0f<alu26)==(__builtin_truncf(alu31)==alu31))?alu32:alu33);
          float alu35 = ((alu34<-127.0f)?-127.0f:alu34);
          float alu36 = (-alu35);
          float alu37 = ((alu36<-127.0f)?-127.0f:alu36);
          float alu38 = (((float)(val4[3]))/val3);
          float alu39 = (alu38+-0.5f);
          float alu40 = __builtin_truncf(alu39);
          float alu41 = (alu38+0.5f);
          float alu42 = __builtin_truncf(alu41);
          float alu43 = (__builtin_truncf(alu38)*0.5f);
          float alu44 = ((alu40<alu39)?(alu40+1.0f):alu40);
          float alu45 = ((alu41<alu42)?(alu42+-1.0f):alu42);
          float alu46 = (((0.0f<alu38)==(__builtin_truncf(alu43)==alu43))?alu44:alu45);
          float alu47 = ((alu46<-127.0f)?-127.0f:alu46);
          float alu48 = (-alu47);
          float alu49 = ((alu48<-127.0f)?-127.0f:alu48);
          *(((signed char*)(val0))+(alu1+1)) = ((signed char)((-alu25)));
          *(((signed char*)(val0))+(alu1+2)) = ((signed char)((-alu37)));
          *(((signed char*)(val0))+(alu1+3)) = ((signed char)((-alu49)));
          *(((signed char*)(val0))+alu1) = ((signed char)((-alu13)));
        }
      }
    }
  }
}
