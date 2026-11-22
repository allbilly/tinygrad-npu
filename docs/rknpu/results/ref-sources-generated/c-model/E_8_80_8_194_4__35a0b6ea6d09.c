
void E_8_80_8_194_4(__fp16* restrict data0_3973120, int* restrict data1_8, unsigned char* restrict data2_675430400) {
  for (int Lidx1 = 0; Lidx1 < 8; Lidx1++) {
    int val0 = (*(data1_8+Lidx1));
    for (int Lidx2_0 = 0; Lidx2_0 < 80; Lidx2_0++) {
      int alu0 = ((val0*2720)+(Lidx2_0*34));
      for (int Lidx2_1 = 0; Lidx2_1 < 8; Lidx2_1++) {
        int alu1 = (alu0+(Lidx2_1<<2));
        for (int Lidx3 = 0; Lidx3 < 194; Lidx3++) {
          int alu2 = (Lidx3*1280);
          _Bool alu3 = (((val0<alu2)!=1)&(val0<(alu2+1280)));
          unsigned char val1 = (alu3?*(data2_675430400+(alu1+2)):((unsigned char)(0u)));
          unsigned char val2 = (alu3?*(data2_675430400+(alu1+3)):((unsigned char)(0u)));
          unsigned char val3 = (alu3?*(data2_675430400+(alu1+4)):((unsigned char)(0u)));
          unsigned char val4 = (alu3?*(data2_675430400+(alu1+5)):((unsigned char)(0u)));
          unsigned char val5 = (alu3?*(data2_675430400+(alu0+1)):((unsigned char)(0u)));
          unsigned char val6 = (alu3?*(data2_675430400+alu0):((unsigned char)(0u)));
          int alu4 = ((Lidx2_0*6208)+(Lidx2_1*776)+Lidx3+(Lidx1*496640));
          float cast0 = ((float)(__builtin_bit_cast(__fp16, (unsigned short)((((unsigned short)(val6))+(((unsigned short)(val5))<<((unsigned short)(8u))))))));
          __fp16 alu5 = (alu3?((__fp16)((cast0*((float)(__builtin_bit_cast(signed char, (unsigned char)(val1))))))):((__fp16)(0.0f)));
          __fp16 alu6 = (alu3?((__fp16)((cast0*((float)(__builtin_bit_cast(signed char, (unsigned char)(val2))))))):((__fp16)(0.0f)));
          __fp16 alu7 = (alu3?((__fp16)((cast0*((float)(__builtin_bit_cast(signed char, (unsigned char)(val3))))))):((__fp16)(0.0f)));
          __fp16 alu8 = (alu3?((__fp16)((cast0*((float)(__builtin_bit_cast(signed char, (unsigned char)(val4))))))):((__fp16)(0.0f)));
          *(data0_3973120+(alu4+194)) = alu6;
          *(data0_3973120+(alu4+388)) = alu7;
          *(data0_3973120+(alu4+582)) = alu8;
          *(data0_3973120+alu4) = alu5;
        }
      }
    }
  }
}
