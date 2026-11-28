typedef float float2 __attribute__((aligned(4),ext_vector_type(2)));
typedef float float4 __attribute__((aligned(4),ext_vector_type(4)));
void r_128_320_4_6(unsigned char* restrict args_40) {
  unsigned long val0 = (*(((unsigned long*)(args_40))+0));
  unsigned long val1 = (*(((unsigned long*)(args_40))+1));
  unsigned long val2 = (*(((unsigned long*)(args_40))+2));
  unsigned long val3 = (*(((unsigned long*)(args_40))+3));
  unsigned long val4 = (*(((unsigned long*)(args_40))+4));
  for (int Lidx1 = 0; Lidx1 < 128; Lidx1++) {
    int alu0 = (Lidx1*6);
    float2 val5 = (*((float2*)((((float*)(val3))+(alu0+2)))));
    float2 val6 = (*((float2*)((((float*)(val3))+(alu0+4)))));
    float2 val7 = (*((float2*)((((float*)(val3))+alu0))));
    for (int Lidx2 = 0; Lidx2 < 320; Lidx2++) {
      int alu1 = (Lidx2<<2);
      int alu2 = ((Lidx1*1280)+alu1);
      float4 val8 = (*((float4*)((((float*)(val1))+alu2))));
      int alu3 = ((Lidx1*7680)+alu1);
      float4 val9 = (*((float4*)((((float*)(val2))+(alu3+1280)))));
      float4 val10 = (*((float4*)((((float*)(val2))+(alu3+2560)))));
      float4 val11 = (*((float4*)((((float*)(val2))+(alu3+3840)))));
      float4 val12 = (*((float4*)((((float*)(val2))+(alu3+5120)))));
      float4 val13 = (*((float4*)((((float*)(val2))+(alu3+6400)))));
      float4 val14 = (*((float4*)((((float*)(val2))+alu3))));
      float4 val15 = (*((float4*)((((float*)(val4))+alu2))));
      *((float4*)((((float*)(val0))+alu2))) = (float4){(val8[0]+(val14[0]*val7[0])+(val9[0]*val7[1])+(val10[0]*val5[0])+(val11[0]*val5[1])+(val12[0]*val6[0])+(val13[0]*val6[1])+val15[0]),(val8[1]+(val14[1]*val7[0])+(val9[1]*val7[1])+(val10[1]*val5[0])+(val11[1]*val5[1])+(val12[1]*val6[0])+(val13[1]*val6[1])+val15[1]),(val8[2]+(val14[2]*val7[0])+(val9[2]*val7[1])+(val10[2]*val5[0])+(val11[2]*val5[1])+(val12[2]*val6[0])+(val13[2]*val6[1])+val15[2]),(val8[3]+(val14[3]*val7[0])+(val9[3]*val7[1])+(val10[3]*val5[0])+(val11[3]*val5[1])+(val12[3]*val6[0])+(val13[3]*val6[1])+val15[3])};
    }
  }
}
