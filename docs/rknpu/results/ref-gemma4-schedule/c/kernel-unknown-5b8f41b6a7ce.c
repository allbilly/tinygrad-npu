typedef float float4 __attribute__((aligned(16),ext_vector_type(4)));
void E_65536_4(float* restrict data0_262144, float* restrict data1_24576, float* restrict data2_24576, float* restrict data3_24576, float* restrict data4_24576, float* restrict data5_24576, float* restrict data6_24576, float* restrict data7_24576, float* restrict data8_24576, float* restrict data9_24576, float* restrict data10_24576, float* restrict data11_16384) {
  float4 cast0 = (float4){0.0f,0.0f,0.0f,0.0f};
  for (int Lidx0 = 0; Lidx0 < 65536; Lidx0++) {
    int alu0 = (Lidx0<<2);
    float4 val0 = ((Lidx0<6144)?*((float4*)((data1_24576+alu0))):cast0);
    float4 val1 = (((55295<Lidx0)&(Lidx0<61440))?*((float4*)((data10_24576+(alu0+-221184)))):cast0);
    float4 val2 = ((61439<Lidx0)?*((float4*)((data11_16384+(alu0+-245760)))):cast0);
    float4 val3 = (((6143<Lidx0)&(Lidx0<12288))?*((float4*)((data2_24576+(alu0+-24576)))):cast0);
    float4 val4 = (((12287<Lidx0)&(Lidx0<18432))?*((float4*)((data3_24576+(alu0+-49152)))):cast0);
    float4 val5 = (((18431<Lidx0)&(Lidx0<24576))?*((float4*)((data4_24576+(alu0+-73728)))):cast0);
    float4 val6 = (((24575<Lidx0)&(Lidx0<30720))?*((float4*)((data5_24576+(alu0+-98304)))):cast0);
    float4 val7 = (((30719<Lidx0)&(Lidx0<36864))?*((float4*)((data6_24576+(alu0+-122880)))):cast0);
    float4 val8 = (((36863<Lidx0)&(Lidx0<43008))?*((float4*)((data7_24576+(alu0+-147456)))):cast0);
    float4 val9 = (((43007<Lidx0)&(Lidx0<49152))?*((float4*)((data8_24576+(alu0+-172032)))):cast0);
    float4 val10 = (((49151<Lidx0)&(Lidx0<55296))?*((float4*)((data9_24576+(alu0+-196608)))):cast0);
    *((float4*)((data0_262144+alu0))) = (float4){(val0[0]+val3[0]+val4[0]+val5[0]+val6[0]+val7[0]+val8[0]+val9[0]+val10[0]+val1[0]+val2[0]),(val0[1]+val3[1]+val4[1]+val5[1]+val6[1]+val7[1]+val8[1]+val9[1]+val10[1]+val1[1]+val2[1]),(val0[2]+val3[2]+val4[2]+val5[2]+val6[2]+val7[2]+val8[2]+val9[2]+val10[2]+val1[2]+val2[2]),(val0[3]+val3[3]+val4[3]+val5[3]+val6[3]+val7[3]+val8[3]+val9[3]+val10[3]+val1[3]+val2[3])};
  }
}
