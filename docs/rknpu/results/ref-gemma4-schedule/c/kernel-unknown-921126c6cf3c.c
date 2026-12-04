
void E_512_3(float* restrict data0_1536, float* restrict data1_1536, float* restrict data2_1536, float* restrict data3_1536, float* restrict data4_1536, float* restrict data5_1, __fp16* restrict data6_1536) {
  float val0 = (*(data5_1+0));
  for (int Lidx0 = 0; Lidx0 < 512; Lidx0++) {
    int alu0 = (Lidx0*3);
    int alu1 = (alu0+1);
    __fp16 val1 = (*(data6_1536+alu1));
    int alu2 = (alu0+2);
    __fp16 val2 = (*(data6_1536+alu2));
    __fp16 val3 = (*(data6_1536+alu0));
    float val4 = (*(data1_1536+alu1));
    float val5 = (*(data1_1536+alu2));
    float val6 = (*(data1_1536+alu0));
    float val7 = (*(data2_1536+alu1));
    float val8 = (*(data2_1536+alu2));
    float val9 = (*(data2_1536+alu0));
    float val10 = (*(data3_1536+alu1));
    float val11 = (*(data3_1536+alu2));
    float val12 = (*(data3_1536+alu0));
    float val13 = (*(data4_1536+alu1));
    float val14 = (*(data4_1536+alu2));
    float val15 = (*(data4_1536+alu0));
    *(data0_1536+alu1) = (val4+(((val7+val10+val13)/val0)*((float)(val1))));
    *(data0_1536+alu2) = (val5+(((val8+val11+val14)/val0)*((float)(val2))));
    *(data0_1536+alu0) = (val6+(((val9+val12+val15)/val0)*((float)(val3))));
  }
}
