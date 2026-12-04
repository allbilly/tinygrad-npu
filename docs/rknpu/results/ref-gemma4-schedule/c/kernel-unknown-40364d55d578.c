
void E_512_3(float* restrict data0_1536, float* restrict data1_1536, float* restrict data2_1536, float* restrict data3_1, __fp16* restrict data4_1536, __fp16* restrict data5_1) {
  __fp16 val0 = (*(data5_1+0));
  float val1 = (*(data3_1+0));
  float cast0 = ((float)(val0));
  for (int Lidx0 = 0; Lidx0 < 512; Lidx0++) {
    int alu0 = (Lidx0*3);
    int alu1 = (alu0+1);
    __fp16 val2 = (*(data4_1536+alu1));
    int alu2 = (alu0+2);
    __fp16 val3 = (*(data4_1536+alu2));
    __fp16 val4 = (*(data4_1536+alu0));
    float val5 = (*(data1_1536+alu1));
    float val6 = (*(data1_1536+alu2));
    float val7 = (*(data1_1536+alu0));
    float val8 = (*(data2_1536+alu1));
    float val9 = (*(data2_1536+alu2));
    float val10 = (*(data2_1536+alu0));
    *(data0_1536+alu1) = ((val5+((val8/val1)*((float)(val2))))*cast0);
    *(data0_1536+alu2) = ((val6+((val9/val1)*((float)(val3))))*cast0);
    *(data0_1536+alu0) = ((val7+((val10/val1)*((float)(val4))))*cast0);
  }
}
