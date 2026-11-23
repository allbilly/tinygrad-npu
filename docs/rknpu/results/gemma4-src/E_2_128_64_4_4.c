typedef float float4 __attribute__((aligned(4),ext_vector_type(4)));
void E_2_128_64_4_4(unsigned char* restrict args_48) {
  int val0 = (*(((int*)(args_48))+10));
  unsigned long val1 = (*(((unsigned long*)(args_48))+0));
  unsigned long val2 = (*(((unsigned long*)(args_48))+1));
  unsigned long val3 = (*(((unsigned long*)(args_48))+2));
  unsigned long val4 = (*(((unsigned long*)(args_48))+3));
  unsigned long val5 = (*(((unsigned long*)(args_48))+4));
  for (int Lidx0 = 0; Lidx0 < 2; Lidx0++) {
    for (int Lidx1 = 0; Lidx1 < 128; Lidx1++) {
      int alu0 = ((Lidx0<<9)+Lidx1);
      float val6 = (*(((float*)(val3))+(alu0+128)));
      float val7 = (*(((float*)(val3))+(alu0+256)));
      float val8 = (*(((float*)(val3))+(alu0+384)));
      float val9 = (*(((float*)(val3))+alu0));
      for (int Lidx2 = 0; Lidx2 < 64; Lidx2++) {
        int alu1 = (Lidx2<<2);
        int alu2 = ((Lidx0<<11)+alu1+(Lidx1*5120));
        float4 val10 = (*((float4*)((((float*)(val2))+(alu2+1024)))));
        float4 val11 = (*((float4*)((((float*)(val2))+(alu2+1280)))));
        float4 val12 = (*((float4*)((((float*)(val2))+(alu2+1536)))));
        float4 val13 = (*((float4*)((((float*)(val2))+(alu2+1792)))));
        float4 val14 = (*((float4*)((((float*)(val2))+(alu2+256)))));
        float4 val15 = (*((float4*)((((float*)(val2))+(alu2+512)))));
        float4 val16 = (*((float4*)((((float*)(val2))+(alu2+768)))));
        float4 val17 = (*((float4*)((((float*)(val2))+alu2))));
        float4 val18 = (*((float4*)((((float*)(val4))+(alu1+256)))));
        float4 val19 = (*((float4*)((((float*)(val4))+alu1))));
        int alu3 = ((((val0+Lidx1)&511)<<9)+alu1);
        float4 val20 = (*((float4*)((((float*)(val5))+(alu3+256)))));
        float4 val21 = (*((float4*)((((float*)(val5))+alu3))));
        int alu4 = ((Lidx1<<8)+alu1+(Lidx0<<17));
        *((float4*)((((float*)(val1))+(alu4+32768)))) = (float4){(((val15[0]/val6)*val19[0]*val21[0])-((val16[0]/val6)*val18[0]*val20[0])),(((val15[1]/val6)*val19[1]*val21[1])-((val16[1]/val6)*val18[1]*val20[1])),(((val15[2]/val6)*val19[2]*val21[2])-((val16[2]/val6)*val18[2]*val20[2])),(((val15[3]/val6)*val19[3]*val21[3])-((val16[3]/val6)*val18[3]*val20[3]))};
        *((float4*)((((float*)(val1))+(alu4+65536)))) = (float4){(((val10[0]/val7)*val19[0]*val21[0])-((val11[0]/val7)*val18[0]*val20[0])),(((val10[1]/val7)*val19[1]*val21[1])-((val11[1]/val7)*val18[1]*val20[1])),(((val10[2]/val7)*val19[2]*val21[2])-((val11[2]/val7)*val18[2]*val20[2])),(((val10[3]/val7)*val19[3]*val21[3])-((val11[3]/val7)*val18[3]*val20[3]))};
        *((float4*)((((float*)(val1))+(alu4+98304)))) = (float4){(((val12[0]/val8)*val19[0]*val21[0])-((val13[0]/val8)*val18[0]*val20[0])),(((val12[1]/val8)*val19[1]*val21[1])-((val13[1]/val8)*val18[1]*val20[1])),(((val12[2]/val8)*val19[2]*val21[2])-((val13[2]/val8)*val18[2]*val20[2])),(((val12[3]/val8)*val19[3]*val21[3])-((val13[3]/val8)*val18[3]*val20[3]))};
        *((float4*)((((float*)(val1))+alu4))) = (float4){(((val17[0]/val9)*val19[0]*val21[0])-((val14[0]/val9)*val18[0]*val20[0])),(((val17[1]/val9)*val19[1]*val21[1])-((val14[1]/val9)*val18[1]*val20[1])),(((val17[2]/val9)*val19[2]*val21[2])-((val14[2]/val9)*val18[2]*val20[2])),(((val17[3]/val9)*val19[3]*val21[3])-((val14[3]/val9)*val18[3]*val20[3]))};
      }
    }
  }
}
