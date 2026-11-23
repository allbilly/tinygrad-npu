typedef float float4 __attribute__((aligned(4),ext_vector_type(4)));
void E_48_32_64_4(unsigned char* restrict args_24) {
  unsigned long val0 = (*(((unsigned long*)(args_24))+1));
  int val1 = (*(((int*)(val0))+0));
  unsigned long val2 = (*(((unsigned long*)(args_24))+0));
  unsigned long val3 = (*(((unsigned long*)(args_24))+2));
  for (int Lidx1_0 = 0; Lidx1_0 < 48; Lidx1_0++) {
    int alu0 = ((val1*1632)+(Lidx1_0*34));
    for (int Lidx1_1 = 0; Lidx1_1 < 32; Lidx1_1++) {
      for (int Lidx2 = 0; Lidx2 < 64; Lidx2++) {
        int alu1 = (Lidx2<<12);
        _Bool alu2 = (val1<(alu1+1024));
        _Bool alu3 = (val1<(alu1+2048));
        _Bool alu4 = ((alu2==0)&alu3);
        unsigned char val4 = (alu4?*(((unsigned char*)(val3))+(alu0+Lidx1_1+2)):((unsigned char)(0u)));
        _Bool alu5 = (val1<(alu1+3072));
        _Bool alu6 = ((alu3==0)&alu5);
        unsigned char val5 = (alu6?*(((unsigned char*)(val3))+(alu0+Lidx1_1+2)):((unsigned char)(0u)));
        _Bool alu7 = ((alu5==0)&(val1<(alu1+4096)));
        unsigned char val6 = (alu7?*(((unsigned char*)(val3))+(alu0+Lidx1_1+2)):((unsigned char)(0u)));
        _Bool alu8 = (((val1<alu1)==0)&alu2);
        unsigned char val7 = (alu8?*(((unsigned char*)(val3))+(alu0+Lidx1_1+2)):((unsigned char)(0u)));
        unsigned char val8 = (alu4?*(((unsigned char*)(val3))+(alu0+1)):((unsigned char)(0u)));
        unsigned char val9 = (alu6?*(((unsigned char*)(val3))+(alu0+1)):((unsigned char)(0u)));
        unsigned char val10 = (alu7?*(((unsigned char*)(val3))+(alu0+1)):((unsigned char)(0u)));
        unsigned char val11 = (alu8?*(((unsigned char*)(val3))+(alu0+1)):((unsigned char)(0u)));
        unsigned char val12 = (alu4?*(((unsigned char*)(val3))+alu0):((unsigned char)(0u)));
        unsigned char val13 = (alu6?*(((unsigned char*)(val3))+alu0):((unsigned char)(0u)));
        unsigned char val14 = (alu7?*(((unsigned char*)(val3))+alu0):((unsigned char)(0u)));
        unsigned char val15 = (alu8?*(((unsigned char*)(val3))+alu0):((unsigned char)(0u)));
        float alu9 = (alu4?(((float)(__builtin_bit_cast(__fp16, (unsigned short)(((unsigned short)((((unsigned int)(((unsigned short)(val12))))+((unsigned int)(((unsigned short)((((unsigned int)(((unsigned short)(val8))))<<8u))))))))))))*((float)(__builtin_bit_cast(signed char, (unsigned char)(val4))))):0.0f);
        float alu10 = (alu6?(((float)(__builtin_bit_cast(__fp16, (unsigned short)(((unsigned short)((((unsigned int)(((unsigned short)(val13))))+((unsigned int)(((unsigned short)((((unsigned int)(((unsigned short)(val9))))<<8u))))))))))))*((float)(__builtin_bit_cast(signed char, (unsigned char)(val5))))):0.0f);
        float alu11 = (alu7?(((float)(__builtin_bit_cast(__fp16, (unsigned short)(((unsigned short)((((unsigned int)(((unsigned short)(val14))))+((unsigned int)(((unsigned short)((((unsigned int)(((unsigned short)(val10))))<<8u))))))))))))*((float)(__builtin_bit_cast(signed char, (unsigned char)(val6))))):0.0f);
        float alu12 = (alu8?(((float)(__builtin_bit_cast(__fp16, (unsigned short)(((unsigned short)((((unsigned int)(((unsigned short)(val15))))+((unsigned int)(((unsigned short)((((unsigned int)(((unsigned short)(val11))))<<8u))))))))))))*((float)(__builtin_bit_cast(signed char, (unsigned char)(val7))))):0.0f);
        *((float4*)((((float*)(val2))+((Lidx1_0<<13)+(Lidx1_1<<8)+(Lidx2<<2))))) = (float4){alu12,alu9,alu10,alu11};
      }
    }
  }
}
