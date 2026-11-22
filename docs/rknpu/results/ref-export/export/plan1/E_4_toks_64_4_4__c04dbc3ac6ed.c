typedef float float4 __attribute__((aligned(16),ext_vector_type(4)));
void E_4_toks_64_4_4(float* restrict data0_524288, float* restrict data1_1310720, float* restrict data2_2048, unsigned char* restrict data3_1024, const int toks_) {
  for (int Lidx0 = 0; Lidx0 < 4; Lidx0++) {
    for (int Lidx1 = 0; Lidx1 < toks_; Lidx1++) {
      int alu0 = ((Lidx0<<9)+Lidx1);
      float val0 = (*(data2_2048+(alu0+128)));
      float val1 = (*(data2_2048+(alu0+256)));
      float val2 = (*(data2_2048+(alu0+384)));
      float val3 = (*(data2_2048+alu0));
      for (int Lidx2 = 0; Lidx2 < 64; Lidx2++) {
        int alu1 = (Lidx2<<4);
        unsigned char val4 = (*(data3_1024+(alu1+1)));
        unsigned char val5 = (*(data3_1024+(alu1+10)));
        unsigned char val6 = (*(data3_1024+(alu1+11)));
        unsigned char val7 = (*(data3_1024+(alu1+12)));
        unsigned char val8 = (*(data3_1024+(alu1+13)));
        unsigned char val9 = (*(data3_1024+(alu1+14)));
        unsigned char val10 = (*(data3_1024+(alu1+15)));
        unsigned char val11 = (*(data3_1024+(alu1+2)));
        unsigned char val12 = (*(data3_1024+(alu1+3)));
        unsigned char val13 = (*(data3_1024+(alu1+4)));
        unsigned char val14 = (*(data3_1024+(alu1+5)));
        unsigned char val15 = (*(data3_1024+(alu1+6)));
        unsigned char val16 = (*(data3_1024+(alu1+7)));
        unsigned char val17 = (*(data3_1024+(alu1+8)));
        unsigned char val18 = (*(data3_1024+(alu1+9)));
        unsigned char val19 = (*(data3_1024+alu1));
        int alu2 = (Lidx2<<2);
        int alu3 = ((Lidx0<<11)+alu2+(Lidx1*10240));
        float4 val20 = (*((float4*)((data1_1310720+(alu3+1024)))));
        float4 val21 = (*((float4*)((data1_1310720+(alu3+1536)))));
        float4 val22 = (*((float4*)((data1_1310720+(alu3+512)))));
        float4 val23 = (*((float4*)((data1_1310720+alu3))));
        float cast0 = ((float)(((__fp16)(__builtin_bit_cast(float, (unsigned int)((((unsigned int)(val7))+(((unsigned int)(val8))<<8u)+(((unsigned int)(val9))<<16u)+(((unsigned int)(val10))<<24u))))))));
        float cast1 = ((float)(((__fp16)(__builtin_bit_cast(float, (unsigned int)((((unsigned int)(val13))+(((unsigned int)(val14))<<8u)+(((unsigned int)(val15))<<16u)+(((unsigned int)(val16))<<24u))))))));
        float cast2 = ((float)(((__fp16)(__builtin_bit_cast(float, (unsigned int)((((unsigned int)(val17))+(((unsigned int)(val18))<<8u)+(((unsigned int)(val5))<<16u)+(((unsigned int)(val6))<<24u))))))));
        float cast3 = ((float)(((__fp16)(__builtin_bit_cast(float, (unsigned int)((((unsigned int)(val19))+(((unsigned int)(val4))<<8u)+(((unsigned int)(val11))<<16u)+(((unsigned int)(val12))<<24u))))))));
        int alu4 = ((Lidx1<<8)+alu2+(Lidx0<<17));
        *((float4*)((data0_524288+(alu4+32768)))) = (float4){((val22[0]/val0)*cast3),((val22[1]/val0)*cast1),((val22[2]/val0)*cast2),((val22[3]/val0)*cast0)};
        *((float4*)((data0_524288+(alu4+65536)))) = (float4){((val20[0]/val1)*cast3),((val20[1]/val1)*cast1),((val20[2]/val1)*cast2),((val20[3]/val1)*cast0)};
        *((float4*)((data0_524288+(alu4+98304)))) = (float4){((val21[0]/val2)*cast3),((val21[1]/val2)*cast1),((val21[2]/val2)*cast2),((val21[3]/val2)*cast0)};
        *((float4*)((data0_524288+alu4))) = (float4){((val23[0]/val3)*cast3),((val23[1]/val3)*cast1),((val23[2]/val3)*cast2),((val23[3]/val3)*cast0)};
      }
    }
  }
}
