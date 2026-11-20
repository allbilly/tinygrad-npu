static __attribute__((always_inline)) unsigned int rk_pack_load4(const unsigned char *p){ unsigned int v; __builtin_memcpy(&v, p, 4); return v; }
typedef float float4 __attribute__((aligned(4),ext_vector_type(4)));

typedef void rk_fn_t(void **, int, int);
typedef int rk_dispatch_t(rk_fn_t *, void **, int);

/* --- 4-way split over Lidx1 of 16 iterations, dispatched through librkpool --- */
/* CPUProgram jumps to offset 0, so the ENTRY must be the first definition emitted.
   Putting _group first makes every call execute _group with a garbage group index: it runs one
   quarter of the work and never reaches the pool. That is measured, not hypothetical. */
static void r_16_32_4_part(unsigned char *restrict args_24, int group);
static void r_16_32_4_group(void **ctx, int unused, int group);
void r_16_32_4(unsigned char *restrict args_24) {
  void *ctx[1];
  ctx[0] = (void *)args_24;
  /* The target must be loaded from memory. A materialised constant call never reaches the
     pool through jit_loader (measured: returns nonzero, fallback runs, no speedup), while this
     volatile round-trip does (measured: rc=0 and the workers write the output). */
  volatile unsigned long target[2];
  target[0] = 547714762972ULL >> 32; target[1] = 547714762972ULL & 0xFFFFFFFFUL;
  unsigned long addr = (target[0] << 32) | target[1];
  rk_dispatch_t *fp = (rk_dispatch_t *)addr;
  if (fp(r_16_32_4_group, ctx, 4) != 0)
    for (int g = 0; g < 4; g++) r_16_32_4_part(args_24, g);
}
static void r_16_32_4_group(void **ctx, int unused, int group) {
  (void)unused;
  r_16_32_4_part((unsigned char *)ctx[0], group);
}
static void r_16_32_4_part(unsigned char *restrict args_24, int group) {
  float buf0[1];
  unsigned long val0 = (*(((unsigned long*)(args_24))+0));
  unsigned long val1 = (*(((unsigned long*)(args_24))+1));
  unsigned long val2 = (*(((unsigned long*)(args_24))+2));
  for (int Lidx1 = 16 * group / 4; Lidx1 < 16 * (group + 1) / 4; Lidx1++) {
    *(buf0+0) = 0.0f;
    for (int Lidx0 = 0; Lidx0 < 32; Lidx0++) {
      int alu1 = ((Lidx0<<6)+(Lidx1<<11));
      unsigned char val3 = (*(((unsigned char*)(val2))+(alu1+1)));
      unsigned char val4 = (*(((unsigned char*)(val2))+(alu1+10)));
      unsigned char val5 = (*(((unsigned char*)(val2))+(alu1+11)));
      unsigned char val6 = (*(((unsigned char*)(val2))+(alu1+12)));
      unsigned char val7 = (*(((unsigned char*)(val2))+(alu1+13)));
      unsigned char val8 = (*(((unsigned char*)(val2))+(alu1+14)));
      unsigned char val9 = (*(((unsigned char*)(val2))+(alu1+15)));
      unsigned char val10 = (*(((unsigned char*)(val2))+(alu1+16)));
      unsigned char val11 = (*(((unsigned char*)(val2))+(alu1+17)));
      unsigned char val12 = (*(((unsigned char*)(val2))+(alu1+18)));
      unsigned char val13 = (*(((unsigned char*)(val2))+(alu1+19)));
      unsigned char val14 = (*(((unsigned char*)(val2))+(alu1+2)));
      unsigned char val15 = (*(((unsigned char*)(val2))+(alu1+20)));
      unsigned char val16 = (*(((unsigned char*)(val2))+(alu1+21)));
      unsigned char val17 = (*(((unsigned char*)(val2))+(alu1+22)));
      unsigned char val18 = (*(((unsigned char*)(val2))+(alu1+23)));
      unsigned char val19 = (*(((unsigned char*)(val2))+(alu1+24)));
      unsigned char val20 = (*(((unsigned char*)(val2))+(alu1+25)));
      unsigned char val21 = (*(((unsigned char*)(val2))+(alu1+26)));
      unsigned char val22 = (*(((unsigned char*)(val2))+(alu1+27)));
      unsigned char val23 = (*(((unsigned char*)(val2))+(alu1+28)));
      unsigned char val24 = (*(((unsigned char*)(val2))+(alu1+29)));
      unsigned char val25 = (*(((unsigned char*)(val2))+(alu1+3)));
      unsigned char val26 = (*(((unsigned char*)(val2))+(alu1+30)));
      unsigned char val27 = (*(((unsigned char*)(val2))+(alu1+31)));
      unsigned char val28 = (*(((unsigned char*)(val2))+(alu1+32)));
      unsigned char val29 = (*(((unsigned char*)(val2))+(alu1+33)));
      unsigned char val30 = (*(((unsigned char*)(val2))+(alu1+34)));
      unsigned char val31 = (*(((unsigned char*)(val2))+(alu1+35)));
      unsigned char val32 = (*(((unsigned char*)(val2))+(alu1+36)));
      unsigned char val33 = (*(((unsigned char*)(val2))+(alu1+37)));
      unsigned char val34 = (*(((unsigned char*)(val2))+(alu1+38)));
      unsigned char val35 = (*(((unsigned char*)(val2))+(alu1+39)));
      unsigned char val36 = (*(((unsigned char*)(val2))+(alu1+4)));
      unsigned char val37 = (*(((unsigned char*)(val2))+(alu1+40)));
      unsigned char val38 = (*(((unsigned char*)(val2))+(alu1+41)));
      unsigned char val39 = (*(((unsigned char*)(val2))+(alu1+42)));
      unsigned char val40 = (*(((unsigned char*)(val2))+(alu1+43)));
      unsigned char val41 = (*(((unsigned char*)(val2))+(alu1+44)));
      unsigned char val42 = (*(((unsigned char*)(val2))+(alu1+45)));
      unsigned char val43 = (*(((unsigned char*)(val2))+(alu1+46)));
      unsigned char val44 = (*(((unsigned char*)(val2))+(alu1+47)));
      unsigned char val45 = (*(((unsigned char*)(val2))+(alu1+48)));
      unsigned char val46 = (*(((unsigned char*)(val2))+(alu1+49)));
      unsigned char val47 = (*(((unsigned char*)(val2))+(alu1+5)));
      unsigned char val48 = (*(((unsigned char*)(val2))+(alu1+50)));
      unsigned char val49 = (*(((unsigned char*)(val2))+(alu1+51)));
      unsigned char val50 = (*(((unsigned char*)(val2))+(alu1+52)));
      unsigned char val51 = (*(((unsigned char*)(val2))+(alu1+53)));
      unsigned char val52 = (*(((unsigned char*)(val2))+(alu1+54)));
      unsigned char val53 = (*(((unsigned char*)(val2))+(alu1+55)));
      unsigned char val54 = (*(((unsigned char*)(val2))+(alu1+56)));
      unsigned char val55 = (*(((unsigned char*)(val2))+(alu1+57)));
      unsigned char val56 = (*(((unsigned char*)(val2))+(alu1+58)));
      unsigned char val57 = (*(((unsigned char*)(val2))+(alu1+59)));
      unsigned char val58 = (*(((unsigned char*)(val2))+(alu1+6)));
      unsigned char val59 = (*(((unsigned char*)(val2))+(alu1+60)));
      unsigned char val60 = (*(((unsigned char*)(val2))+(alu1+61)));
      unsigned char val61 = (*(((unsigned char*)(val2))+(alu1+62)));
      unsigned char val62 = (*(((unsigned char*)(val2))+(alu1+63)));
      unsigned char val63 = (*(((unsigned char*)(val2))+(alu1+7)));
      unsigned char val64 = (*(((unsigned char*)(val2))+(alu1+8)));
      unsigned char val65 = (*(((unsigned char*)(val2))+(alu1+9)));
      unsigned char val66 = (*(((unsigned char*)(val2))+alu1));
      int alu2 = ((Lidx0<<2)+(Lidx1<<7));
      float4 val67 = (*((float4*)((((float*)(val1))+(alu2+16384)))));
      float4 val68 = (*((float4*)((((float*)(val1))+(alu2+24576)))));
      float4 val69 = (*((float4*)((((float*)(val1))+(alu2+8192)))));
      float4 val70 = (*((float4*)((((float*)(val1))+alu2))));
      float alu3 = ((val70[0]*((float)(((__fp16)(__builtin_bit_cast(float, rk_pack_load4((const unsigned char*)(val2) + (alu1))))))))+(val69[0]*((float)(((__fp16)(__builtin_bit_cast(float, rk_pack_load4((const unsigned char*)(val2) + ((alu1+4)))))))))+(val67[0]*((float)(((__fp16)(__builtin_bit_cast(float, rk_pack_load4((const unsigned char*)(val2) + ((alu1+8)))))))))+(val68[0]*((float)(((__fp16)(__builtin_bit_cast(float, rk_pack_load4((const unsigned char*)(val2) + ((alu1+12))))))))));
      float alu4 = (alu3*-1.4426950216293335f);
      _Bool alu5 = (alu4!=alu4);
      float alu6 = ((alu4!=((float)(-__builtin_inff())))?alu4:0.0f);
      float alu7 = (alu5?0.0f:alu6);
      float alu8 = ((alu4!=((float)(__builtin_inff())))?alu7:0.0f);
      float alu9 = ((alu8<0.0f)?-0.5f:0.5f);
      int cast0 = ((int)((alu8+alu9)));
      float alu10 = ((val70[1]*((float)(((__fp16)(__builtin_bit_cast(float, rk_pack_load4((const unsigned char*)(val2) + ((alu1+16)))))))))+(val69[1]*((float)(((__fp16)(__builtin_bit_cast(float, rk_pack_load4((const unsigned char*)(val2) + ((alu1+20)))))))))+(val67[1]*((float)(((__fp16)(__builtin_bit_cast(float, rk_pack_load4((const unsigned char*)(val2) + ((alu1+24)))))))))+(val68[1]*((float)(((__fp16)(__builtin_bit_cast(float, rk_pack_load4((const unsigned char*)(val2) + ((alu1+28))))))))));
      float alu11 = (alu10*-1.4426950216293335f);
      _Bool alu12 = (alu11!=alu11);
      float alu13 = ((alu11!=((float)(-__builtin_inff())))?alu11:0.0f);
      float alu14 = (alu12?0.0f:alu13);
      float alu15 = ((alu11!=((float)(__builtin_inff())))?alu14:0.0f);
      float alu16 = ((alu15<0.0f)?-0.5f:0.5f);
      int cast1 = ((int)((alu15+alu16)));
      float alu17 = ((val70[2]*((float)(((__fp16)(__builtin_bit_cast(float, rk_pack_load4((const unsigned char*)(val2) + ((alu1+32)))))))))+(val69[2]*((float)(((__fp16)(__builtin_bit_cast(float, rk_pack_load4((const unsigned char*)(val2) + ((alu1+36)))))))))+(val67[2]*((float)(((__fp16)(__builtin_bit_cast(float, rk_pack_load4((const unsigned char*)(val2) + ((alu1+40)))))))))+(val68[2]*((float)(((__fp16)(__builtin_bit_cast(float, rk_pack_load4((const unsigned char*)(val2) + ((alu1+44))))))))));
      float alu18 = (alu17*-1.4426950216293335f);
      _Bool alu19 = (alu18!=alu18);
      float alu20 = ((alu18!=((float)(-__builtin_inff())))?alu18:0.0f);
      float alu21 = (alu19?0.0f:alu20);
      float alu22 = ((alu18!=((float)(__builtin_inff())))?alu21:0.0f);
      float alu23 = ((alu22<0.0f)?-0.5f:0.5f);
      int cast2 = ((int)((alu22+alu23)));
      float alu24 = ((val70[3]*((float)(((__fp16)(__builtin_bit_cast(float, rk_pack_load4((const unsigned char*)(val2) + ((alu1+48)))))))))+(val69[3]*((float)(((__fp16)(__builtin_bit_cast(float, rk_pack_load4((const unsigned char*)(val2) + ((alu1+52)))))))))+(val67[3]*((float)(((__fp16)(__builtin_bit_cast(float, rk_pack_load4((const unsigned char*)(val2) + ((alu1+56)))))))))+(val68[3]*((float)(((__fp16)(__builtin_bit_cast(float, rk_pack_load4((const unsigned char*)(val2) + ((alu1+60))))))))));
      float alu25 = (alu24*-1.4426950216293335f);
      _Bool alu26 = (alu25!=alu25);
      float alu27 = ((alu25!=((float)(-__builtin_inff())))?alu25:0.0f);
      float alu28 = (alu26?0.0f:alu27);
      float alu29 = ((alu25!=((float)(__builtin_inff())))?alu28:0.0f);
      float alu30 = ((alu29<0.0f)?-0.5f:0.5f);
      int cast3 = ((int)((alu29+alu30)));
      int alu31 = (cast0>>1);
      int alu32 = (cast1>>1);
      int alu33 = (cast2>>1);
      int alu34 = (cast3>>1);
      float alu35 = (alu8-((float)(cast0)));
      float alu36 = (((alu4<128.0f)==0)?((float)(__builtin_inff())):(((((((((((((0.00015359208919107914f*alu35)+0.0013392627006396651f)*alu35)+0.009618384763598442f)*alu35)+0.055503472685813904f)*alu35)+0.24022644758224487f)*alu35)+0.6931471824645996f)*alu35)+1.0f)*__builtin_bit_cast(float, (int)(((alu31+127)<<23)))*__builtin_bit_cast(float, (int)((((cast0-alu31)+127)<<23)))));
      float alu37 = ((alu4<-150.0f)?0.0f:alu36);
      float alu38 = (alu5?((float)(__builtin_nanf(""))):alu37);
      float alu39 = (alu15-((float)(cast1)));
      float alu40 = (((alu11<128.0f)==0)?((float)(__builtin_inff())):(((((((((((((0.00015359208919107914f*alu39)+0.0013392627006396651f)*alu39)+0.009618384763598442f)*alu39)+0.055503472685813904f)*alu39)+0.24022644758224487f)*alu39)+0.6931471824645996f)*alu39)+1.0f)*__builtin_bit_cast(float, (int)(((alu32+127)<<23)))*__builtin_bit_cast(float, (int)((((cast1-alu32)+127)<<23)))));
      float alu41 = ((alu11<-150.0f)?0.0f:alu40);
      float alu42 = (alu12?((float)(__builtin_nanf(""))):alu41);
      float alu43 = (alu22-((float)(cast2)));
      float alu44 = (((alu18<128.0f)==0)?((float)(__builtin_inff())):(((((((((((((0.00015359208919107914f*alu43)+0.0013392627006396651f)*alu43)+0.009618384763598442f)*alu43)+0.055503472685813904f)*alu43)+0.24022644758224487f)*alu43)+0.6931471824645996f)*alu43)+1.0f)*__builtin_bit_cast(float, (int)(((alu33+127)<<23)))*__builtin_bit_cast(float, (int)((((cast2-alu33)+127)<<23)))));
      float alu45 = ((alu18<-150.0f)?0.0f:alu44);
      float alu46 = (alu19?((float)(__builtin_nanf(""))):alu45);
      float alu47 = (alu29-((float)(cast3)));
      float alu48 = (((alu25<128.0f)==0)?((float)(__builtin_inff())):(((((((((((((0.00015359208919107914f*alu47)+0.0013392627006396651f)*alu47)+0.009618384763598442f)*alu47)+0.055503472685813904f)*alu47)+0.24022644758224487f)*alu47)+0.6931471824645996f)*alu47)+1.0f)*__builtin_bit_cast(float, (int)(((alu34+127)<<23)))*__builtin_bit_cast(float, (int)((((cast3-alu34)+127)<<23)))));
      float alu49 = ((alu25<-150.0f)?0.0f:alu48);
      float alu50 = (alu26?((float)(__builtin_nanf(""))):alu49);
      float alu51 = (alu3/(1.0f+alu38));
      float alu52 = (alu10/(1.0f+alu42));
      float alu53 = (alu17/(1.0f+alu46));
      float alu54 = (alu24/(1.0f+alu50));
      *(buf0+0) = ((*(buf0+0))+(alu51*alu51)+(alu52*alu52)+(alu53*alu53)+(alu54*alu54));
    }
    *(((float*)(val0))+Lidx1) = __builtin_sqrtf((((*(buf0+0))*0.0078125f)+7.812499980275334e-09f));
  }

}

