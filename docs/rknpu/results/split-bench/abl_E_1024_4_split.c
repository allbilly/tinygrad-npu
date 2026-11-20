static __attribute__((always_inline)) unsigned int rk_pack_load4(const unsigned char *p){ unsigned int v; __builtin_memcpy(&v, p, 4); return v; }
typedef float float4 __attribute__((aligned(4),ext_vector_type(4)));

typedef void rk_fn_t(void **, int, int);
typedef int rk_dispatch_t(rk_fn_t *, void **, int);

/* --- 4-way split over Lidx0 of 1024 iterations, dispatched through librkpool --- */
/* CPUProgram jumps to offset 0, so the ENTRY must be the first definition emitted.
   Putting _group first makes every call execute _group with a garbage group index: it runs one
   quarter of the work and never reaches the pool. That is measured, not hypothetical. */
static void E_1024_4_part(unsigned char *restrict args_24, int group);
static void E_1024_4_group(void **ctx, int unused, int group);
void E_1024_4(unsigned char *restrict args_24) {
  void *ctx[1];
  ctx[0] = (void *)args_24;
  /* The target must be loaded from memory. A materialised constant call never reaches the
     pool through jit_loader (measured: returns nonzero, fallback runs, no speedup), while this
     volatile round-trip does (measured: rc=0 and the workers write the output). */
  volatile unsigned long target[2];
  target[0] = 547714762972ULL >> 32; target[1] = 547714762972ULL & 0xFFFFFFFFUL;
  unsigned long addr = (target[0] << 32) | target[1];
  rk_dispatch_t *fp = (rk_dispatch_t *)addr;
  if (fp(E_1024_4_group, ctx, 4) != 0)
    for (int g = 0; g < 4; g++) E_1024_4_part(args_24, g);
}
static void E_1024_4_group(void **ctx, int unused, int group) {
  (void)unused;
  E_1024_4_part((unsigned char *)ctx[0], group);
}
static void E_1024_4_part(unsigned char *restrict args_24, int group) {
  unsigned long val0 = (*(((unsigned long*)(args_24))+0));
  unsigned long val1 = (*(((unsigned long*)(args_24))+1));
  unsigned long val2 = (*(((unsigned long*)(args_24))+2));
  for (int Lidx0 = 1024 * group / 4; Lidx0 < 1024 * (group + 1) / 4; Lidx0++) {
    int alu0 = (Lidx0<<6);
    unsigned char val3 = (*(((unsigned char*)(val2))+(alu0+65536)));
    unsigned char val4 = (*(((unsigned char*)(val2))+(alu0+65537)));
    unsigned char val5 = (*(((unsigned char*)(val2))+(alu0+65538)));
    unsigned char val6 = (*(((unsigned char*)(val2))+(alu0+65539)));
    unsigned char val7 = (*(((unsigned char*)(val2))+(alu0+65540)));
    unsigned char val8 = (*(((unsigned char*)(val2))+(alu0+65541)));
    unsigned char val9 = (*(((unsigned char*)(val2))+(alu0+65542)));
    unsigned char val10 = (*(((unsigned char*)(val2))+(alu0+65543)));
    unsigned char val11 = (*(((unsigned char*)(val2))+(alu0+65544)));
    unsigned char val12 = (*(((unsigned char*)(val2))+(alu0+65545)));
    unsigned char val13 = (*(((unsigned char*)(val2))+(alu0+65546)));
    unsigned char val14 = (*(((unsigned char*)(val2))+(alu0+65547)));
    unsigned char val15 = (*(((unsigned char*)(val2))+(alu0+65548)));
    unsigned char val16 = (*(((unsigned char*)(val2))+(alu0+65549)));
    unsigned char val17 = (*(((unsigned char*)(val2))+(alu0+65550)));
    unsigned char val18 = (*(((unsigned char*)(val2))+(alu0+65551)));
    unsigned char val19 = (*(((unsigned char*)(val2))+(alu0+65552)));
    unsigned char val20 = (*(((unsigned char*)(val2))+(alu0+65553)));
    unsigned char val21 = (*(((unsigned char*)(val2))+(alu0+65554)));
    unsigned char val22 = (*(((unsigned char*)(val2))+(alu0+65555)));
    unsigned char val23 = (*(((unsigned char*)(val2))+(alu0+65556)));
    unsigned char val24 = (*(((unsigned char*)(val2))+(alu0+65557)));
    unsigned char val25 = (*(((unsigned char*)(val2))+(alu0+65558)));
    unsigned char val26 = (*(((unsigned char*)(val2))+(alu0+65559)));
    unsigned char val27 = (*(((unsigned char*)(val2))+(alu0+65560)));
    unsigned char val28 = (*(((unsigned char*)(val2))+(alu0+65561)));
    unsigned char val29 = (*(((unsigned char*)(val2))+(alu0+65562)));
    unsigned char val30 = (*(((unsigned char*)(val2))+(alu0+65563)));
    unsigned char val31 = (*(((unsigned char*)(val2))+(alu0+65564)));
    unsigned char val32 = (*(((unsigned char*)(val2))+(alu0+65565)));
    unsigned char val33 = (*(((unsigned char*)(val2))+(alu0+65566)));
    unsigned char val34 = (*(((unsigned char*)(val2))+(alu0+65567)));
    unsigned char val35 = (*(((unsigned char*)(val2))+(alu0+65568)));
    unsigned char val36 = (*(((unsigned char*)(val2))+(alu0+65569)));
    unsigned char val37 = (*(((unsigned char*)(val2))+(alu0+65570)));
    unsigned char val38 = (*(((unsigned char*)(val2))+(alu0+65571)));
    unsigned char val39 = (*(((unsigned char*)(val2))+(alu0+65572)));
    unsigned char val40 = (*(((unsigned char*)(val2))+(alu0+65573)));
    unsigned char val41 = (*(((unsigned char*)(val2))+(alu0+65574)));
    unsigned char val42 = (*(((unsigned char*)(val2))+(alu0+65575)));
    unsigned char val43 = (*(((unsigned char*)(val2))+(alu0+65576)));
    unsigned char val44 = (*(((unsigned char*)(val2))+(alu0+65577)));
    unsigned char val45 = (*(((unsigned char*)(val2))+(alu0+65578)));
    unsigned char val46 = (*(((unsigned char*)(val2))+(alu0+65579)));
    unsigned char val47 = (*(((unsigned char*)(val2))+(alu0+65580)));
    unsigned char val48 = (*(((unsigned char*)(val2))+(alu0+65581)));
    unsigned char val49 = (*(((unsigned char*)(val2))+(alu0+65582)));
    unsigned char val50 = (*(((unsigned char*)(val2))+(alu0+65583)));
    unsigned char val51 = (*(((unsigned char*)(val2))+(alu0+65584)));
    unsigned char val52 = (*(((unsigned char*)(val2))+(alu0+65585)));
    unsigned char val53 = (*(((unsigned char*)(val2))+(alu0+65586)));
    unsigned char val54 = (*(((unsigned char*)(val2))+(alu0+65587)));
    unsigned char val55 = (*(((unsigned char*)(val2))+(alu0+65588)));
    unsigned char val56 = (*(((unsigned char*)(val2))+(alu0+65589)));
    unsigned char val57 = (*(((unsigned char*)(val2))+(alu0+65590)));
    unsigned char val58 = (*(((unsigned char*)(val2))+(alu0+65591)));
    unsigned char val59 = (*(((unsigned char*)(val2))+(alu0+65592)));
    unsigned char val60 = (*(((unsigned char*)(val2))+(alu0+65593)));
    unsigned char val61 = (*(((unsigned char*)(val2))+(alu0+65594)));
    unsigned char val62 = (*(((unsigned char*)(val2))+(alu0+65595)));
    unsigned char val63 = (*(((unsigned char*)(val2))+(alu0+65596)));
    unsigned char val64 = (*(((unsigned char*)(val2))+(alu0+65597)));
    unsigned char val65 = (*(((unsigned char*)(val2))+(alu0+65598)));
    unsigned char val66 = (*(((unsigned char*)(val2))+(alu0+65599)));
    int alu1 = (Lidx0<<2);
    float4 val67 = (*((float4*)((((float*)(val1))+(alu1+12288)))));
    float4 val68 = (*((float4*)((((float*)(val1))+(alu1+20480)))));
    float4 val69 = (*((float4*)((((float*)(val1))+(alu1+28672)))));
    float4 val70 = (*((float4*)((((float*)(val1))+(alu1+4096)))));
    float alu2 = ((val70[0]*((float)(((__fp16)(__builtin_bit_cast(float, rk_pack_load4((const unsigned char*)(val2) + ((alu0+65536)))))))))+(val67[0]*((float)(((__fp16)(__builtin_bit_cast(float, rk_pack_load4((const unsigned char*)(val2) + ((alu0+65540)))))))))+(val68[0]*((float)(((__fp16)(__builtin_bit_cast(float, rk_pack_load4((const unsigned char*)(val2) + ((alu0+65544)))))))))+(val69[0]*((float)(((__fp16)(__builtin_bit_cast(float, rk_pack_load4((const unsigned char*)(val2) + ((alu0+65548))))))))));
    float alu3 = (alu2*-1.4426950216293335f);
    _Bool alu4 = (alu3!=alu3);
    float alu5 = ((alu3!=((float)(-__builtin_inff())))?alu3:0.0f);
    float alu6 = (alu4?0.0f:alu5);
    float alu7 = ((alu3!=((float)(__builtin_inff())))?alu6:0.0f);
    float alu8 = ((alu7<0.0f)?-0.5f:0.5f);
    int cast0 = ((int)((alu7+alu8)));
    float alu9 = ((val70[1]*((float)(((__fp16)(__builtin_bit_cast(float, rk_pack_load4((const unsigned char*)(val2) + ((alu0+65552)))))))))+(val67[1]*((float)(((__fp16)(__builtin_bit_cast(float, rk_pack_load4((const unsigned char*)(val2) + ((alu0+65556)))))))))+(val68[1]*((float)(((__fp16)(__builtin_bit_cast(float, rk_pack_load4((const unsigned char*)(val2) + ((alu0+65560)))))))))+(val69[1]*((float)(((__fp16)(__builtin_bit_cast(float, rk_pack_load4((const unsigned char*)(val2) + ((alu0+65564))))))))));
    float alu10 = (alu9*-1.4426950216293335f);
    _Bool alu11 = (alu10!=alu10);
    float alu12 = ((alu10!=((float)(-__builtin_inff())))?alu10:0.0f);
    float alu13 = (alu11?0.0f:alu12);
    float alu14 = ((alu10!=((float)(__builtin_inff())))?alu13:0.0f);
    float alu15 = ((alu14<0.0f)?-0.5f:0.5f);
    int cast1 = ((int)((alu14+alu15)));
    float alu16 = ((val70[2]*((float)(((__fp16)(__builtin_bit_cast(float, rk_pack_load4((const unsigned char*)(val2) + ((alu0+65568)))))))))+(val67[2]*((float)(((__fp16)(__builtin_bit_cast(float, rk_pack_load4((const unsigned char*)(val2) + ((alu0+65572)))))))))+(val68[2]*((float)(((__fp16)(__builtin_bit_cast(float, rk_pack_load4((const unsigned char*)(val2) + ((alu0+65576)))))))))+(val69[2]*((float)(((__fp16)(__builtin_bit_cast(float, rk_pack_load4((const unsigned char*)(val2) + ((alu0+65580))))))))));
    float alu17 = (alu16*-1.4426950216293335f);
    _Bool alu18 = (alu17!=alu17);
    float alu19 = ((alu17!=((float)(-__builtin_inff())))?alu17:0.0f);
    float alu20 = (alu18?0.0f:alu19);
    float alu21 = ((alu17!=((float)(__builtin_inff())))?alu20:0.0f);
    float alu22 = ((alu21<0.0f)?-0.5f:0.5f);
    int cast2 = ((int)((alu21+alu22)));
    float alu23 = ((val70[3]*((float)(((__fp16)(__builtin_bit_cast(float, rk_pack_load4((const unsigned char*)(val2) + ((alu0+65584)))))))))+(val67[3]*((float)(((__fp16)(__builtin_bit_cast(float, rk_pack_load4((const unsigned char*)(val2) + ((alu0+65588)))))))))+(val68[3]*((float)(((__fp16)(__builtin_bit_cast(float, rk_pack_load4((const unsigned char*)(val2) + ((alu0+65592)))))))))+(val69[3]*((float)(((__fp16)(__builtin_bit_cast(float, rk_pack_load4((const unsigned char*)(val2) + ((alu0+65596))))))))));
    float alu24 = (alu23*-1.4426950216293335f);
    _Bool alu25 = (alu24!=alu24);
    float alu26 = ((alu24!=((float)(-__builtin_inff())))?alu24:0.0f);
    float alu27 = (alu25?0.0f:alu26);
    float alu28 = ((alu24!=((float)(__builtin_inff())))?alu27:0.0f);
    float alu29 = ((alu28<0.0f)?-0.5f:0.5f);
    int cast3 = ((int)((alu28+alu29)));
    int alu30 = (cast0>>1);
    int alu31 = (cast1>>1);
    int alu32 = (cast2>>1);
    int alu33 = (cast3>>1);
    float alu34 = (alu7-((float)(cast0)));
    float alu35 = (((alu3<128.0f)==0)?((float)(__builtin_inff())):(((((((((((((0.00015359208919107914f*alu34)+0.0013392627006396651f)*alu34)+0.009618384763598442f)*alu34)+0.055503472685813904f)*alu34)+0.24022644758224487f)*alu34)+0.6931471824645996f)*alu34)+1.0f)*__builtin_bit_cast(float, (int)(((alu30+127)<<23)))*__builtin_bit_cast(float, (int)((((cast0-alu30)+127)<<23)))));
    float alu36 = ((alu3<-150.0f)?0.0f:alu35);
    float alu37 = (alu4?((float)(__builtin_nanf(""))):alu36);
    float alu38 = (alu14-((float)(cast1)));
    float alu39 = (((alu10<128.0f)==0)?((float)(__builtin_inff())):(((((((((((((0.00015359208919107914f*alu38)+0.0013392627006396651f)*alu38)+0.009618384763598442f)*alu38)+0.055503472685813904f)*alu38)+0.24022644758224487f)*alu38)+0.6931471824645996f)*alu38)+1.0f)*__builtin_bit_cast(float, (int)(((alu31+127)<<23)))*__builtin_bit_cast(float, (int)((((cast1-alu31)+127)<<23)))));
    float alu40 = ((alu10<-150.0f)?0.0f:alu39);
    float alu41 = (alu11?((float)(__builtin_nanf(""))):alu40);
    float alu42 = (alu21-((float)(cast2)));
    float alu43 = (((alu17<128.0f)==0)?((float)(__builtin_inff())):(((((((((((((0.00015359208919107914f*alu42)+0.0013392627006396651f)*alu42)+0.009618384763598442f)*alu42)+0.055503472685813904f)*alu42)+0.24022644758224487f)*alu42)+0.6931471824645996f)*alu42)+1.0f)*__builtin_bit_cast(float, (int)(((alu32+127)<<23)))*__builtin_bit_cast(float, (int)((((cast2-alu32)+127)<<23)))));
    float alu44 = ((alu17<-150.0f)?0.0f:alu43);
    float alu45 = (alu18?((float)(__builtin_nanf(""))):alu44);
    float alu46 = (alu28-((float)(cast3)));
    float alu47 = (((alu24<128.0f)==0)?((float)(__builtin_inff())):(((((((((((((0.00015359208919107914f*alu46)+0.0013392627006396651f)*alu46)+0.009618384763598442f)*alu46)+0.055503472685813904f)*alu46)+0.24022644758224487f)*alu46)+0.6931471824645996f)*alu46)+1.0f)*__builtin_bit_cast(float, (int)(((alu33+127)<<23)))*__builtin_bit_cast(float, (int)((((cast3-alu33)+127)<<23)))));
    float alu48 = ((alu24<-150.0f)?0.0f:alu47);
    float alu49 = (alu25?((float)(__builtin_nanf(""))):alu48);
    *((float4*)((((float*)(val0))+alu1))) = (float4){(alu2/(1.0f+alu37)),(alu9/(1.0f+alu41)),(alu16/(1.0f+alu45)),(alu23/(1.0f+alu49))};
  }

}

