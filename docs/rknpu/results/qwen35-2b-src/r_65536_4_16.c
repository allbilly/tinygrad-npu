typedef __fp16 __fp164 __attribute__((aligned(2),ext_vector_type(4)));
typedef float float4 __attribute__((aligned(4),ext_vector_type(4)));
void r_65536_4_16(unsigned char* restrict args_16) {
  unsigned long val0 = (*(((unsigned long*)(args_16))+0));
  unsigned long val1 = (*(((unsigned long*)(args_16))+1));
  for (int Lidx1 = 0; Lidx1 < 65536; Lidx1++) {
    int alu0 = (Lidx1<<6);
    __fp164 val2 = (*((__fp164*)((((__fp16*)(val1))+(alu0+12)))));
    __fp164 val3 = (*((__fp164*)((((__fp16*)(val1))+(alu0+16)))));
    __fp164 val4 = (*((__fp164*)((((__fp16*)(val1))+(alu0+20)))));
    __fp164 val5 = (*((__fp164*)((((__fp16*)(val1))+(alu0+24)))));
    __fp164 val6 = (*((__fp164*)((((__fp16*)(val1))+(alu0+28)))));
    __fp164 val7 = (*((__fp164*)((((__fp16*)(val1))+(alu0+32)))));
    __fp164 val8 = (*((__fp164*)((((__fp16*)(val1))+(alu0+36)))));
    __fp164 val9 = (*((__fp164*)((((__fp16*)(val1))+(alu0+4)))));
    __fp164 val10 = (*((__fp164*)((((__fp16*)(val1))+(alu0+40)))));
    __fp164 val11 = (*((__fp164*)((((__fp16*)(val1))+(alu0+44)))));
    __fp164 val12 = (*((__fp164*)((((__fp16*)(val1))+(alu0+48)))));
    __fp164 val13 = (*((__fp164*)((((__fp16*)(val1))+(alu0+52)))));
    __fp164 val14 = (*((__fp164*)((((__fp16*)(val1))+(alu0+56)))));
    __fp164 val15 = (*((__fp164*)((((__fp16*)(val1))+(alu0+60)))));
    __fp164 val16 = (*((__fp164*)((((__fp16*)(val1))+(alu0+8)))));
    __fp164 val17 = (*((__fp164*)((((__fp16*)(val1))+alu0))));
    *((float4*)((((float*)(val0))+(Lidx1<<2)))) = (float4){((float)((val17[0]+val17[1]+val17[2]+val17[3]+val9[0]+val9[1]+val9[2]+val9[3]+val16[0]+val16[1]+val16[2]+val16[3]+val2[0]+val2[1]+val2[2]+val2[3]))),((float)((val3[0]+val3[1]+val3[2]+val3[3]+val4[0]+val4[1]+val4[2]+val4[3]+val5[0]+val5[1]+val5[2]+val5[3]+val6[0]+val6[1]+val6[2]+val6[3]))),((float)((val7[0]+val7[1]+val7[2]+val7[3]+val8[0]+val8[1]+val8[2]+val8[3]+val10[0]+val10[1]+val10[2]+val10[3]+val11[0]+val11[1]+val11[2]+val11[3]))),((float)((val12[0]+val12[1]+val12[2]+val12[3]+val13[0]+val13[1]+val13[2]+val13[3]+val14[0]+val14[1]+val14[2]+val14[3]+val15[0]+val15[1]+val15[2]+val15[3])))};
  }
}
