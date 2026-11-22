typedef float float4 __attribute__((aligned(4),ext_vector_type(4)));
void E_4_35_64_4_4(unsigned char* restrict args_48) {
  unsigned long val0 = (*(((unsigned long*)(args_48))+0));
  unsigned long val1 = (*(((unsigned long*)(args_48))+1));
  unsigned long val2 = (*(((unsigned long*)(args_48))+2));
  unsigned long val3 = (*(((unsigned long*)(args_48))+3));
  unsigned long val4 = (*(((unsigned long*)(args_48))+4));
  unsigned long val5 = (*(((unsigned long*)(args_48))+5));
  float4 cast0 = (float4){0.0f,0.0f,0.0f,0.0f};
  for (int Lidx0 = 0; Lidx0 < 4; Lidx0++) {
    for (int Lidx1 = 0; Lidx1 < 35; Lidx1++) {
      float4 val6 = (*((float4*)((((float*)(val4))+((Lidx0*140)+(Lidx1<<2))))));
      _Bool alu0 = (31<Lidx1);
      _Bool alu1 = (Lidx1<16);
      _Bool alu2 = ((15<Lidx1)&(Lidx1<32));
      for (int Lidx2 = 0; Lidx2 < 64; Lidx2++) {
        int alu3 = (Lidx2<<4);
        unsigned char val7 = (*(((unsigned char*)(val5))+(alu3+1)));
        unsigned char val8 = (*(((unsigned char*)(val5))+(alu3+10)));
        unsigned char val9 = (*(((unsigned char*)(val5))+(alu3+11)));
        unsigned char val10 = (*(((unsigned char*)(val5))+(alu3+12)));
        unsigned char val11 = (*(((unsigned char*)(val5))+(alu3+13)));
        unsigned char val12 = (*(((unsigned char*)(val5))+(alu3+14)));
        unsigned char val13 = (*(((unsigned char*)(val5))+(alu3+15)));
        unsigned char val14 = (*(((unsigned char*)(val5))+(alu3+2)));
        unsigned char val15 = (*(((unsigned char*)(val5))+(alu3+3)));
        unsigned char val16 = (*(((unsigned char*)(val5))+(alu3+4)));
        unsigned char val17 = (*(((unsigned char*)(val5))+(alu3+5)));
        unsigned char val18 = (*(((unsigned char*)(val5))+(alu3+6)));
        unsigned char val19 = (*(((unsigned char*)(val5))+(alu3+7)));
        unsigned char val20 = (*(((unsigned char*)(val5))+(alu3+8)));
        unsigned char val21 = (*(((unsigned char*)(val5))+(alu3+9)));
        unsigned char val22 = (*(((unsigned char*)(val5))+alu3));
        int alu4 = (Lidx2<<2);
        int alu5 = ((Lidx0<<8)+alu4+(Lidx1*40960));
        float4 val23 = (alu1?*((float4*)((((float*)(val1))+(alu5+18432)))):cast0);
        float4 val24 = (alu1?*((float4*)((((float*)(val1))+(alu5+28672)))):cast0);
        float4 val25 = (alu1?*((float4*)((((float*)(val1))+(alu5+38912)))):cast0);
        float4 val26 = (alu1?*((float4*)((((float*)(val1))+(alu5+8192)))):cast0);
        float4 val27 = (alu2?*((float4*)((((float*)(val2))+(alu5+-616448)))):cast0);
        float4 val28 = (alu2?*((float4*)((((float*)(val2))+(alu5+-626688)))):cast0);
        float4 val29 = (alu2?*((float4*)((((float*)(val2))+(alu5+-636928)))):cast0);
        float4 val30 = (alu2?*((float4*)((((float*)(val2))+(alu5+-647168)))):cast0);
        float4 val31 = (alu0?*((float4*)((((float*)(val3))+(alu5+-1271808)))):cast0);
        float4 val32 = (alu0?*((float4*)((((float*)(val3))+(alu5+-1282048)))):cast0);
        float4 val33 = (alu0?*((float4*)((((float*)(val3))+(alu5+-1292288)))):cast0);
        float4 val34 = (alu0?*((float4*)((((float*)(val3))+(alu5+-1302528)))):cast0);
        float cast1 = ((float)(((__fp16)(__builtin_bit_cast(float, (unsigned int)((((unsigned int)(val10))+(((unsigned int)(val11))<<8u)+(((unsigned int)(val12))<<16u)+(((unsigned int)(val13))<<24u))))))));
        float cast2 = ((float)(((__fp16)(__builtin_bit_cast(float, (unsigned int)((((unsigned int)(val16))+(((unsigned int)(val17))<<8u)+(((unsigned int)(val18))<<16u)+(((unsigned int)(val19))<<24u))))))));
        float cast3 = ((float)(((__fp16)(__builtin_bit_cast(float, (unsigned int)((((unsigned int)(val20))+(((unsigned int)(val21))<<8u)+(((unsigned int)(val8))<<16u)+(((unsigned int)(val9))<<24u))))))));
        float cast4 = ((float)(((__fp16)(__builtin_bit_cast(float, (unsigned int)((((unsigned int)(val22))+(((unsigned int)(val7))<<8u)+(((unsigned int)(val14))<<16u)+(((unsigned int)(val15))<<24u))))))));
        int alu6 = ((Lidx1<<10)+alu4+(Lidx0*35840));
        *((float4*)((((float*)(val0))+(alu6+256)))) = (float4){(((val23[0]+val29[0]+val33[0])/val6[1])*cast4),(((val23[1]+val29[1]+val33[1])/val6[1])*cast2),(((val23[2]+val29[2]+val33[2])/val6[1])*cast3),(((val23[3]+val29[3]+val33[3])/val6[1])*cast1)};
        *((float4*)((((float*)(val0))+(alu6+512)))) = (float4){(((val24[0]+val28[0]+val32[0])/val6[2])*cast4),(((val24[1]+val28[1]+val32[1])/val6[2])*cast2),(((val24[2]+val28[2]+val32[2])/val6[2])*cast3),(((val24[3]+val28[3]+val32[3])/val6[2])*cast1)};
        *((float4*)((((float*)(val0))+(alu6+768)))) = (float4){(((val25[0]+val27[0]+val31[0])/val6[3])*cast4),(((val25[1]+val27[1]+val31[1])/val6[3])*cast2),(((val25[2]+val27[2]+val31[2])/val6[3])*cast3),(((val25[3]+val27[3]+val31[3])/val6[3])*cast1)};
        *((float4*)((((float*)(val0))+alu6))) = (float4){(((val26[0]+val30[0]+val34[0])/val6[0])*cast4),(((val26[1]+val30[1]+val34[1])/val6[0])*cast2),(((val26[2]+val30[2]+val34[2])/val6[0])*cast3),(((val26[3]+val30[3]+val34[3])/val6[0])*cast1)};
      }
    }
  }
}
