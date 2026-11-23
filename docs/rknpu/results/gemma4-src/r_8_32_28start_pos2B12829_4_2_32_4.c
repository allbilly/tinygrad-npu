typedef float float4 __attribute__((aligned(4),ext_vector_type(4)));
void r_8_32_28start_pos2B12829_4_2_32_4(unsigned char* restrict args_40) {
  float buf0[4];
  int val0 = (*(((int*)(args_40))+8));
  unsigned long val1 = (*(((unsigned long*)(args_40))+0));
  unsigned long val2 = (*(((unsigned long*)(args_40))+1));
  unsigned long val3 = (*(((unsigned long*)(args_40))+2));
  unsigned long val4 = (*(((unsigned long*)(args_40))+3));
  int alu0 = (val0+128);
  for (int Lidx1 = 0; Lidx1 < 8; Lidx1++) {
    for (int Lidx2 = 0; Lidx2 < 32; Lidx2++) {
      int alu1 = ((Lidx2<<2)+val0);
      for (int Lidx3 = 0; Lidx3 < alu0; Lidx3++) {
        int alu2 = ((((val0<<8)+32768)*Lidx1)+Lidx3);
        int alu3 = ((alu2%alu0)<<8);
        *(buf0+0) = 0.0f;
        *(buf0+1) = 0.0f;
        *(buf0+2) = 0.0f;
        *(buf0+3) = 0.0f;
        for (int Lidx0_0 = 0; Lidx0_0 < 2; Lidx0_0++) {
          _Bool alu8 = (Lidx0_0<1);
          for (int Lidx0_1 = 0; Lidx0_1 < 32; Lidx0_1++) {
            int alu9 = (Lidx0_1<<2);
            int alu10 = ((Lidx0_0<<7)+alu9+(alu2/alu0));
            __fp16 val5 = (*(((__fp16*)(val4))+(alu3+((alu10+1)&255))));
            __fp16 val6 = (*(((__fp16*)(val4))+(alu3+((alu10+2)&255))));
            __fp16 val7 = (*(((__fp16*)(val4))+(alu3+((alu10+3)&255))));
            __fp16 val8 = (*(((__fp16*)(val4))+(alu3+(alu10&255))));
            int alu11 = (alu9+(Lidx2<<9)+(Lidx1<<14));
            int alu12 = (alu11+128);
            float4 val9 = (*((float4*)((((float*)(val2))+alu12))));
            int alu13 = (alu11+256);
            float4 val10 = (*((float4*)((((float*)(val2))+alu13))));
            int alu14 = (alu11+384);
            float4 val11 = (*((float4*)((((float*)(val2))+alu14))));
            float4 val12 = (*((float4*)((((float*)(val2))+alu11))));
            float4 val13 = (*((float4*)((((float*)(val3))+alu12))));
            float4 val14 = (*((float4*)((((float*)(val3))+alu13))));
            float4 val15 = (*((float4*)((((float*)(val3))+alu14))));
            float4 val16 = (*((float4*)((((float*)(val3))+alu11))));
            float cast0 = ((float)(val5));
            float cast1 = ((float)(val6));
            float cast2 = ((float)(val7));
            float cast3 = ((float)(val8));
            float alu15 = (alu8?val12[0]:val16[0]);
            float alu16 = (alu8?val12[1]:val16[1]);
            float alu17 = (alu8?val12[2]:val16[2]);
            float alu18 = (alu8?val12[3]:val16[3]);
            float alu19 = (alu8?val9[0]:val13[0]);
            float alu20 = (alu8?val9[1]:val13[1]);
            float alu21 = (alu8?val9[2]:val13[2]);
            float alu22 = (alu8?val9[3]:val13[3]);
            float alu23 = (alu8?val10[0]:val14[0]);
            float alu24 = (alu8?val10[1]:val14[1]);
            float alu25 = (alu8?val10[2]:val14[2]);
            float alu26 = (alu8?val10[3]:val14[3]);
            float alu27 = (alu8?val11[0]:val15[0]);
            float alu28 = (alu8?val11[1]:val15[1]);
            float alu29 = (alu8?val11[2]:val15[2]);
            float alu30 = (alu8?val11[3]:val15[3]);
            *(buf0+0) = ((*(buf0+0))+(alu15*cast3)+(alu16*cast0)+(alu17*cast1)+(alu18*cast2));
            *(buf0+1) = ((*(buf0+1))+(alu19*cast3)+(alu20*cast0)+(alu21*cast1)+(alu22*cast2));
            *(buf0+2) = ((*(buf0+2))+(alu23*cast3)+(alu24*cast0)+(alu25*cast1)+(alu26*cast2));
            *(buf0+3) = ((*(buf0+3))+(alu27*cast3)+(alu28*cast0)+(alu29*cast1)+(alu30*cast2));
          }
        }
        int alu37 = ((Lidx2*2556)+Lidx3+(Lidx1*81792));
        float alu38 = ((((alu1<Lidx3)==0)&((alu1+-512)<Lidx3))?0.0f:((float)(-__builtin_inff())));
        float alu39 = (((((alu1+1)<Lidx3)==0)&((alu1+-511)<Lidx3))?0.0f:((float)(-__builtin_inff())));
        float alu40 = (((((alu1+2)<Lidx3)==0)&((alu1+-510)<Lidx3))?0.0f:((float)(-__builtin_inff())));
        float alu41 = (((((alu1+3)<Lidx3)==0)&((alu1+-509)<Lidx3))?0.0f:((float)(-__builtin_inff())));
        *(((float*)(val1))+(alu37+1278)) = ((*(buf0+2))+alu40);
        *(((float*)(val1))+(alu37+1917)) = ((*(buf0+3))+alu41);
        *(((float*)(val1))+(alu37+639)) = ((*(buf0+1))+alu39);
        *(((float*)(val1))+alu37) = ((*(buf0+0))+alu38);
      }
    }
  }
}
