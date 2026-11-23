typedef __fp16 __fp164 __attribute__((aligned(2),ext_vector_type(4)));
typedef float float4 __attribute__((aligned(4),ext_vector_type(4)));
void r_32_8_64_4_4_28start_pos2B12829(unsigned char* restrict args_32) {
  float buf0[16];
  int val0 = (*(((int*)(args_32))+6));
  unsigned long val1 = (*(((unsigned long*)(args_32))+0));
  unsigned long val2 = (*(((unsigned long*)(args_32))+1));
  unsigned long val3 = (*(((unsigned long*)(args_32))+2));
  int alu0 = (val0+128);
  for (int Lidx1 = 0; Lidx1 < 32; Lidx1++) {
    for (int Lidx2_0 = 0; Lidx2_0 < 8; Lidx2_0++) {
      for (int Lidx2_1 = 0; Lidx2_1 < 64; Lidx2_1++) {
        int alu1 = (Lidx2_1<<2);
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
        for (int Lidx0 = 0; Lidx0 < alu0; Lidx0++) {
          __fp164 val4 = (*((__fp164*)((((__fp16*)(val3))+((((((Lidx2_0>>1)<<9)+Lidx0+2048)&4095)<<8)+alu1)))));
          int alu18 = ((((val0<<7)+16384)*Lidx2_0)+Lidx0);
          int alu19 = ((Lidx1<<2)+(alu18/alu0));
          int alu20 = (alu18%alu0);
          float val5 = (*(((float*)(val2))+((((alu19+1)&1023)*639)+alu20)));
          float val6 = (*(((float*)(val2))+((((alu19+2)&1023)*639)+alu20)));
          float val7 = (*(((float*)(val2))+((((alu19+3)&1023)*639)+alu20)));
          float val8 = (*(((float*)(val2))+(((alu19&1023)*639)+alu20)));
          float cast0 = ((float)(val4[0]));
          float cast1 = ((float)(val4[1]));
          float cast2 = ((float)(val4[2]));
          float cast3 = ((float)(val4[3]));
          *(buf0+0) = ((*(buf0+0))+(val8*cast0));
          *(buf0+1) = ((*(buf0+1))+(val5*cast0));
          *(buf0+10) = ((*(buf0+10))+(val6*cast2));
          *(buf0+11) = ((*(buf0+11))+(val7*cast2));
          *(buf0+12) = ((*(buf0+12))+(val8*cast3));
          *(buf0+13) = ((*(buf0+13))+(val5*cast3));
          *(buf0+14) = ((*(buf0+14))+(val6*cast3));
          *(buf0+15) = ((*(buf0+15))+(val7*cast3));
          *(buf0+2) = ((*(buf0+2))+(val6*cast0));
          *(buf0+3) = ((*(buf0+3))+(val7*cast0));
          *(buf0+4) = ((*(buf0+4))+(val8*cast1));
          *(buf0+5) = ((*(buf0+5))+(val5*cast1));
          *(buf0+6) = ((*(buf0+6))+(val6*cast1));
          *(buf0+7) = ((*(buf0+7))+(val7*cast1));
          *(buf0+8) = ((*(buf0+8))+(val8*cast2));
          *(buf0+9) = ((*(buf0+9))+(val5*cast2));
        }
        int alu38 = ((Lidx2_0<<8)+alu1+(Lidx1<<13));
        *((float4*)((((float*)(val1))+(alu38+2048)))) = (float4){(*(buf0+1)),(*(buf0+5)),(*(buf0+9)),(*(buf0+13))};
        *((float4*)((((float*)(val1))+(alu38+4096)))) = (float4){(*(buf0+2)),(*(buf0+6)),(*(buf0+10)),(*(buf0+14))};
        *((float4*)((((float*)(val1))+(alu38+6144)))) = (float4){(*(buf0+3)),(*(buf0+7)),(*(buf0+11)),(*(buf0+15))};
        *((float4*)((((float*)(val1))+alu38))) = (float4){(*(buf0+0)),(*(buf0+4)),(*(buf0+8)),(*(buf0+12))};
      }
    }
  }
}
