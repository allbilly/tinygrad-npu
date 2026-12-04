typedef float float4 __attribute__((aligned(16),ext_vector_type(4)));
void E_245760_8_4(float* restrict data0_7864320, unsigned char* restrict data1_6684672, unsigned char* restrict data2_835584, unsigned char* restrict data3_835584) {
  for (int Lidx0 = 0; Lidx0 < 245760; Lidx0++) {
    int alu0 = (Lidx0*34);
    _Bool alu1 = (Lidx0<196608);
    unsigned char val0 = (alu1?*(data1_6684672+(alu0+1)):((unsigned char)(0u)));
    unsigned char val1 = (alu1?*(data1_6684672+alu0):((unsigned char)(0u)));
    _Bool alu2 = (Lidx0<221184);
    _Bool alu3 = ((196607<Lidx0)&alu2);
    unsigned char val2 = (alu3?*(data2_835584+(alu0+-6684671)):((unsigned char)(0u)));
    unsigned char val3 = (alu3?*(data2_835584+(alu0+-6684672)):((unsigned char)(0u)));
    _Bool alu4 = (221183<Lidx0);
    unsigned char val4 = (alu4?*(data3_835584+(alu0+-7520255)):((unsigned char)(0u)));
    unsigned char val5 = (alu4?*(data3_835584+(alu0+-7520256)):((unsigned char)(0u)));
    float cast0 = ((float)(__builtin_bit_cast(__fp16, (unsigned short)((((unsigned short)(val1))+(((unsigned short)(val0))<<((unsigned short)(8u))))))));
    float cast1 = ((float)(__builtin_bit_cast(__fp16, (unsigned short)((((unsigned short)(val3))+(((unsigned short)(val2))<<((unsigned short)(8u))))))));
    float cast2 = ((float)(__builtin_bit_cast(__fp16, (unsigned short)((((unsigned short)(val5))+(((unsigned short)(val4))<<((unsigned short)(8u))))))));
    for (int Lidx1_1 = 0; Lidx1_1 < 8; Lidx1_1++) {
      int alu5 = (Lidx1_1<<2);
      int alu6 = (alu0+alu5);
      unsigned char val6 = (alu1?*(data1_6684672+(alu6+2)):((unsigned char)(0u)));
      unsigned char val7 = (alu1?*(data1_6684672+(alu6+3)):((unsigned char)(0u)));
      unsigned char val8 = (alu1?*(data1_6684672+(alu6+4)):((unsigned char)(0u)));
      unsigned char val9 = (alu1?*(data1_6684672+(alu6+5)):((unsigned char)(0u)));
      unsigned char val10 = (alu3?*(data2_835584+(alu6+-6684667)):((unsigned char)(0u)));
      unsigned char val11 = (alu3?*(data2_835584+(alu6+-6684668)):((unsigned char)(0u)));
      unsigned char val12 = (alu3?*(data2_835584+(alu6+-6684669)):((unsigned char)(0u)));
      unsigned char val13 = (alu3?*(data2_835584+(alu6+-6684670)):((unsigned char)(0u)));
      unsigned char val14 = (alu4?*(data3_835584+(alu6+-7520251)):((unsigned char)(0u)));
      unsigned char val15 = (alu4?*(data3_835584+(alu6+-7520252)):((unsigned char)(0u)));
      unsigned char val16 = (alu4?*(data3_835584+(alu6+-7520253)):((unsigned char)(0u)));
      unsigned char val17 = (alu4?*(data3_835584+(alu6+-7520254)):((unsigned char)(0u)));
      __fp16 alu7 = (alu1?((__fp16)((cast0*((float)(__builtin_bit_cast(signed char, (unsigned char)(val6))))))):((__fp16)(0.0f)));
      __fp16 alu8 = (alu3?((__fp16)((cast1*((float)(__builtin_bit_cast(signed char, (unsigned char)(val13))))))):((__fp16)(0.0f)));
      __fp16 alu9 = (alu2?((__fp16)(0.0f)):((__fp16)((cast2*((float)(__builtin_bit_cast(signed char, (unsigned char)(val17))))))));
      __fp16 alu10 = (alu1?((__fp16)((cast0*((float)(__builtin_bit_cast(signed char, (unsigned char)(val7))))))):((__fp16)(0.0f)));
      __fp16 alu11 = (alu3?((__fp16)((cast1*((float)(__builtin_bit_cast(signed char, (unsigned char)(val12))))))):((__fp16)(0.0f)));
      __fp16 alu12 = (alu2?((__fp16)(0.0f)):((__fp16)((cast2*((float)(__builtin_bit_cast(signed char, (unsigned char)(val16))))))));
      __fp16 alu13 = (alu1?((__fp16)((cast0*((float)(__builtin_bit_cast(signed char, (unsigned char)(val8))))))):((__fp16)(0.0f)));
      __fp16 alu14 = (alu3?((__fp16)((cast1*((float)(__builtin_bit_cast(signed char, (unsigned char)(val11))))))):((__fp16)(0.0f)));
      __fp16 alu15 = (alu2?((__fp16)(0.0f)):((__fp16)((cast2*((float)(__builtin_bit_cast(signed char, (unsigned char)(val15))))))));
      __fp16 alu16 = (alu1?((__fp16)((cast0*((float)(__builtin_bit_cast(signed char, (unsigned char)(val9))))))):((__fp16)(0.0f)));
      __fp16 alu17 = (alu3?((__fp16)((cast1*((float)(__builtin_bit_cast(signed char, (unsigned char)(val10))))))):((__fp16)(0.0f)));
      __fp16 alu18 = (alu2?((__fp16)(0.0f)):((__fp16)((cast2*((float)(__builtin_bit_cast(signed char, (unsigned char)(val14))))))));
      *((float4*)((data0_7864320+((Lidx0<<5)+alu5)))) = (float4){((float)((alu7+alu8+alu9))),((float)((alu10+alu11+alu12))),((float)((alu13+alu14+alu15))),((float)((alu16+alu17+alu18)))};
    }
  }
}
