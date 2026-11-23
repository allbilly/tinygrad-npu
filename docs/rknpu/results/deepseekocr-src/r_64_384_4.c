typedef __fp16 __fp164 __attribute__((aligned(2),ext_vector_type(4)));
void r_64_384_4(unsigned char* restrict args_16) {
  float buf0[1];
  unsigned long val0 = (*(((unsigned long*)(args_16))+0));
  unsigned long val1 = (*(((unsigned long*)(args_16))+1));
  for (int Lidx1 = 0; Lidx1 < 64; Lidx1++) {
    *(buf0+0) = ((float)(-__builtin_inff()));
    for (int Lidx0 = 0; Lidx0 < 384; Lidx0++) {
      __fp164 val2 = ((Lidx0<320)?*((__fp164*)((((__fp16*)(val1))+((Lidx0<<2)+(Lidx1*1280))))):(__fp164){((__fp16)(0.0f)),((__fp16)(0.0f)),((__fp16)(0.0f)),((__fp16)(0.0f))});
      float val3 = (*(buf0+0));
      float cast0 = ((float)(val2[0]));
      float cast1 = ((float)(val2[1]));
      float cast2 = ((float)(val2[2]));
      float cast3 = ((float)(val2[3]));
      float alu1 = ((cast0<0.0f)?-1.0f:1.0f);
      float alu2 = ((cast0==0.0f)?0.0f:alu1);
      float alu3 = (cast0*alu2);
      float alu4 = ((cast1<0.0f)?-1.0f:1.0f);
      float alu5 = ((cast1==0.0f)?0.0f:alu4);
      float alu6 = (cast1*alu5);
      float alu7 = ((cast2<0.0f)?-1.0f:1.0f);
      float alu8 = ((cast2==0.0f)?0.0f:alu7);
      float alu9 = (cast2*alu8);
      float alu10 = ((cast3<0.0f)?-1.0f:1.0f);
      float alu11 = ((cast3==0.0f)?0.0f:alu10);
      float alu12 = (cast3*alu11);
      float alu13 = ((alu3<alu6)?alu6:alu3);
      float alu14 = ((alu13<alu9)?alu9:alu13);
      float alu15 = ((alu14<alu12)?alu12:alu14);
      float alu16 = ((val3<alu15)?alu15:val3);
      *(buf0+0) = alu16;
    }
    float alu19 = ((*(buf0+0))*0.007874015718698502f);
    float alu20 = ((alu19<9.99999993922529e-09f)?9.99999993922529e-09f:alu19);
    *(((float*)(val0))+Lidx1) = alu20;
  }
}
