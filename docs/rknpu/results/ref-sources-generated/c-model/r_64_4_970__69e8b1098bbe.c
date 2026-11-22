typedef int int4 __attribute__((aligned(16),ext_vector_type(4)));
void r_64_4_970(int* restrict data0_256, float* restrict data1_248320, float* restrict data2_1) {
  int buf0[4];
  float val0 = (*(data2_1+0));
  for (int Lidx1 = 0; Lidx1 < 64; Lidx1++) {
    *(buf0+0) = -2147483648;
    *(buf0+1) = -2147483648;
    *(buf0+2) = -2147483648;
    *(buf0+3) = -2147483648;
    for (int Lidx0 = 0; Lidx0 < 970; Lidx0++) {
      int val1 = (*(buf0+0));
      int val2 = (*(buf0+1));
      int val3 = (*(buf0+2));
      int val4 = (*(buf0+3));
      int alu4 = ((Lidx1*3880)+Lidx0);
      float val5 = (*(data1_248320+(alu4+1940)));
      float val6 = (*(data1_248320+(alu4+2910)));
      float val7 = (*(data1_248320+(alu4+970)));
      float val8 = (*(data1_248320+alu4));
      int alu5 = ((Lidx1*-3880)-Lidx0);
      int alu6 = (((int)((val5==val0)))*(alu5+246380));
      int alu7 = (((int)((val6==val0)))*(alu5+245410));
      int alu8 = (((int)((val7==val0)))*(alu5+247350));
      int alu9 = (((int)((val8==val0)))*(alu5+248320));
      int alu10 = ((val1<alu9)?alu9:val1);
      int alu11 = ((val2<alu8)?alu8:val2);
      int alu12 = ((val3<alu6)?alu6:val3);
      int alu13 = ((val4<alu7)?alu7:val4);
      *(buf0+0) = alu10;
      *(buf0+1) = alu11;
      *(buf0+2) = alu12;
      *(buf0+3) = alu13;
    }
    *((int4*)((data0_256+(Lidx1<<2)))) = (int4){(*(buf0+0)),(*(buf0+1)),(*(buf0+2)),(*(buf0+3))};
  }
}
