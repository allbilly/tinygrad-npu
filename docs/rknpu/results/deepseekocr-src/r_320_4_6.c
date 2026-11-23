typedef float float4 __attribute__((aligned(4),ext_vector_type(4)));
typedef float float2 __attribute__((aligned(4),ext_vector_type(2)));
void r_320_4_6(unsigned char* restrict args_48) {
  unsigned long val0 = (*(((unsigned long*)(args_48))+0));
  unsigned long val1 = (*(((unsigned long*)(args_48))+1));
  unsigned long val2 = (*(((unsigned long*)(args_48))+2));
  unsigned long val3 = (*(((unsigned long*)(args_48))+3));
  unsigned long val4 = (*(((unsigned long*)(args_48))+4));
  unsigned long val5 = (*(((unsigned long*)(args_48))+5));
  float4 val6 = (*((float4*)((((float*)(val4))+0))));
  float2 val7 = (*((float2*)((((float*)(val4))+4))));
  for (int Lidx1 = 0; Lidx1 < 320; Lidx1++) {
    int alu0 = (Lidx1<<2);
    float4 val8 = (*((float4*)((((float*)(val1))+alu0))));
    float4 val9 = (*((float4*)((((float*)(val2))+alu0))));
    float4 val10 = (*((float4*)((((float*)(val3))+(alu0+1280)))));
    float4 val11 = (*((float4*)((((float*)(val3))+(alu0+2560)))));
    float4 val12 = (*((float4*)((((float*)(val3))+(alu0+3840)))));
    float4 val13 = (*((float4*)((((float*)(val3))+(alu0+5120)))));
    float4 val14 = (*((float4*)((((float*)(val3))+(alu0+6400)))));
    float4 val15 = (*((float4*)((((float*)(val3))+alu0))));
    float4 val16 = (*((float4*)((((float*)(val5))+alu0))));
    *((float4*)((((float*)(val0))+alu0))) = (float4){(val8[0]+val9[0]+(val15[0]*val6[0])+(val10[0]*val6[1])+(val11[0]*val6[2])+(val12[0]*val6[3])+(val13[0]*val7[0])+(val14[0]*val7[1])+val16[0]),(val8[1]+val9[1]+(val15[1]*val6[0])+(val10[1]*val6[1])+(val11[1]*val6[2])+(val12[1]*val6[3])+(val13[1]*val7[0])+(val14[1]*val7[1])+val16[1]),(val8[2]+val9[2]+(val15[2]*val6[0])+(val10[2]*val6[1])+(val11[2]*val6[2])+(val12[2]*val6[3])+(val13[2]*val7[0])+(val14[2]*val7[1])+val16[2]),(val8[3]+val9[3]+(val15[3]*val6[0])+(val10[3]*val6[1])+(val11[3]*val6[2])+(val12[3]*val6[3])+(val13[3]*val7[0])+(val14[3]*val7[1])+val16[3])};
  }
}
