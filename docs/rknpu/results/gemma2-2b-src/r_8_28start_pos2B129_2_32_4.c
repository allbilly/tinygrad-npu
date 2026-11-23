typedef float float4 __attribute__((aligned(4),ext_vector_type(4)));
void r_8_28start_pos2B129_2_32_4(unsigned char* restrict args_40) {
  float buf0[1];
  int val0 = (*(((int*)(args_40))+8));
  unsigned long val1 = (*(((unsigned long*)(args_40))+0));
  unsigned long val2 = (*(((unsigned long*)(args_40))+1));
  unsigned long val3 = (*(((unsigned long*)(args_40))+2));
  unsigned long val4 = (*(((unsigned long*)(args_40))+3));
  int alu0 = (val0+1);
  int alu1 = (val0<<8);
  for (int Lidx1 = 0; Lidx1 < 8; Lidx1++) {
    for (int Lidx2 = 0; Lidx2 < alu0; Lidx2++) {
      int alu2 = (((alu1+256)*Lidx1)+Lidx2);
      int alu3 = (alu2/alu0);
      int alu4 = (alu2%alu0);
      int alu5 = (alu4<<8);
      int alu6 = (alu4/alu0);
      *(buf0+0) = 0.0f;
      for (int Lidx0_0 = 0; Lidx0_0 < 2; Lidx0_0++) {
        _Bool alu8 = (Lidx0_0<1);
        for (int Lidx0_1 = 0; Lidx0_1 < 32; Lidx0_1++) {
          int alu9 = (Lidx0_1<<2);
          int alu10 = ((Lidx0_0<<7)+alu9+alu3);
          __fp16 val5 = (*(((__fp16*)(val4))+(alu5+((alu10+1)&255)+(((((alu6+(((((((alu3+1)>>2)+Lidx0_1)>>5)+Lidx0_0)>>1)&7))>>1)+alu6)&3)<<17))));
          __fp16 val6 = (*(((__fp16*)(val4))+(alu5+((alu10+2)&255)+(((((alu6+(((((((alu3+2)>>2)+Lidx0_1)>>5)+Lidx0_0)>>1)&7))>>1)+alu6)&3)<<17))));
          __fp16 val7 = (*(((__fp16*)(val4))+(alu5+((alu10+3)&255)+(((((alu6+(((((((alu3+3)>>2)+Lidx0_1)>>5)+Lidx0_0)>>1)&7))>>1)+alu6)&3)<<17))));
          __fp16 val8 = (*(((__fp16*)(val4))+(alu5+(alu10&255)+(((((alu6+((((((alu3>>2)+Lidx0_1)>>5)+Lidx0_0)>>1)&7))>>1)+alu6)&3)<<17))));
          int alu11 = (alu9+(Lidx1<<8));
          float4 val9 = (*((float4*)((((float*)(val2))+(alu11+128)))));
          float4 val10 = (*((float4*)((((float*)(val2))+alu11))));
          int alu12 = (alu1+alu9);
          float4 val11 = (*((float4*)((((float*)(val3))+(alu12+128)))));
          float4 val12 = (*((float4*)((((float*)(val3))+alu12))));
          float alu13 = (alu8?((val10[0]*val12[0])-(val9[0]*val11[0])):((val9[0]*val12[0])+(val10[0]*val11[0])));
          float alu14 = (alu8?((val10[1]*val12[1])-(val9[1]*val11[1])):((val9[1]*val12[1])+(val10[1]*val11[1])));
          float alu15 = (alu8?((val10[2]*val12[2])-(val9[2]*val11[2])):((val9[2]*val12[2])+(val10[2]*val11[2])));
          float alu16 = (alu8?((val10[3]*val12[3])-(val9[3]*val11[3])):((val9[3]*val12[3])+(val10[3]*val11[3])));
          *(buf0+0) = ((*(buf0+0))+(alu13*((float)(val8)))+(alu14*((float)(val5)))+(alu15*((float)(val6)))+(alu16*((float)(val7))));
        }
      }
      float alu20 = ((val0<Lidx2)?((float)(-__builtin_inff())):0.0f);
      *(((float*)(val1))+((Lidx1<<9)+Lidx2)) = (((*(buf0+0))*0.0625f)+alu20);
    }
  }
}
