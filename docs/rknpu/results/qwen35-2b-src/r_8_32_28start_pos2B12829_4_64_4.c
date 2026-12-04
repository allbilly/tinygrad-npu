typedef float float4 __attribute__((aligned(4),ext_vector_type(4)));
void r_8_32_28start_pos2B12829_4_64_4(unsigned char* restrict args_32) {
  float buf0[4];
  int val0 = (*(((int*)(args_32))+6));
  unsigned long val1 = (*(((unsigned long*)(args_32))+0));
  unsigned long val2 = (*(((unsigned long*)(args_32))+1));
  unsigned long val3 = (*(((unsigned long*)(args_32))+2));
  int alu0 = (val0+128);
  for (int Lidx1 = 0; Lidx1 < 8; Lidx1++) {
    for (int Lidx2 = 0; Lidx2 < 32; Lidx2++) {
      int alu1 = (Lidx2<<2);
      int alu2 = (alu1+val0);
      for (int Lidx3 = 0; Lidx3 < alu0; Lidx3++) {
        int alu3 = ((((val0<<8)+32768)*Lidx1)+Lidx3);
        int alu4 = (alu3/alu0);
        int alu5 = (alu3%alu0);
        int alu6 = (alu5<<8);
        int alu7 = (alu5/alu0);
        *(buf0+0) = 0.0f;
        *(buf0+1) = 0.0f;
        *(buf0+2) = 0.0f;
        *(buf0+3) = 0.0f;
        for (int Lidx0 = 0; Lidx0 < 64; Lidx0++) {
          int alu12 = (Lidx0<<2);
          int alu13 = (alu12+alu4);
          __fp16 val4 = (*(((__fp16*)(val3))+(alu6+(((((alu7+(((((alu4+1)>>2)+Lidx0)>>6)&7))>>2)+alu7)&1)<<17)+((alu13+1)&255))));
          __fp16 val5 = (*(((__fp16*)(val3))+(alu6+(((((alu7+(((((alu4+2)>>2)+Lidx0)>>6)&7))>>2)+alu7)&1)<<17)+((alu13+2)&255))));
          __fp16 val6 = (*(((__fp16*)(val3))+(alu6+(((((alu7+(((((alu4+3)>>2)+Lidx0)>>6)&7))>>2)+alu7)&1)<<17)+((alu13+3)&255))));
          __fp16 val7 = (*(((__fp16*)(val3))+(alu6+(((((alu7+((((alu4>>2)+Lidx0)>>6)&7))>>2)+alu7)&1)<<17)+(alu13&255))));
          int alu14 = (alu12+(Lidx2<<10)+(Lidx1<<15));
          float4 val8 = (*((float4*)((((float*)(val2))+(alu14+256)))));
          float4 val9 = (*((float4*)((((float*)(val2))+(alu14+512)))));
          float4 val10 = (*((float4*)((((float*)(val2))+(alu14+768)))));
          float4 val11 = (*((float4*)((((float*)(val2))+alu14))));
          float cast0 = ((float)(val4));
          float cast1 = ((float)(val5));
          float cast2 = ((float)(val6));
          float cast3 = ((float)(val7));
          *(buf0+0) = ((*(buf0+0))+(val11[0]*cast3)+(val11[1]*cast0)+(val11[2]*cast1)+(val11[3]*cast2));
          *(buf0+1) = ((*(buf0+1))+(val8[0]*cast3)+(val8[1]*cast0)+(val8[2]*cast1)+(val8[3]*cast2));
          *(buf0+2) = ((*(buf0+2))+(val9[0]*cast3)+(val9[1]*cast0)+(val9[2]*cast1)+(val9[3]*cast2));
          *(buf0+3) = ((*(buf0+3))+(val10[0]*cast3)+(val10[1]*cast0)+(val10[2]*cast1)+(val10[3]*cast2));
        }
        int alu20 = ((Lidx2*2556)+Lidx3+(Lidx1*81792));
        float alu21 = (((val0+alu1)<Lidx3)?((float)(-__builtin_inff())):0.0f);
        float alu22 = (((alu2+1)<Lidx3)?((float)(-__builtin_inff())):0.0f);
        float alu23 = (((alu2+2)<Lidx3)?((float)(-__builtin_inff())):0.0f);
        float alu24 = (((alu2+3)<Lidx3)?((float)(-__builtin_inff())):0.0f);
        *(((float*)(val1))+(alu20+1278)) = (((*(buf0+2))*0.0625f)+alu23);
        *(((float*)(val1))+(alu20+1917)) = (((*(buf0+3))*0.0625f)+alu24);
        *(((float*)(val1))+(alu20+639)) = (((*(buf0+1))*0.0625f)+alu22);
        *(((float*)(val1))+alu20) = (((*(buf0+0))*0.0625f)+alu21);
      }
    }
  }
}
