typedef float float4 __attribute__((aligned(4),ext_vector_type(4)));
void r_1120_4_64_4(unsigned char* restrict args_16) {
  float buf0[4];
  unsigned long val0 = (*(((unsigned long*)(args_16))+0));
  unsigned long val1 = (*(((unsigned long*)(args_16))+1));
  for (int Lidx1 = 0; Lidx1 < 1120; Lidx1++) {
    *(buf0+0) = 0.0f;
    *(buf0+1) = 0.0f;
    *(buf0+2) = 0.0f;
    *(buf0+3) = 0.0f;
    for (int Lidx0 = 0; Lidx0 < 64; Lidx0++) {
      int alu4 = ((Lidx0<<2)+(Lidx1<<10));
      float4 val2 = (*((float4*)((((float*)(val1))+(alu4+256)))));
      float4 val3 = (*((float4*)((((float*)(val1))+(alu4+512)))));
      float4 val4 = (*((float4*)((((float*)(val1))+(alu4+768)))));
      float4 val5 = (*((float4*)((((float*)(val1))+alu4))));
      *(buf0+0) = ((*(buf0+0))+(val5[0]*val5[0])+(val5[1]*val5[1])+(val5[2]*val5[2])+(val5[3]*val5[3]));
      *(buf0+1) = ((*(buf0+1))+(val2[0]*val2[0])+(val2[1]*val2[1])+(val2[2]*val2[2])+(val2[3]*val2[3]));
      *(buf0+2) = ((*(buf0+2))+(val3[0]*val3[0])+(val3[1]*val3[1])+(val3[2]*val3[2])+(val3[3]*val3[3]));
      *(buf0+3) = ((*(buf0+3))+(val4[0]*val4[0])+(val4[1]*val4[1])+(val4[2]*val4[2])+(val4[3]*val4[3]));
    }
    *((float4*)((((float*)(val0))+(Lidx1<<2)))) = (float4){__builtin_sqrtf((((*(buf0+0))*2.543131586207892e-06f)+9.999999974752427e-07f)),__builtin_sqrtf((((*(buf0+1))*2.543131586207892e-06f)+9.999999974752427e-07f)),__builtin_sqrtf((((*(buf0+2))*2.543131586207892e-06f)+9.999999974752427e-07f)),__builtin_sqrtf((((*(buf0+3))*2.543131586207892e-06f)+9.999999974752427e-07f))};
  }
}
