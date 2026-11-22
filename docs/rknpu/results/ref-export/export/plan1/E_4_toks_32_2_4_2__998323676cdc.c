
void E_4_toks_32_2_4_2(__fp16* restrict data0_1048576, float* restrict data1_131072, float* restrict data2_32768, float* restrict data3_1310720, const int start_pos_, const int toks_) {
  for (int Lidx1 = 0; Lidx1 < 4; Lidx1++) {
    for (int Lidx2 = 0; Lidx2 < toks_; Lidx2++) {
      int alu0 = (start_pos_+Lidx2);
      int alu1 = (Lidx2<<8);
      for (int Lidx3_1 = 0; Lidx3_1 < 32; Lidx3_1++) {
        int alu2 = (alu1+Lidx3_1+(Lidx1<<15));
        float val0 = (*(data1_131072+(alu2+128)));
        float val1 = (*(data1_131072+(alu2+160)));
        float val2 = (*(data1_131072+(alu2+192)));
        float val3 = (*(data1_131072+(alu2+224)));
        float val4 = (*(data1_131072+(alu2+32)));
        float val5 = (*(data1_131072+(alu2+64)));
        float val6 = (*(data1_131072+(alu2+96)));
        float val7 = (*(data1_131072+alu2));
        int alu3 = (((alu0&511)<<6)+Lidx3_1);
        float val8 = (*(data2_32768+(alu3+32)));
        float val9 = (*(data2_32768+alu3));
        int alu4 = ((Lidx1<<8)+Lidx3_1+(Lidx2*10240));
        float val10 = (*(data3_1310720+(alu4+9216)));
        float val11 = (*(data3_1310720+(alu4+9248)));
        float val12 = (*(data3_1310720+(alu4+9280)));
        float val13 = (*(data3_1310720+(alu4+9312)));
        float val14 = (*(data3_1310720+(alu4+9344)));
        float val15 = (*(data3_1310720+(alu4+9376)));
        float val16 = (*(data3_1310720+(alu4+9408)));
        float val17 = (*(data3_1310720+(alu4+9440)));
        int alu5 = ((start_pos_<<8)+alu1+(Lidx1<<17)+Lidx3_1);
        int alu6 = ((((alu0+(Lidx1<<9)+2048)&4095)<<8)+Lidx3_1);
        *(data0_1048576+(alu5+128)) = ((__fp16)(val0));
        *(data0_1048576+(alu5+160)) = ((__fp16)(val1));
        *(data0_1048576+(alu5+192)) = ((__fp16)(val2));
        *(data0_1048576+(alu5+224)) = ((__fp16)(val3));
        *(data0_1048576+(alu5+32)) = ((__fp16)(((val4*val9)+(val7*val8))));
        *(data0_1048576+(alu5+64)) = ((__fp16)(val5));
        *(data0_1048576+(alu5+96)) = ((__fp16)(val6));
        *(data0_1048576+alu5) = ((__fp16)(((val7*val9)-(val4*val8))));
        *(data0_1048576+(alu6+128)) = ((__fp16)(val14));
        *(data0_1048576+(alu6+160)) = ((__fp16)(val15));
        *(data0_1048576+(alu6+192)) = ((__fp16)(val16));
        *(data0_1048576+(alu6+224)) = ((__fp16)(val17));
        *(data0_1048576+(alu6+32)) = ((__fp16)(val11));
        *(data0_1048576+(alu6+64)) = ((__fp16)(val12));
        *(data0_1048576+(alu6+96)) = ((__fp16)(val13));
        *(data0_1048576+alu6) = ((__fp16)(val10));
      }
    }
  }
}
