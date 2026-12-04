
void E_512_3(float* restrict data0_1536, __fp16* restrict data1_1536) {
  for (int Lidx0 = 0; Lidx0 < 512; Lidx0++) {
    int alu0 = (Lidx0*3);
    int alu1 = (alu0+1);
    __fp16 val0 = (*(data1_1536+alu1));
    int alu2 = (alu0+2);
    __fp16 val1 = (*(data1_1536+alu2));
    __fp16 val2 = (*(data1_1536+alu0));
    *(data0_1536+alu1) = (((float)(val0))*39.191837310791016f);
    *(data0_1536+alu2) = (((float)(val1))*39.191837310791016f);
    *(data0_1536+alu0) = (((float)(val2))*39.191837310791016f);
  }
}
