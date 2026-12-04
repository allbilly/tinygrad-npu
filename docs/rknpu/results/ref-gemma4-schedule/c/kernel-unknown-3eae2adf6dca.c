typedef float float4 __attribute__((aligned(16),ext_vector_type(4)));
void E_1179648_8_4(float* restrict data0_37748736, unsigned char* restrict data1_427819008) {
  for (int Lidx0 = 0; Lidx0 < 1179648; Lidx0++) {
    int alu0 = (Lidx0*34);
    unsigned char val0 = (*(data1_427819008+(alu0+320864256)));
    unsigned char val1 = (*(data1_427819008+(alu0+320864257)));
    float cast0 = ((float)(__builtin_bit_cast(__fp16, (unsigned short)((((unsigned short)(val0))+(((unsigned short)(val1))<<((unsigned short)(8u))))))));
    for (int Lidx1_1 = 0; Lidx1_1 < 8; Lidx1_1++) {
      int alu1 = (Lidx1_1<<2);
      int alu2 = (alu0+alu1);
      unsigned char val2 = (*(data1_427819008+(alu2+320864258)));
      unsigned char val3 = (*(data1_427819008+(alu2+320864259)));
      unsigned char val4 = (*(data1_427819008+(alu2+320864260)));
      unsigned char val5 = (*(data1_427819008+(alu2+320864261)));
      *((float4*)((data0_37748736+((Lidx0<<5)+alu1)))) = (float4){((float)(((__fp16)((cast0*((float)(__builtin_bit_cast(signed char, (unsigned char)(val2))))))))),((float)(((__fp16)((cast0*((float)(__builtin_bit_cast(signed char, (unsigned char)(val3))))))))),((float)(((__fp16)((cast0*((float)(__builtin_bit_cast(signed char, (unsigned char)(val4))))))))),((float)(((__fp16)((cast0*((float)(__builtin_bit_cast(signed char, (unsigned char)(val5)))))))))};
    }
  }
}
