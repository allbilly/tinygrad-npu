typedef __fp16 __fp164 __attribute__((aligned(8),ext_vector_type(4)));
typedef float float4 __attribute__((aligned(16),ext_vector_type(4)));
void E_28toks2A3529_64_4(float* restrict data0_1146880, float* restrict data1_1146880, float* restrict data2_4480, unsigned char* restrict data3_1024, __fp16* restrict data4_1146880, const int toks_) {
  for (int Lidx0 = 0; Lidx0 < (toks_*35); Lidx0++) {
    float val0 = (*(data2_4480+Lidx0));
    for (int Lidx2 = 0; Lidx2 < 64; Lidx2++) {
      int alu0 = (Lidx2<<4);
      unsigned char val1 = (*(data3_1024+(alu0+1)));
      unsigned char val2 = (*(data3_1024+(alu0+10)));
      unsigned char val3 = (*(data3_1024+(alu0+11)));
      unsigned char val4 = (*(data3_1024+(alu0+12)));
      unsigned char val5 = (*(data3_1024+(alu0+13)));
      unsigned char val6 = (*(data3_1024+(alu0+14)));
      unsigned char val7 = (*(data3_1024+(alu0+15)));
      unsigned char val8 = (*(data3_1024+(alu0+2)));
      unsigned char val9 = (*(data3_1024+(alu0+3)));
      unsigned char val10 = (*(data3_1024+(alu0+4)));
      unsigned char val11 = (*(data3_1024+(alu0+5)));
      unsigned char val12 = (*(data3_1024+(alu0+6)));
      unsigned char val13 = (*(data3_1024+(alu0+7)));
      unsigned char val14 = (*(data3_1024+(alu0+8)));
      unsigned char val15 = (*(data3_1024+(alu0+9)));
      unsigned char val16 = (*(data3_1024+alu0));
      int alu1 = ((Lidx0<<8)+(Lidx2<<2));
      __fp164 val17 = (*((__fp164*)((data4_1146880+alu1))));
      float4 val18 = (*((float4*)((data1_1146880+alu1))));
      float cast0 = ((float)(val17[0]));
      float cast1 = ((float)(val17[1]));
      float cast2 = ((float)(val17[2]));
      float cast3 = ((float)(val17[3]));
      float alu2 = ((cast0!=0.0f)?cast0:0.0f);
      float alu3 = ((cast1!=0.0f)?cast1:0.0f);
      float alu4 = ((cast2!=0.0f)?cast2:0.0f);
      float alu5 = ((cast3!=0.0f)?cast3:0.0f);
      *((float4*)((data0_1146880+alu1))) = (float4){((((val18[0]/val0)*((float)(((__fp16)(__builtin_bit_cast(float, (unsigned int)((((unsigned int)(val16))+(((unsigned int)(val1))<<8u)+(((unsigned int)(val8))<<16u)+(((unsigned int)(val9))<<24u))))))))*0.025515519082546234f)+(alu2*16.0f))*0.7071067690849304f),((((val18[1]/val0)*((float)(((__fp16)(__builtin_bit_cast(float, (unsigned int)((((unsigned int)(val10))+(((unsigned int)(val11))<<8u)+(((unsigned int)(val12))<<16u)+(((unsigned int)(val13))<<24u))))))))*0.025515519082546234f)+(alu3*16.0f))*0.7071067690849304f),((((val18[2]/val0)*((float)(((__fp16)(__builtin_bit_cast(float, (unsigned int)((((unsigned int)(val14))+(((unsigned int)(val15))<<8u)+(((unsigned int)(val2))<<16u)+(((unsigned int)(val3))<<24u))))))))*0.025515519082546234f)+(alu4*16.0f))*0.7071067690849304f),((((val18[3]/val0)*((float)(((__fp16)(__builtin_bit_cast(float, (unsigned int)((((unsigned int)(val4))+(((unsigned int)(val5))<<8u)+(((unsigned int)(val6))<<16u)+(((unsigned int)(val7))<<24u))))))))*0.025515519082546234f)+(alu5*16.0f))*0.7071067690849304f)};
    }
  }
}
