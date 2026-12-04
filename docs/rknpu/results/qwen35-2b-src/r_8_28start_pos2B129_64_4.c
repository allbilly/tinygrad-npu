typedef float float4 __attribute__((aligned(4),ext_vector_type(4)));
void r_8_28start_pos2B129_64_4(unsigned char* restrict args_32) {
  float buf0[1];
  int val0 = (*(((int*)(args_32))+6));
  unsigned long val1 = (*(((unsigned long*)(args_32))+0));
  unsigned long val2 = (*(((unsigned long*)(args_32))+1));
  unsigned long val3 = (*(((unsigned long*)(args_32))+2));
  int alu0 = (val0+1);
  for (int Lidx1 = 0; Lidx1 < 8; Lidx1++) {
    for (int Lidx2 = 0; Lidx2 < alu0; Lidx2++) {
      int alu1 = ((((val0<<8)+256)*Lidx1)+Lidx2);
      int alu2 = (alu1/alu0);
      int alu3 = (alu1%alu0);
      int alu4 = (alu3<<8);
      int alu5 = (alu3/alu0);
      *(buf0+0) = 0.0f;
      for (int Lidx0 = 0; Lidx0 < 64; Lidx0++) {
        int alu7 = (Lidx0<<2);
        int alu8 = (alu7+alu2);
        __fp16 val4 = (*(((__fp16*)(val3))+(alu4+((alu8+1)&255)+(((((alu5+(((((alu2+1)>>2)+Lidx0)>>6)&7))>>2)+alu5)&1)<<17))));
        __fp16 val5 = (*(((__fp16*)(val3))+(alu4+((alu8+2)&255)+(((((alu5+(((((alu2+2)>>2)+Lidx0)>>6)&7))>>2)+alu5)&1)<<17))));
        __fp16 val6 = (*(((__fp16*)(val3))+(alu4+((alu8+3)&255)+(((((alu5+(((((alu2+3)>>2)+Lidx0)>>6)&7))>>2)+alu5)&1)<<17))));
        __fp16 val7 = (*(((__fp16*)(val3))+(alu4+(alu8&255)+(((((alu5+((((alu2>>2)+Lidx0)>>6)&7))>>2)+alu5)&1)<<17))));
        float4 val8 = (*((float4*)((((float*)(val2))+(alu7+(Lidx1<<8))))));
        *(buf0+0) = ((*(buf0+0))+(val8[0]*((float)(val7)))+(val8[1]*((float)(val4)))+(val8[2]*((float)(val5)))+(val8[3]*((float)(val6))));
      }
      *(((float*)(val1))+((Lidx1<<9)+Lidx2)) = ((*(buf0+0))*0.0625f);
    }
  }
}
