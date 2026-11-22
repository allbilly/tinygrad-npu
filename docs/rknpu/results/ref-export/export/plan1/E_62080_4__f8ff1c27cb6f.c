typedef float float4 __attribute__((aligned(16),ext_vector_type(4)));
void E_62080_4(float* restrict data0_248320, float* restrict data1_24384, float* restrict data2_24384, float* restrict data3_24384, float* restrict data4_24384, float* restrict data5_24384, float* restrict data6_24384, float* restrict data7_24384, float* restrict data8_24384, float* restrict data9_24384, float* restrict data10_24384, float* restrict data11_4480) {
  float4 cast0 = (float4){0.0f,0.0f,0.0f,0.0f};
  for (int Lidx0 = 0; Lidx0 < 62080; Lidx0++) {
    int alu0 = (Lidx0<<2);
    float4 val0 = ((Lidx0<6096)?*((float4*)((data1_24384+alu0))):cast0);
    float4 val1 = (((54863<Lidx0)&(Lidx0<60960))?*((float4*)((data10_24384+(alu0+-219456)))):cast0);
    float4 val2 = ((60959<Lidx0)?*((float4*)((data11_4480+(alu0+-243840)))):cast0);
    float4 val3 = (((6095<Lidx0)&(Lidx0<12192))?*((float4*)((data2_24384+(alu0+-24384)))):cast0);
    float4 val4 = (((12191<Lidx0)&(Lidx0<18288))?*((float4*)((data3_24384+(alu0+-48768)))):cast0);
    float4 val5 = (((18287<Lidx0)&(Lidx0<24384))?*((float4*)((data4_24384+(alu0+-73152)))):cast0);
    float4 val6 = (((24383<Lidx0)&(Lidx0<30480))?*((float4*)((data5_24384+(alu0+-97536)))):cast0);
    float4 val7 = (((30479<Lidx0)&(Lidx0<36576))?*((float4*)((data6_24384+(alu0+-121920)))):cast0);
    float4 val8 = (((36575<Lidx0)&(Lidx0<42672))?*((float4*)((data7_24384+(alu0+-146304)))):cast0);
    float4 val9 = (((42671<Lidx0)&(Lidx0<48768))?*((float4*)((data8_24384+(alu0+-170688)))):cast0);
    float4 val10 = (((48767<Lidx0)&(Lidx0<54864))?*((float4*)((data9_24384+(alu0+-195072)))):cast0);
    *((float4*)((data0_248320+alu0))) = (float4){(val0[0]+val3[0]+val4[0]+val5[0]+val6[0]+val7[0]+val8[0]+val9[0]+val10[0]+val1[0]+val2[0]),(val0[1]+val3[1]+val4[1]+val5[1]+val6[1]+val7[1]+val8[1]+val9[1]+val10[1]+val1[1]+val2[1]),(val0[2]+val3[2]+val4[2]+val5[2]+val6[2]+val7[2]+val8[2]+val9[2]+val10[2]+val1[2]+val2[2]),(val0[3]+val3[3]+val4[3]+val5[3]+val6[3]+val7[3]+val8[3]+val9[3]+val10[3]+val1[3]+val2[3])};
  }
}
