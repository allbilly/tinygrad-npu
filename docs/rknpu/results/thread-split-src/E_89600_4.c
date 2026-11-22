typedef float float4 __attribute__((aligned(4),ext_vector_type(4)));
void E_89600_4(unsigned char* restrict args_88) {
  unsigned long val0 = (*(((unsigned long*)(args_88))+0));
  unsigned long val1 = (*(((unsigned long*)(args_88))+1));
  unsigned long val2 = (*(((unsigned long*)(args_88))+10));
  unsigned long val3 = (*(((unsigned long*)(args_88))+2));
  unsigned long val4 = (*(((unsigned long*)(args_88))+3));
  unsigned long val5 = (*(((unsigned long*)(args_88))+4));
  unsigned long val6 = (*(((unsigned long*)(args_88))+5));
  unsigned long val7 = (*(((unsigned long*)(args_88))+6));
  unsigned long val8 = (*(((unsigned long*)(args_88))+7));
  unsigned long val9 = (*(((unsigned long*)(args_88))+8));
  unsigned long val10 = (*(((unsigned long*)(args_88))+9));
  float4 cast0 = (float4){0.0f,0.0f,0.0f,0.0f};
  for (int Lidx0 = 0; Lidx0 < 89600; Lidx0++) {
    int alu0 = (Lidx0<<2);
    float4 val11 = (*((float4*)((((float*)(val1))+alu0))));
    int alu1 = (alu0+-327680);
    _Bool alu2 = (81919<Lidx0);
    float4 val12 = (alu2?*((float4*)((((float*)(val2))+alu1))):cast0);
    _Bool alu3 = (Lidx0<40960);
    float4 val13 = (alu3?*((float4*)((((float*)(val3))+alu0))):cast0);
    float4 val14 = (alu3?*((float4*)((((float*)(val4))+alu0))):cast0);
    float4 val15 = (alu3?*((float4*)((((float*)(val5))+alu0))):cast0);
    int alu4 = (alu0+-163840);
    _Bool alu5 = (Lidx0<81920);
    _Bool alu6 = ((40959<Lidx0)&alu5);
    float4 val16 = (alu6?*((float4*)((((float*)(val6))+alu4))):cast0);
    float4 val17 = (alu6?*((float4*)((((float*)(val7))+alu4))):cast0);
    float4 val18 = (alu6?*((float4*)((((float*)(val8))+alu4))):cast0);
    float4 val19 = (alu2?*((float4*)((((float*)(val9))+alu1))):cast0);
    float4 val20 = (alu2?*((float4*)((((float*)(val10))+alu1))):cast0);
    float alu7 = (alu3?(val13[0]+val14[0]+val15[0]):0.0f);
    float alu8 = (alu6?(val16[0]+val17[0]+val18[0]):0.0f);
    float alu9 = (alu5?0.0f:(val19[0]+val20[0]+val12[0]));
    float alu10 = (alu3?(val13[1]+val14[1]+val15[1]):0.0f);
    float alu11 = (alu6?(val16[1]+val17[1]+val18[1]):0.0f);
    float alu12 = (alu5?0.0f:(val19[1]+val20[1]+val12[1]));
    float alu13 = (alu3?(val13[2]+val14[2]+val15[2]):0.0f);
    float alu14 = (alu6?(val16[2]+val17[2]+val18[2]):0.0f);
    float alu15 = (alu5?0.0f:(val19[2]+val20[2]+val12[2]));
    float alu16 = (alu3?(val13[3]+val14[3]+val15[3]):0.0f);
    float alu17 = (alu6?(val16[3]+val17[3]+val18[3]):0.0f);
    float alu18 = (alu5?0.0f:(val19[3]+val20[3]+val12[3]));
    *((float4*)((((float*)(val0))+alu0))) = (float4){(val11[0]+alu7+alu8+alu9),(val11[1]+alu10+alu11+alu12),(val11[2]+alu13+alu14+alu15),(val11[3]+alu16+alu17+alu18)};
  }
}
