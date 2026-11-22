typedef int int4 __attribute__((aligned(4),ext_vector_type(4)));
void r_64_4_970(unsigned char* restrict args_24) {
  int buf0[4];
  unsigned long val0 = (*(((unsigned long*)(args_24))+0));
  unsigned long val1 = (*(((unsigned long*)(args_24))+1));
  unsigned long val2 = (*(((unsigned long*)(args_24))+2));
  float val3 = (*(((float*)(val2))+0));
  for (int Lidx1 = 0; Lidx1 < 64; Lidx1++) {
    *(buf0+0) = -2147483648;
    *(buf0+1) = -2147483648;
    *(buf0+2) = -2147483648;
    *(buf0+3) = -2147483648;
    for (int Lidx0 = 0; Lidx0 < 970; Lidx0++) {
      int val4 = (*(buf0+0));
      int val5 = (*(buf0+1));
      int val6 = (*(buf0+2));
      int val7 = (*(buf0+3));
      int alu4 = ((Lidx1*3880)+Lidx0);
      float val8 = (*(((float*)(val1))+(alu4+1940)));
      float val9 = (*(((float*)(val1))+(alu4+2910)));
      float val10 = (*(((float*)(val1))+(alu4+970)));
      float val11 = (*(((float*)(val1))+alu4));
      int alu5 = (((int)((val8==val3)))*(246380-alu4));
      int alu6 = (((int)((val9==val3)))*(245410-alu4));
      int alu7 = (((int)((val10==val3)))*(247350-alu4));
      int alu8 = (((int)((val11==val3)))*(248320-alu4));
      int alu9 = ((val4<alu8)?alu8:val4);
      int alu10 = ((val5<alu7)?alu7:val5);
      int alu11 = ((val6<alu5)?alu5:val6);
      int alu12 = ((val7<alu6)?alu6:val7);
      *(buf0+0) = alu9;
      *(buf0+1) = alu10;
      *(buf0+2) = alu11;
      *(buf0+3) = alu12;
    }
    *((int4*)((((int*)(val0))+(Lidx1<<2)))) = (int4){(*(buf0+0)),(*(buf0+1)),(*(buf0+2)),(*(buf0+3))};
  }
}
