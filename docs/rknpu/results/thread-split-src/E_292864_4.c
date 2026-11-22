typedef float float4 __attribute__((aligned(4),ext_vector_type(4)));
void E_292864_4(unsigned char* restrict args_48) {
  int val0 = (*(((int*)(args_48))+10));
  unsigned long val1 = (*(((unsigned long*)(args_48))+0));
  unsigned long val2 = (*(((unsigned long*)(args_48))+1));
  unsigned long val3 = (*(((unsigned long*)(args_48))+2));
  unsigned long val4 = (*(((unsigned long*)(args_48))+3));
  unsigned long val5 = (*(((unsigned long*)(args_48))+4));
  float4 cast0 = (float4){0.0f,0.0f,0.0f,0.0f};
  for (int Lidx0 = 0; Lidx0 < 292864; Lidx0++) {
    int alu0 = (Lidx0<<2);
    _Bool alu1 = (Lidx0<6144);
    float4 val6 = ((alu1&(val0!=0))?*((float4*)((((float*)(val2))+alu0))):cast0);
    float4 val7 = (((6143<Lidx0)&(Lidx0<137216))?*((float4*)((((float*)(val3))+(alu0+-24576)))):cast0);
    float4 val8 = (((137215<Lidx0)&(Lidx0<268288))?*((float4*)((((float*)(val4))+(alu0+-548864)))):cast0);
    float4 val9 = ((268287<Lidx0)?*((float4*)((((float*)(val5))+(alu0+-1073152)))):cast0);
    float alu2 = (alu1?0.0f:(val7[0]+val8[0]+val9[0]));
    float alu3 = (alu1?0.0f:(val7[1]+val8[1]+val9[1]));
    float alu4 = (alu1?0.0f:(val7[2]+val8[2]+val9[2]));
    float alu5 = (alu1?0.0f:(val7[3]+val8[3]+val9[3]));
    *((float4*)((((float*)(val1))+alu0))) = (float4){(val6[0]+alu2),(val6[1]+alu3),(val6[2]+alu4),(val6[3]+alu5)};
  }
}
