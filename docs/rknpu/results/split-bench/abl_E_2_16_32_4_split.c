static __attribute__((always_inline)) unsigned int rk_pack_load4(const unsigned char *p){ unsigned int v; __builtin_memcpy(&v, p, 4); return v; }
typedef float float4 __attribute__((aligned(4),ext_vector_type(4)));

typedef void rk_fn_t(void **, int, int);
typedef int rk_dispatch_t(rk_fn_t *, void **, int);

/* --- 4-way split over Lidx0_1 of 16 iterations, dispatched through librkpool --- */
/* CPUProgram jumps to offset 0, so the ENTRY must be the first definition emitted.
   Putting _group first makes every call execute _group with a garbage group index: it runs one
   quarter of the work and never reaches the pool. That is measured, not hypothetical. */
static void E_2_16_32_4_part(unsigned char *restrict args_32, int group);
static void E_2_16_32_4_group(void **ctx, int unused, int group);
void E_2_16_32_4(unsigned char *restrict args_32) {
  void *ctx[1];
  ctx[0] = (void *)args_32;
  /* The target must be loaded from memory. A materialised constant call never reaches the
     pool through jit_loader (measured: returns nonzero, fallback runs, no speedup), while this
     volatile round-trip does (measured: rc=0 and the workers write the output). */
  volatile unsigned long target[2];
  target[0] = 547714762972ULL >> 32; target[1] = 547714762972ULL & 0xFFFFFFFFUL;
  unsigned long addr = (target[0] << 32) | target[1];
  rk_dispatch_t *fp = (rk_dispatch_t *)addr;
  if (fp(E_2_16_32_4_group, ctx, 4) != 0)
    for (int g = 0; g < 4; g++) E_2_16_32_4_part(args_32, g);
}
static void E_2_16_32_4_group(void **ctx, int unused, int group) {
  (void)unused;
  E_2_16_32_4_part((unsigned char *)ctx[0], group);
}
static void E_2_16_32_4_part(unsigned char *restrict args_32, int group) {
  unsigned long val0 = (*(((unsigned long*)(args_32))+0));
  unsigned long val1 = (*(((unsigned long*)(args_32))+1));
  unsigned long val2 = (*(((unsigned long*)(args_32))+2));
  unsigned long val3 = (*(((unsigned long*)(args_32))+3));
  for (int Lidx0_0 = 0; Lidx0_0 < 2; Lidx0_0++) {
    for (int Lidx0_1 = 16 * group / 4; Lidx0_1 < 16 * (group + 1) / 4; Lidx0_1++) {
      float val4 = (*(((float*)(val3))+Lidx0_1));
      int alu0 = (Lidx0_1<<7);
      for (int Lidx1 = 0; Lidx1 < 32; Lidx1++) {
        int alu1 = ((Lidx0_1<<11)+(Lidx1<<6));
        unsigned char val5 = (*(((unsigned char*)(val2))+(alu1+32768)));
        unsigned char val6 = (*(((unsigned char*)(val2))+(alu1+32769)));
        unsigned char val7 = (*(((unsigned char*)(val2))+(alu1+32770)));
        unsigned char val8 = (*(((unsigned char*)(val2))+(alu1+32771)));
        unsigned char val9 = (*(((unsigned char*)(val2))+(alu1+32772)));
        unsigned char val10 = (*(((unsigned char*)(val2))+(alu1+32773)));
        unsigned char val11 = (*(((unsigned char*)(val2))+(alu1+32774)));
        unsigned char val12 = (*(((unsigned char*)(val2))+(alu1+32775)));
        unsigned char val13 = (*(((unsigned char*)(val2))+(alu1+32776)));
        unsigned char val14 = (*(((unsigned char*)(val2))+(alu1+32777)));
        unsigned char val15 = (*(((unsigned char*)(val2))+(alu1+32778)));
        unsigned char val16 = (*(((unsigned char*)(val2))+(alu1+32779)));
        unsigned char val17 = (*(((unsigned char*)(val2))+(alu1+32780)));
        unsigned char val18 = (*(((unsigned char*)(val2))+(alu1+32781)));
        unsigned char val19 = (*(((unsigned char*)(val2))+(alu1+32782)));
        unsigned char val20 = (*(((unsigned char*)(val2))+(alu1+32783)));
        unsigned char val21 = (*(((unsigned char*)(val2))+(alu1+32784)));
        unsigned char val22 = (*(((unsigned char*)(val2))+(alu1+32785)));
        unsigned char val23 = (*(((unsigned char*)(val2))+(alu1+32786)));
        unsigned char val24 = (*(((unsigned char*)(val2))+(alu1+32787)));
        unsigned char val25 = (*(((unsigned char*)(val2))+(alu1+32788)));
        unsigned char val26 = (*(((unsigned char*)(val2))+(alu1+32789)));
        unsigned char val27 = (*(((unsigned char*)(val2))+(alu1+32790)));
        unsigned char val28 = (*(((unsigned char*)(val2))+(alu1+32791)));
        unsigned char val29 = (*(((unsigned char*)(val2))+(alu1+32792)));
        unsigned char val30 = (*(((unsigned char*)(val2))+(alu1+32793)));
        unsigned char val31 = (*(((unsigned char*)(val2))+(alu1+32794)));
        unsigned char val32 = (*(((unsigned char*)(val2))+(alu1+32795)));
        unsigned char val33 = (*(((unsigned char*)(val2))+(alu1+32796)));
        unsigned char val34 = (*(((unsigned char*)(val2))+(alu1+32797)));
        unsigned char val35 = (*(((unsigned char*)(val2))+(alu1+32798)));
        unsigned char val36 = (*(((unsigned char*)(val2))+(alu1+32799)));
        unsigned char val37 = (*(((unsigned char*)(val2))+(alu1+32800)));
        unsigned char val38 = (*(((unsigned char*)(val2))+(alu1+32801)));
        unsigned char val39 = (*(((unsigned char*)(val2))+(alu1+32802)));
        unsigned char val40 = (*(((unsigned char*)(val2))+(alu1+32803)));
        unsigned char val41 = (*(((unsigned char*)(val2))+(alu1+32804)));
        unsigned char val42 = (*(((unsigned char*)(val2))+(alu1+32805)));
        unsigned char val43 = (*(((unsigned char*)(val2))+(alu1+32806)));
        unsigned char val44 = (*(((unsigned char*)(val2))+(alu1+32807)));
        unsigned char val45 = (*(((unsigned char*)(val2))+(alu1+32808)));
        unsigned char val46 = (*(((unsigned char*)(val2))+(alu1+32809)));
        unsigned char val47 = (*(((unsigned char*)(val2))+(alu1+32810)));
        unsigned char val48 = (*(((unsigned char*)(val2))+(alu1+32811)));
        unsigned char val49 = (*(((unsigned char*)(val2))+(alu1+32812)));
        unsigned char val50 = (*(((unsigned char*)(val2))+(alu1+32813)));
        unsigned char val51 = (*(((unsigned char*)(val2))+(alu1+32814)));
        unsigned char val52 = (*(((unsigned char*)(val2))+(alu1+32815)));
        unsigned char val53 = (*(((unsigned char*)(val2))+(alu1+32816)));
        unsigned char val54 = (*(((unsigned char*)(val2))+(alu1+32817)));
        unsigned char val55 = (*(((unsigned char*)(val2))+(alu1+32818)));
        unsigned char val56 = (*(((unsigned char*)(val2))+(alu1+32819)));
        unsigned char val57 = (*(((unsigned char*)(val2))+(alu1+32820)));
        unsigned char val58 = (*(((unsigned char*)(val2))+(alu1+32821)));
        unsigned char val59 = (*(((unsigned char*)(val2))+(alu1+32822)));
        unsigned char val60 = (*(((unsigned char*)(val2))+(alu1+32823)));
        unsigned char val61 = (*(((unsigned char*)(val2))+(alu1+32824)));
        unsigned char val62 = (*(((unsigned char*)(val2))+(alu1+32825)));
        unsigned char val63 = (*(((unsigned char*)(val2))+(alu1+32826)));
        unsigned char val64 = (*(((unsigned char*)(val2))+(alu1+32827)));
        unsigned char val65 = (*(((unsigned char*)(val2))+(alu1+32828)));
        unsigned char val66 = (*(((unsigned char*)(val2))+(alu1+32829)));
        unsigned char val67 = (*(((unsigned char*)(val2))+(alu1+32830)));
        unsigned char val68 = (*(((unsigned char*)(val2))+(alu1+32831)));
        int alu2 = (Lidx1<<2);
        int alu3 = (alu0+alu2);
        float4 val69 = (*((float4*)((((float*)(val1))+(alu3+10240)))));
        float4 val70 = (*((float4*)((((float*)(val1))+(alu3+18432)))));
        float4 val71 = (*((float4*)((((float*)(val1))+(alu3+2048)))));
        float4 val72 = (*((float4*)((((float*)(val1))+(alu3+26624)))));
        float alu4 = ((val71[0]*((float)(((__fp16)(__builtin_bit_cast(float, rk_pack_load4((const unsigned char*)(val2) + ((alu1+32768)))))))))+(val69[0]*((float)(((__fp16)(__builtin_bit_cast(float, rk_pack_load4((const unsigned char*)(val2) + ((alu1+32772)))))))))+(val70[0]*((float)(((__fp16)(__builtin_bit_cast(float, rk_pack_load4((const unsigned char*)(val2) + ((alu1+32776)))))))))+(val72[0]*((float)(((__fp16)(__builtin_bit_cast(float, rk_pack_load4((const unsigned char*)(val2) + ((alu1+32780))))))))));
        float alu5 = (alu4*-1.4426950216293335f);
        _Bool alu6 = (alu5!=alu5);
        float alu7 = ((alu5!=((float)(-__builtin_inff())))?alu5:0.0f);
        float alu8 = (alu6?0.0f:alu7);
        float alu9 = ((alu5!=((float)(__builtin_inff())))?alu8:0.0f);
        float alu10 = ((alu9<0.0f)?-0.5f:0.5f);
        int cast0 = ((int)((alu9+alu10)));
        float alu11 = ((val71[1]*((float)(((__fp16)(__builtin_bit_cast(float, rk_pack_load4((const unsigned char*)(val2) + ((alu1+32784)))))))))+(val69[1]*((float)(((__fp16)(__builtin_bit_cast(float, rk_pack_load4((const unsigned char*)(val2) + ((alu1+32788)))))))))+(val70[1]*((float)(((__fp16)(__builtin_bit_cast(float, rk_pack_load4((const unsigned char*)(val2) + ((alu1+32792)))))))))+(val72[1]*((float)(((__fp16)(__builtin_bit_cast(float, rk_pack_load4((const unsigned char*)(val2) + ((alu1+32796))))))))));
        float alu12 = (alu11*-1.4426950216293335f);
        _Bool alu13 = (alu12!=alu12);
        float alu14 = ((alu12!=((float)(-__builtin_inff())))?alu12:0.0f);
        float alu15 = (alu13?0.0f:alu14);
        float alu16 = ((alu12!=((float)(__builtin_inff())))?alu15:0.0f);
        float alu17 = ((alu16<0.0f)?-0.5f:0.5f);
        int cast1 = ((int)((alu16+alu17)));
        float alu18 = ((val71[2]*((float)(((__fp16)(__builtin_bit_cast(float, rk_pack_load4((const unsigned char*)(val2) + ((alu1+32800)))))))))+(val69[2]*((float)(((__fp16)(__builtin_bit_cast(float, rk_pack_load4((const unsigned char*)(val2) + ((alu1+32804)))))))))+(val70[2]*((float)(((__fp16)(__builtin_bit_cast(float, rk_pack_load4((const unsigned char*)(val2) + ((alu1+32808)))))))))+(val72[2]*((float)(((__fp16)(__builtin_bit_cast(float, rk_pack_load4((const unsigned char*)(val2) + ((alu1+32812))))))))));
        float alu19 = (alu18*-1.4426950216293335f);
        _Bool alu20 = (alu19!=alu19);
        float alu21 = ((alu19!=((float)(-__builtin_inff())))?alu19:0.0f);
        float alu22 = (alu20?0.0f:alu21);
        float alu23 = ((alu19!=((float)(__builtin_inff())))?alu22:0.0f);
        float alu24 = ((alu23<0.0f)?-0.5f:0.5f);
        int cast2 = ((int)((alu23+alu24)));
        float alu25 = ((val71[3]*((float)(((__fp16)(__builtin_bit_cast(float, rk_pack_load4((const unsigned char*)(val2) + ((alu1+32816)))))))))+(val69[3]*((float)(((__fp16)(__builtin_bit_cast(float, rk_pack_load4((const unsigned char*)(val2) + ((alu1+32820)))))))))+(val70[3]*((float)(((__fp16)(__builtin_bit_cast(float, rk_pack_load4((const unsigned char*)(val2) + ((alu1+32824)))))))))+(val72[3]*((float)(((__fp16)(__builtin_bit_cast(float, rk_pack_load4((const unsigned char*)(val2) + ((alu1+32828))))))))));
        float alu26 = (alu25*-1.4426950216293335f);
        _Bool alu27 = (alu26!=alu26);
        float alu28 = ((alu26!=((float)(-__builtin_inff())))?alu26:0.0f);
        float alu29 = (alu27?0.0f:alu28);
        float alu30 = ((alu26!=((float)(__builtin_inff())))?alu29:0.0f);
        float alu31 = ((alu30<0.0f)?-0.5f:0.5f);
        int cast3 = ((int)((alu30+alu31)));
        int alu32 = (cast0>>1);
        int alu33 = (cast1>>1);
        int alu34 = (cast2>>1);
        int alu35 = (cast3>>1);
        float alu36 = (alu9-((float)(cast0)));
        float alu37 = (((alu5<128.0f)==0)?((float)(__builtin_inff())):(((((((((((((0.00015359208919107914f*alu36)+0.0013392627006396651f)*alu36)+0.009618384763598442f)*alu36)+0.055503472685813904f)*alu36)+0.24022644758224487f)*alu36)+0.6931471824645996f)*alu36)+1.0f)*__builtin_bit_cast(float, (int)(((alu32+127)<<23)))*__builtin_bit_cast(float, (int)((((cast0-alu32)+127)<<23)))));
        float alu38 = ((alu5<-150.0f)?0.0f:alu37);
        float alu39 = (alu6?((float)(__builtin_nanf(""))):alu38);
        float alu40 = (alu16-((float)(cast1)));
        float alu41 = (((alu12<128.0f)==0)?((float)(__builtin_inff())):(((((((((((((0.00015359208919107914f*alu40)+0.0013392627006396651f)*alu40)+0.009618384763598442f)*alu40)+0.055503472685813904f)*alu40)+0.24022644758224487f)*alu40)+0.6931471824645996f)*alu40)+1.0f)*__builtin_bit_cast(float, (int)(((alu33+127)<<23)))*__builtin_bit_cast(float, (int)((((cast1-alu33)+127)<<23)))));
        float alu42 = ((alu12<-150.0f)?0.0f:alu41);
        float alu43 = (alu13?((float)(__builtin_nanf(""))):alu42);
        float alu44 = (alu23-((float)(cast2)));
        float alu45 = (((alu19<128.0f)==0)?((float)(__builtin_inff())):(((((((((((((0.00015359208919107914f*alu44)+0.0013392627006396651f)*alu44)+0.009618384763598442f)*alu44)+0.055503472685813904f)*alu44)+0.24022644758224487f)*alu44)+0.6931471824645996f)*alu44)+1.0f)*__builtin_bit_cast(float, (int)(((alu34+127)<<23)))*__builtin_bit_cast(float, (int)((((cast2-alu34)+127)<<23)))));
        float alu46 = ((alu19<-150.0f)?0.0f:alu45);
        float alu47 = (alu20?((float)(__builtin_nanf(""))):alu46);
        float alu48 = (alu30-((float)(cast3)));
        float alu49 = (((alu26<128.0f)==0)?((float)(__builtin_inff())):(((((((((((((0.00015359208919107914f*alu48)+0.0013392627006396651f)*alu48)+0.009618384763598442f)*alu48)+0.055503472685813904f)*alu48)+0.24022644758224487f)*alu48)+0.6931471824645996f)*alu48)+1.0f)*__builtin_bit_cast(float, (int)(((alu35+127)<<23)))*__builtin_bit_cast(float, (int)((((cast3-alu35)+127)<<23)))));
        float alu50 = ((alu26<-150.0f)?0.0f:alu49);
        float alu51 = (alu27?((float)(__builtin_nanf(""))):alu50);
        *((float4*)((((float*)(val0))+((Lidx0_0<<11)+alu0+alu2)))) = (float4){(((alu4/(1.0f+alu39))/val4)*0.0883883461356163f),(((alu11/(1.0f+alu43))/val4)*0.0883883461356163f),(((alu18/(1.0f+alu47))/val4)*0.0883883461356163f),(((alu25/(1.0f+alu51))/val4)*0.0883883461356163f)};
      }
    }
  }

}

