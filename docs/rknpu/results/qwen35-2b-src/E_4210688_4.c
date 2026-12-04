typedef __fp16 __fp164 __attribute__((aligned(2),ext_vector_type(4)));
void E_4210688_4(unsigned char* restrict args_24) {
  unsigned long val0 = (*(((unsigned long*)(args_24))+0));
  unsigned long val1 = (*(((unsigned long*)(args_24))+1));
  unsigned long val2 = (*(((unsigned long*)(args_24))+2));
  __fp164 cast0 = (__fp164){((__fp16)(0.0f)),((__fp16)(0.0f)),((__fp16)(0.0f)),((__fp16)(0.0f))};
  for (int Lidx0 = 0; Lidx0 < 4210688; Lidx0++) {
    int alu0 = (Lidx0<<2);
    _Bool alu1 = (Lidx0<4194304);
    __fp164 val3 = (alu1?*((__fp164*)((((__fp16*)(val1))+alu0))):cast0);
    __fp164 val4 = ((4194303<Lidx0)?*((__fp164*)((((__fp16*)(val2))+(alu0+-16777216)))):cast0);
    __fp16 alu2 = (alu1?val3[0]:val4[0]);
    __fp16 alu3 = (alu1?val3[1]:val4[1]);
    __fp16 alu4 = (alu1?val3[2]:val4[2]);
    __fp16 alu5 = (alu1?val3[3]:val4[3]);
    *((__fp164*)((((__fp16*)(val0))+alu0))) = (__fp164){alu2,alu3,alu4,alu5};
  }
}
