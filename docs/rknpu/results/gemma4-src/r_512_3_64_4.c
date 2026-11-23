typedef float float4 __attribute__((aligned(4),ext_vector_type(4)));
void r_512_3_64_4(unsigned char* restrict args_16) {
  float buf0[3];
  unsigned long val0 = (*(((unsigned long*)(args_16))+0));
  unsigned long val1 = (*(((unsigned long*)(args_16))+1));
  for (int Lidx1 = 0; Lidx1 < 512; Lidx1++) {
    *(buf0+0) = 0.0f;
    *(buf0+1) = 0.0f;
    *(buf0+2) = 0.0f;
    for (int Lidx0 = 0; Lidx0 < 64; Lidx0++) {
      int alu3 = ((Lidx0<<2)+(Lidx1*768));
      float4 val2 = (*((float4*)((((float*)(val1))+(alu3+256)))));
      float4 val3 = (*((float4*)((((float*)(val1))+(alu3+512)))));
      float4 val4 = (*((float4*)((((float*)(val1))+alu3))));
      *(buf0+0) = ((*(buf0+0))+val4[0]+val4[1]+val4[2]+val4[3]);
      *(buf0+1) = ((*(buf0+1))+val2[0]+val2[1]+val2[2]+val2[3]);
      *(buf0+2) = ((*(buf0+2))+val3[0]+val3[1]+val3[2]+val3[3]);
    }
    int alu8 = (Lidx1*3);
    *(((float*)(val0))+(alu8+1)) = ((*(buf0+1))*39.191837310791016f);
    *(((float*)(val0))+(alu8+2)) = ((*(buf0+2))*39.191837310791016f);
    *(((float*)(val0))+alu8) = ((*(buf0+0))*39.191837310791016f);
  }
}
