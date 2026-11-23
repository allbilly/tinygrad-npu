typedef __fp16 __fp164 __attribute__((aligned(2),ext_vector_type(4)));
typedef float float4 __attribute__((aligned(4),ext_vector_type(4)));
void r_8_64_4_28start_pos2B129(unsigned char* restrict args_32) {
  float buf0[4];
  int val0 = (*(((int*)(args_32))+6));
  unsigned long val1 = (*(((unsigned long*)(args_32))+0));
  unsigned long val2 = (*(((unsigned long*)(args_32))+1));
  unsigned long val3 = (*(((unsigned long*)(args_32))+2));
  for (int Lidx1_0 = 0; Lidx1_0 < 8; Lidx1_0++) {
    for (int Lidx1_1 = 0; Lidx1_1 < 64; Lidx1_1++) {
      int alu0 = (Lidx1_1<<2);
      *(buf0+0) = 0.0f;
      *(buf0+1) = 0.0f;
      *(buf0+2) = 0.0f;
      *(buf0+3) = 0.0f;
      for (int Lidx0 = 0; Lidx0 < (val0+1); Lidx0++) {
        __fp164 val4 = (*((__fp164*)((((__fp16*)(val3))+((Lidx0<<8)+alu0+((Lidx1_0>>1)<<17)+524288)))));
        float val5 = (*(((float*)(val2))+((Lidx1_0<<9)+Lidx0)));
        *(buf0+0) = ((*(buf0+0))+(val5*((float)(val4[0]))));
        *(buf0+1) = ((*(buf0+1))+(val5*((float)(val4[1]))));
        *(buf0+2) = ((*(buf0+2))+(val5*((float)(val4[2]))));
        *(buf0+3) = ((*(buf0+3))+(val5*((float)(val4[3]))));
      }
      *((float4*)((((float*)(val1))+((Lidx1_0<<8)+alu0)))) = (float4){(*(buf0+0)),(*(buf0+1)),(*(buf0+2)),(*(buf0+3))};
    }
  }
}
