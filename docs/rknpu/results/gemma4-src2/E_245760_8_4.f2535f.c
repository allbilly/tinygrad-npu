typedef float float4 __attribute__((aligned(4),ext_vector_type(4)));
void E_245760_8_4(unsigned char* restrict args_32) {
  unsigned long val0 = (*(((unsigned long*)(args_32))+0));
  unsigned long val1 = (*(((unsigned long*)(args_32))+1));
  unsigned long val2 = (*(((unsigned long*)(args_32))+2));
  unsigned long val3 = (*(((unsigned long*)(args_32))+3));
  for (int Lidx0 = 0; Lidx0 < 245760; Lidx0++) {
    int alu0 = (Lidx0*34);
    _Bool alu1 = (Lidx0<196608);
    unsigned char val4 = (alu1?*(((unsigned char*)(val1))+(alu0+1)):((unsigned char)(0u)));
    unsigned char val5 = (alu1?*(((unsigned char*)(val1))+alu0):((unsigned char)(0u)));
    _Bool alu2 = (Lidx0<221184);
    _Bool alu3 = ((196607<Lidx0)&alu2);
    unsigned char val6 = (alu3?*(((unsigned char*)(val2))+(alu0+-6684671)):((unsigned char)(0u)));
    unsigned char val7 = (alu3?*(((unsigned char*)(val2))+(alu0+-6684672)):((unsigned char)(0u)));
    _Bool alu4 = (221183<Lidx0);
    unsigned char val8 = (alu4?*(((unsigned char*)(val3))+(alu0+-7520255)):((unsigned char)(0u)));
    unsigned char val9 = (alu4?*(((unsigned char*)(val3))+(alu0+-7520256)):((unsigned char)(0u)));
    float cast0 = ((float)(__builtin_bit_cast(__fp16, (unsigned short)(((unsigned short)((((unsigned int)(((unsigned short)(val5))))+((unsigned int)(((unsigned short)((((unsigned int)(((unsigned short)(val4))))<<8u))))))))))));
    float cast1 = ((float)(__builtin_bit_cast(__fp16, (unsigned short)(((unsigned short)((((unsigned int)(((unsigned short)(val7))))+((unsigned int)(((unsigned short)((((unsigned int)(((unsigned short)(val6))))<<8u))))))))))));
    float cast2 = ((float)(__builtin_bit_cast(__fp16, (unsigned short)(((unsigned short)((((unsigned int)(((unsigned short)(val9))))+((unsigned int)(((unsigned short)((((unsigned int)(((unsigned short)(val8))))<<8u))))))))))));
    for (int Lidx1_1 = 0; Lidx1_1 < 8; Lidx1_1++) {
      int alu5 = (Lidx1_1<<2);
      int alu6 = (alu0+alu5);
      unsigned char val10 = (alu1?*(((unsigned char*)(val1))+(alu6+2)):((unsigned char)(0u)));
      unsigned char val11 = (alu1?*(((unsigned char*)(val1))+(alu6+3)):((unsigned char)(0u)));
      unsigned char val12 = (alu1?*(((unsigned char*)(val1))+(alu6+4)):((unsigned char)(0u)));
      unsigned char val13 = (alu1?*(((unsigned char*)(val1))+(alu6+5)):((unsigned char)(0u)));
      unsigned char val14 = (alu3?*(((unsigned char*)(val2))+(alu6+-6684667)):((unsigned char)(0u)));
      unsigned char val15 = (alu3?*(((unsigned char*)(val2))+(alu6+-6684668)):((unsigned char)(0u)));
      unsigned char val16 = (alu3?*(((unsigned char*)(val2))+(alu6+-6684669)):((unsigned char)(0u)));
      unsigned char val17 = (alu3?*(((unsigned char*)(val2))+(alu6+-6684670)):((unsigned char)(0u)));
      unsigned char val18 = (alu4?*(((unsigned char*)(val3))+(alu6+-7520251)):((unsigned char)(0u)));
      unsigned char val19 = (alu4?*(((unsigned char*)(val3))+(alu6+-7520252)):((unsigned char)(0u)));
      unsigned char val20 = (alu4?*(((unsigned char*)(val3))+(alu6+-7520253)):((unsigned char)(0u)));
      unsigned char val21 = (alu4?*(((unsigned char*)(val3))+(alu6+-7520254)):((unsigned char)(0u)));
      float alu7 = (alu1?(cast0*((float)(__builtin_bit_cast(signed char, (unsigned char)(val10))))):0.0f);
      float alu8 = (alu3?(cast1*((float)(__builtin_bit_cast(signed char, (unsigned char)(val17))))):0.0f);
      float alu9 = (alu2?0.0f:(cast2*((float)(__builtin_bit_cast(signed char, (unsigned char)(val21))))));
      float alu10 = (alu1?(cast0*((float)(__builtin_bit_cast(signed char, (unsigned char)(val11))))):0.0f);
      float alu11 = (alu3?(cast1*((float)(__builtin_bit_cast(signed char, (unsigned char)(val16))))):0.0f);
      float alu12 = (alu2?0.0f:(cast2*((float)(__builtin_bit_cast(signed char, (unsigned char)(val20))))));
      float alu13 = (alu1?(cast0*((float)(__builtin_bit_cast(signed char, (unsigned char)(val12))))):0.0f);
      float alu14 = (alu3?(cast1*((float)(__builtin_bit_cast(signed char, (unsigned char)(val15))))):0.0f);
      float alu15 = (alu2?0.0f:(cast2*((float)(__builtin_bit_cast(signed char, (unsigned char)(val19))))));
      float alu16 = (alu1?(cast0*((float)(__builtin_bit_cast(signed char, (unsigned char)(val13))))):0.0f);
      float alu17 = (alu3?(cast1*((float)(__builtin_bit_cast(signed char, (unsigned char)(val14))))):0.0f);
      float alu18 = (alu2?0.0f:(cast2*((float)(__builtin_bit_cast(signed char, (unsigned char)(val18))))));
      *((float4*)((((float*)(val0))+((Lidx0<<5)+alu5)))) = (float4){(alu7+alu8+alu9),(alu10+alu11+alu12),(alu13+alu14+alu15),(alu16+alu17+alu18)};
    }
  }
}
