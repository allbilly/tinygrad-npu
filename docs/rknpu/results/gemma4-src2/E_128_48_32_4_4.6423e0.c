typedef float float4 __attribute__((aligned(4),ext_vector_type(4)));
void E_128_48_32_4_4(unsigned char* restrict args_24) {
  unsigned long val0 = (*(((unsigned long*)(args_24))+0));
  unsigned long val1 = (*(((unsigned long*)(args_24))+1));
  unsigned long val2 = (*(((unsigned long*)(args_24))+2));
  for (int Lidx1 = 0; Lidx1 < 128; Lidx1++) {
    int val3 = (*(((int*)(val1))+Lidx1));
    for (int Lidx2_0 = 0; Lidx2_0 < 48; Lidx2_0++) {
      int alu0 = ((val3*1632)+(Lidx2_0*34));
      for (int Lidx2_1 = 0; Lidx2_1 < 32; Lidx2_1++) {
        for (int Lidx3 = 0; Lidx3 < 4; Lidx3++) {
          int alu1 = (Lidx3<<16);
          _Bool alu2 = (val3<(alu1+16384));
          _Bool alu3 = (val3<(alu1+32768));
          _Bool alu4 = ((alu2==0)&alu3);
          unsigned char val4 = (alu4?*(((unsigned char*)(val2))+(alu0+Lidx2_1+2)):((unsigned char)(0u)));
          _Bool alu5 = (val3<(alu1+49152));
          _Bool alu6 = ((alu3==0)&alu5);
          unsigned char val5 = (alu6?*(((unsigned char*)(val2))+(alu0+Lidx2_1+2)):((unsigned char)(0u)));
          _Bool alu7 = ((alu5==0)&(val3<(alu1+65536)));
          unsigned char val6 = (alu7?*(((unsigned char*)(val2))+(alu0+Lidx2_1+2)):((unsigned char)(0u)));
          _Bool alu8 = (((val3<alu1)==0)&alu2);
          unsigned char val7 = (alu8?*(((unsigned char*)(val2))+(alu0+Lidx2_1+2)):((unsigned char)(0u)));
          unsigned char val8 = (alu4?*(((unsigned char*)(val2))+(alu0+1)):((unsigned char)(0u)));
          unsigned char val9 = (alu6?*(((unsigned char*)(val2))+(alu0+1)):((unsigned char)(0u)));
          unsigned char val10 = (alu7?*(((unsigned char*)(val2))+(alu0+1)):((unsigned char)(0u)));
          unsigned char val11 = (alu8?*(((unsigned char*)(val2))+(alu0+1)):((unsigned char)(0u)));
          unsigned char val12 = (alu4?*(((unsigned char*)(val2))+alu0):((unsigned char)(0u)));
          unsigned char val13 = (alu6?*(((unsigned char*)(val2))+alu0):((unsigned char)(0u)));
          unsigned char val14 = (alu7?*(((unsigned char*)(val2))+alu0):((unsigned char)(0u)));
          unsigned char val15 = (alu8?*(((unsigned char*)(val2))+alu0):((unsigned char)(0u)));
          float alu9 = (alu4?(((float)(__builtin_bit_cast(__fp16, (unsigned short)(((unsigned short)((((unsigned int)(((unsigned short)(val12))))+((unsigned int)(((unsigned short)((((unsigned int)(((unsigned short)(val8))))<<8u))))))))))))*((float)(__builtin_bit_cast(signed char, (unsigned char)(val4))))):0.0f);
          float alu10 = (alu6?(((float)(__builtin_bit_cast(__fp16, (unsigned short)(((unsigned short)((((unsigned int)(((unsigned short)(val13))))+((unsigned int)(((unsigned short)((((unsigned int)(((unsigned short)(val9))))<<8u))))))))))))*((float)(__builtin_bit_cast(signed char, (unsigned char)(val5))))):0.0f);
          float alu11 = (alu7?(((float)(__builtin_bit_cast(__fp16, (unsigned short)(((unsigned short)((((unsigned int)(((unsigned short)(val14))))+((unsigned int)(((unsigned short)((((unsigned int)(((unsigned short)(val10))))<<8u))))))))))))*((float)(__builtin_bit_cast(signed char, (unsigned char)(val6))))):0.0f);
          float alu12 = (alu8?(((float)(__builtin_bit_cast(__fp16, (unsigned short)(((unsigned short)((((unsigned int)(((unsigned short)(val15))))+((unsigned int)(((unsigned short)((((unsigned int)(((unsigned short)(val11))))<<8u))))))))))))*((float)(__builtin_bit_cast(signed char, (unsigned char)(val7))))):0.0f);
          *((float4*)((((float*)(val0))+((Lidx2_0<<9)+(Lidx2_1<<4)+(Lidx3<<2)+(Lidx1*24576))))) = (float4){alu12,alu9,alu10,alu11};
        }
      }
    }
  }
}
