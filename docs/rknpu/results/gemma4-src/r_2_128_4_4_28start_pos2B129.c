typedef __fp16 __fp164 __attribute__((aligned(2),ext_vector_type(4)));
typedef float float4 __attribute__((aligned(4),ext_vector_type(4)));
void r_2_128_4_4_28start_pos2B129(unsigned char* restrict args_32) {
  float buf0[16];
  int val0 = (*(((int*)(args_32))+6));
  unsigned long val1 = (*(((unsigned long*)(args_32))+0));
  unsigned long val2 = (*(((unsigned long*)(args_32))+1));
  unsigned long val3 = (*(((unsigned long*)(args_32))+2));
  for (int Lidx1_0 = 0; Lidx1_0 < 2; Lidx1_0++) {
    int alu0 = (Lidx1_0<<11);
    for (int Lidx1_1 = 0; Lidx1_1 < 128; Lidx1_1++) {
      int alu1 = (Lidx1_1<<2);
      *(buf0+0) = 0.0f;
      *(buf0+1) = 0.0f;
      *(buf0+10) = 0.0f;
      *(buf0+11) = 0.0f;
      *(buf0+12) = 0.0f;
      *(buf0+13) = 0.0f;
      *(buf0+14) = 0.0f;
      *(buf0+15) = 0.0f;
      *(buf0+2) = 0.0f;
      *(buf0+3) = 0.0f;
      *(buf0+4) = 0.0f;
      *(buf0+5) = 0.0f;
      *(buf0+6) = 0.0f;
      *(buf0+7) = 0.0f;
      *(buf0+8) = 0.0f;
      *(buf0+9) = 0.0f;
      for (int Lidx0 = 0; Lidx0 < (val0+1); Lidx0++) {
        __fp164 val4 = (*((__fp164*)((((__fp16*)(val3))+((Lidx0<<9)+alu1+262144)))));
        int alu18 = (alu0+Lidx0);
        float val5 = (*(((float*)(val2))+(alu18+1024)));
        float val6 = (*(((float*)(val2))+(alu18+1536)));
        float val7 = (*(((float*)(val2))+(alu18+512)));
        float val8 = (*(((float*)(val2))+alu18));
        float cast0 = ((float)(val4[0]));
        float cast1 = ((float)(val4[1]));
        float cast2 = ((float)(val4[2]));
        float cast3 = ((float)(val4[3]));
        *(buf0+0) = ((*(buf0+0))+(val8*cast0));
        *(buf0+1) = ((*(buf0+1))+(val8*cast1));
        *(buf0+10) = ((*(buf0+10))+(val5*cast2));
        *(buf0+11) = ((*(buf0+11))+(val5*cast3));
        *(buf0+12) = ((*(buf0+12))+(val6*cast0));
        *(buf0+13) = ((*(buf0+13))+(val6*cast1));
        *(buf0+14) = ((*(buf0+14))+(val6*cast2));
        *(buf0+15) = ((*(buf0+15))+(val6*cast3));
        *(buf0+2) = ((*(buf0+2))+(val8*cast2));
        *(buf0+3) = ((*(buf0+3))+(val8*cast3));
        *(buf0+4) = ((*(buf0+4))+(val7*cast0));
        *(buf0+5) = ((*(buf0+5))+(val7*cast1));
        *(buf0+6) = ((*(buf0+6))+(val7*cast2));
        *(buf0+7) = ((*(buf0+7))+(val7*cast3));
        *(buf0+8) = ((*(buf0+8))+(val5*cast0));
        *(buf0+9) = ((*(buf0+9))+(val5*cast1));
      }
      int alu36 = (alu0+alu1);
      *((float4*)((((float*)(val1))+(alu36+1024)))) = (float4){(*(buf0+8)),(*(buf0+9)),(*(buf0+10)),(*(buf0+11))};
      *((float4*)((((float*)(val1))+(alu36+1536)))) = (float4){(*(buf0+12)),(*(buf0+13)),(*(buf0+14)),(*(buf0+15))};
      *((float4*)((((float*)(val1))+(alu36+512)))) = (float4){(*(buf0+4)),(*(buf0+5)),(*(buf0+6)),(*(buf0+7))};
      *((float4*)((((float*)(val1))+alu36))) = (float4){(*(buf0+0)),(*(buf0+1)),(*(buf0+2)),(*(buf0+3))};
    }
  }
}
