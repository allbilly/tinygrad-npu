typedef float float4 __attribute__((aligned(4),ext_vector_type(4)));
void r_256_4_28start_pos2B12829(unsigned char* restrict args_24) {
  float buf0[4];
  int val0 = (*(((int*)(args_24))+4));
  unsigned long val1 = (*(((unsigned long*)(args_24))+0));
  unsigned long val2 = (*(((unsigned long*)(args_24))+1));
  for (int Lidx1 = 0; Lidx1 < 256; Lidx1++) {
    *(buf0+0) = ((float)(-__builtin_inff()));
    *(buf0+1) = ((float)(-__builtin_inff()));
    *(buf0+2) = ((float)(-__builtin_inff()));
    *(buf0+3) = ((float)(-__builtin_inff()));
    for (int Lidx0 = 0; Lidx0 < (val0+128); Lidx0++) {
      int alu4 = ((Lidx1*2556)+Lidx0);
      float val3 = (*(((float*)(val2))+(alu4+1278)));
      float val4 = (*(((float*)(val2))+(alu4+1917)));
      float val5 = (*(((float*)(val2))+(alu4+639)));
      float val6 = (*(((float*)(val2))+alu4));
      float val7 = (*(buf0+0));
      float val8 = (*(buf0+1));
      float val9 = (*(buf0+2));
      float val10 = (*(buf0+3));
      float alu5 = ((val7<val6)?val6:val7);
      float alu6 = ((val8<val5)?val5:val8);
      float alu7 = ((val9<val3)?val3:val9);
      float alu8 = ((val10<val4)?val4:val10);
      *(buf0+0) = alu5;
      *(buf0+1) = alu6;
      *(buf0+2) = alu7;
      *(buf0+3) = alu8;
    }
    *((float4*)((((float*)(val1))+(Lidx1<<2)))) = (float4){(*(buf0+0)),(*(buf0+1)),(*(buf0+2)),(*(buf0+3))};
  }
}
