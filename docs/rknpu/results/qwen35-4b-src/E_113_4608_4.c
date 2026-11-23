typedef float float4 __attribute__((aligned(4),ext_vector_type(4)));
void E_113_4608_4(unsigned char* restrict args_40) {
  unsigned long val0 = (*(((unsigned long*)(args_40))+0));
  unsigned long val1 = (*(((unsigned long*)(args_40))+1));
  unsigned long val2 = (*(((unsigned long*)(args_40))+2));
  unsigned long val3 = (*(((unsigned long*)(args_40))+3));
  unsigned long val4 = (*(((unsigned long*)(args_40))+4));
  float4 cast0 = (float4){0.0f,0.0f,0.0f,0.0f};
  for (int Lidx0 = 0; Lidx0 < 113; Lidx0++) {
    _Bool alu0 = (63<Lidx0);
    _Bool alu1 = (Lidx0<64);
    for (int Lidx1 = 0; Lidx1 < 4608; Lidx1++) {
      int alu2 = (Lidx1<<2);
      int alu3 = ((Lidx0*12288)+alu2);
      _Bool alu4 = (Lidx1<3072);
      float4 val5 = ((alu4&alu1)?*((float4*)((((float*)(val1))+alu3))):cast0);
      int alu5 = ((Lidx0*6144)+alu2);
      _Bool alu6 = (3071<Lidx1);
      float4 val6 = ((alu6&alu1)?*((float4*)((((float*)(val2))+(alu5+-12288)))):cast0);
      float4 val7 = ((alu4&alu0)?*((float4*)((((float*)(val3))+(alu3+-786432)))):cast0);
      float4 val8 = ((alu6&alu0)?*((float4*)((((float*)(val4))+(alu5+-405504)))):cast0);
      float alu7 = (alu1?(val5[0]+val6[0]):(val7[0]+val8[0]));
      float alu8 = (alu1?(val5[1]+val6[1]):(val7[1]+val8[1]));
      float alu9 = (alu1?(val5[2]+val6[2]):(val7[2]+val8[2]));
      float alu10 = (alu1?(val5[3]+val6[3]):(val7[3]+val8[3]));
      *((float4*)((((float*)(val0))+((Lidx0*18432)+alu2)))) = (float4){alu7,alu8,alu9,alu10};
    }
  }
}
