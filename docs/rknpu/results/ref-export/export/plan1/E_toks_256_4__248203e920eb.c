
void E_toks_256_4(float* restrict data0_131072, float* restrict data1_1310720, float* restrict data2_512, unsigned char* restrict data3_1024, const int toks_) {
  for (int Lidx1 = 0; Lidx1 < toks_; Lidx1++) {
    float val0 = (*(data2_512+(Lidx1+128)));
    float val1 = (*(data2_512+(Lidx1+256)));
    float val2 = (*(data2_512+(Lidx1+384)));
    float val3 = (*(data2_512+Lidx1));
    for (int Lidx2 = 0; Lidx2 < 256; Lidx2++) {
      int alu0 = (Lidx2<<2);
      unsigned char val4 = (*(data3_1024+(alu0+1)));
      unsigned char val5 = (*(data3_1024+(alu0+2)));
      unsigned char val6 = (*(data3_1024+(alu0+3)));
      unsigned char val7 = (*(data3_1024+alu0));
      int alu1 = ((Lidx1*10240)+Lidx2);
      float val8 = (*(data1_1310720+(alu1+8192)));
      float val9 = (*(data1_1310720+(alu1+8448)));
      float val10 = (*(data1_1310720+(alu1+8704)));
      float val11 = (*(data1_1310720+(alu1+8960)));
      int alu2 = ((Lidx1<<8)+Lidx2);
      float cast0 = ((float)(((__fp16)(__builtin_bit_cast(float, (unsigned int)((((unsigned int)(val7))+(((unsigned int)(val4))<<8u)+(((unsigned int)(val5))<<16u)+(((unsigned int)(val6))<<24u))))))));
      *(data0_131072+(alu2+32768)) = ((val9/val0)*cast0);
      *(data0_131072+(alu2+65536)) = ((val10/val1)*cast0);
      *(data0_131072+(alu2+98304)) = ((val11/val2)*cast0);
      *(data0_131072+alu2) = ((val8/val3)*cast0);
    }
  }
}
