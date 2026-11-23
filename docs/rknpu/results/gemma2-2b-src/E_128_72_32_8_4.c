typedef __fp16 __fp164 __attribute__((aligned(2),ext_vector_type(4)));
void E_128_72_32_8_4(unsigned char* restrict args_24) {
  unsigned long val0 = (*(((unsigned long*)(args_24))+0));
  unsigned long val1 = (*(((unsigned long*)(args_24))+1));
  unsigned long val2 = (*(((unsigned long*)(args_24))+2));
  for (int Lidx0 = 0; Lidx0 < 128; Lidx0++) {
    int alu0 = (Lidx0*73728);
    for (int Lidx1 = 0; Lidx1 < 72; Lidx1++) {
      for (int Lidx2 = 0; Lidx2 < 32; Lidx2++) {
        float val3 = (*(((float*)(val2))+((Lidx0<<5)+Lidx2)));
        for (int Lidx3 = 0; Lidx3 < 8; Lidx3++) {
          int alu1 = (Lidx3<<2);
          __fp164 val4 = (*((__fp164*)((((__fp16*)(val1))+(alu0+(Lidx2*2304)+((Lidx1<<5)+alu1))))));
          int alu2 = ((Lidx2<<5)+alu1+(Lidx1<<10)+alu0);
          float alu3 = (((float)(val4[0]))/val3);
          float alu4 = (alu3+-0.5f);
          float alu5 = __builtin_truncf(alu4);
          float alu6 = (alu3+0.5f);
          float alu7 = __builtin_truncf(alu6);
          float alu8 = (__builtin_truncf(alu3)*0.5f);
          float alu9 = ((alu5<alu4)?(alu5+1.0f):alu5);
          float alu10 = ((alu6<alu7)?(alu7+-1.0f):alu7);
          float alu11 = (((0.0f<alu3)==(__builtin_truncf(alu8)==alu8))?alu9:alu10);
          float alu12 = ((alu11<-127.0f)?-127.0f:alu11);
          float alu13 = (-alu12);
          float alu14 = ((alu13<-127.0f)?-127.0f:alu13);
          float alu15 = (((float)(val4[1]))/val3);
          float alu16 = (alu15+-0.5f);
          float alu17 = __builtin_truncf(alu16);
          float alu18 = (alu15+0.5f);
          float alu19 = __builtin_truncf(alu18);
          float alu20 = (__builtin_truncf(alu15)*0.5f);
          float alu21 = ((alu17<alu16)?(alu17+1.0f):alu17);
          float alu22 = ((alu18<alu19)?(alu19+-1.0f):alu19);
          float alu23 = (((0.0f<alu15)==(__builtin_truncf(alu20)==alu20))?alu21:alu22);
          float alu24 = ((alu23<-127.0f)?-127.0f:alu23);
          float alu25 = (-alu24);
          float alu26 = ((alu25<-127.0f)?-127.0f:alu25);
          float alu27 = (((float)(val4[2]))/val3);
          float alu28 = (alu27+-0.5f);
          float alu29 = __builtin_truncf(alu28);
          float alu30 = (alu27+0.5f);
          float alu31 = __builtin_truncf(alu30);
          float alu32 = (__builtin_truncf(alu27)*0.5f);
          float alu33 = ((alu29<alu28)?(alu29+1.0f):alu29);
          float alu34 = ((alu30<alu31)?(alu31+-1.0f):alu31);
          float alu35 = (((0.0f<alu27)==(__builtin_truncf(alu32)==alu32))?alu33:alu34);
          float alu36 = ((alu35<-127.0f)?-127.0f:alu35);
          float alu37 = (-alu36);
          float alu38 = ((alu37<-127.0f)?-127.0f:alu37);
          float alu39 = (((float)(val4[3]))/val3);
          float alu40 = (alu39+-0.5f);
          float alu41 = __builtin_truncf(alu40);
          float alu42 = (alu39+0.5f);
          float alu43 = __builtin_truncf(alu42);
          float alu44 = (__builtin_truncf(alu39)*0.5f);
          float alu45 = ((alu41<alu40)?(alu41+1.0f):alu41);
          float alu46 = ((alu42<alu43)?(alu43+-1.0f):alu43);
          float alu47 = (((0.0f<alu39)==(__builtin_truncf(alu44)==alu44))?alu45:alu46);
          float alu48 = ((alu47<-127.0f)?-127.0f:alu47);
          float alu49 = (-alu48);
          float alu50 = ((alu49<-127.0f)?-127.0f:alu49);
          *(((signed char*)(val0))+(alu2+1)) = ((signed char)((-alu26)));
          *(((signed char*)(val0))+(alu2+2)) = ((signed char)((-alu38)));
          *(((signed char*)(val0))+(alu2+3)) = ((signed char)((-alu50)));
          *(((signed char*)(val0))+alu2) = ((signed char)((-alu14)));
        }
      }
    }
  }
}
