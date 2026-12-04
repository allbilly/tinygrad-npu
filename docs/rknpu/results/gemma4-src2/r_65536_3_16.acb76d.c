typedef float float4 __attribute__((aligned(4),ext_vector_type(4)));
void r_65536_3_16(unsigned char* restrict args_16) {
  unsigned long val0 = (*(((unsigned long*)(args_16))+0));
  unsigned long val1 = (*(((unsigned long*)(args_16))+1));
  for (int Lidx1 = 0; Lidx1 < 65536; Lidx1++) {
    int alu0 = (Lidx1*48);
    float4 val2 = (*((float4*)((((float*)(val1))+(alu0+12)))));
    float4 val3 = (*((float4*)((((float*)(val1))+(alu0+16)))));
    float4 val4 = (*((float4*)((((float*)(val1))+(alu0+20)))));
    float4 val5 = (*((float4*)((((float*)(val1))+(alu0+24)))));
    float4 val6 = (*((float4*)((((float*)(val1))+(alu0+28)))));
    float4 val7 = (*((float4*)((((float*)(val1))+(alu0+32)))));
    float4 val8 = (*((float4*)((((float*)(val1))+(alu0+36)))));
    float4 val9 = (*((float4*)((((float*)(val1))+(alu0+4)))));
    float4 val10 = (*((float4*)((((float*)(val1))+(alu0+40)))));
    float4 val11 = (*((float4*)((((float*)(val1))+(alu0+44)))));
    float4 val12 = (*((float4*)((((float*)(val1))+(alu0+8)))));
    float4 val13 = (*((float4*)((((float*)(val1))+alu0))));
    int alu1 = (Lidx1*3);
    *(((float*)(val0))+(alu1+1)) = ((val3[0]+val3[1]+val3[2]+val3[3]+val4[0]+val4[1]+val4[2]+val4[3]+val5[0]+val5[1]+val5[2]+val5[3]+val6[0]+val6[1]+val6[2]+val6[3])*39.191837310791016f);
    *(((float*)(val0))+(alu1+2)) = ((val7[0]+val7[1]+val7[2]+val7[3]+val8[0]+val8[1]+val8[2]+val8[3]+val10[0]+val10[1]+val10[2]+val10[3]+val11[0]+val11[1]+val11[2]+val11[3])*39.191837310791016f);
    *(((float*)(val0))+alu1) = ((val13[0]+val13[1]+val13[2]+val13[3]+val9[0]+val9[1]+val9[2]+val9[3]+val12[0]+val12[1]+val12[2]+val12[3]+val2[0]+val2[1]+val2[2]+val2[3])*39.191837310791016f);
  }
}
