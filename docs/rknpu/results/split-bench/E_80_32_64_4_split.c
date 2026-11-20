typedef __fp16 __fp164 __attribute__((aligned(2),ext_vector_type(4)));

typedef void rk_fn_t(void **, int, int);
typedef int rk_dispatch_t(rk_fn_t *, void **, int);

/* --- 4-way split over Lidx1_0 of 80 iterations, dispatched through librkpool --- */
/* CPUProgram jumps to offset 0, so the ENTRY must be the first definition emitted.
   Putting _group first makes every call execute _group with a garbage group index: it runs one
   quarter of the work and never reaches the pool. That is measured, not hypothetical. */
static void E_80_32_64_4_part(unsigned char *restrict args_24, int group);
static void E_80_32_64_4_group(void **ctx, int unused, int group);
void E_80_32_64_4(unsigned char *restrict args_24) {
  void *ctx[1];
  ctx[0] = (void *)args_24;
  /* The target must be loaded from memory. A materialised constant call never reaches the
     pool through jit_loader (measured: returns nonzero, fallback runs, no speedup), while this
     volatile round-trip does (measured: rc=0 and the workers write the output). */
  volatile unsigned long target[2];
  target[0] = 547537488092ULL >> 32; target[1] = 547537488092ULL & 0xFFFFFFFFUL;
  unsigned long addr = (target[0] << 32) | target[1];
  rk_dispatch_t *fp = (rk_dispatch_t *)addr;
  if (fp(E_80_32_64_4_group, ctx, 4) != 0)
    for (int g = 0; g < 4; g++) E_80_32_64_4_part(args_24, g);
}
static void E_80_32_64_4_group(void **ctx, int unused, int group) {
  (void)unused;
  E_80_32_64_4_part((unsigned char *)ctx[0], group);
}
static void E_80_32_64_4_part(unsigned char *restrict args_24, int group) {
  unsigned long val0 = (*(((unsigned long*)(args_24))+1));
  int val1 = (*(((int*)(val0))+0));
  unsigned long val2 = (*(((unsigned long*)(args_24))+0));
  unsigned long val3 = (*(((unsigned long*)(args_24))+2));
  for (int Lidx1_0 = 80 * group / 4; Lidx1_0 < 80 * (group + 1) / 4; Lidx1_0++) {
    int alu0 = ((val1*2720)+(Lidx1_0*34));
    for (int Lidx1_1 = 0; Lidx1_1 < 32; Lidx1_1++) {
      for (int Lidx2 = 0; Lidx2 < 64; Lidx2++) {
        int alu1 = (Lidx2*3880);
        _Bool alu2 = (val1<(alu1+1940));
        _Bool alu3 = (val1<(alu1+2910));
        _Bool alu4 = ((alu2==0)&alu3);
        unsigned char val4 = (alu4?*(((unsigned char*)(val3))+(alu0+Lidx1_1+2)):((unsigned char)(0u)));
        _Bool alu5 = ((alu3==0)&(val1<(alu1+3880)));
        unsigned char val5 = (alu5?*(((unsigned char*)(val3))+(alu0+Lidx1_1+2)):((unsigned char)(0u)));
        _Bool alu6 = (val1<(alu1+970));
        _Bool alu7 = ((alu6==0)&alu2);
        unsigned char val6 = (alu7?*(((unsigned char*)(val3))+(alu0+Lidx1_1+2)):((unsigned char)(0u)));
        _Bool alu8 = (((val1<alu1)==0)&alu6);
        unsigned char val7 = (alu8?*(((unsigned char*)(val3))+(alu0+Lidx1_1+2)):((unsigned char)(0u)));
        unsigned char val8 = (alu4?*(((unsigned char*)(val3))+(alu0+1)):((unsigned char)(0u)));
        unsigned char val9 = (alu5?*(((unsigned char*)(val3))+(alu0+1)):((unsigned char)(0u)));
        unsigned char val10 = (alu7?*(((unsigned char*)(val3))+(alu0+1)):((unsigned char)(0u)));
        unsigned char val11 = (alu8?*(((unsigned char*)(val3))+(alu0+1)):((unsigned char)(0u)));
        unsigned char val12 = (alu4?*(((unsigned char*)(val3))+alu0):((unsigned char)(0u)));
        unsigned char val13 = (alu5?*(((unsigned char*)(val3))+alu0):((unsigned char)(0u)));
        unsigned char val14 = (alu7?*(((unsigned char*)(val3))+alu0):((unsigned char)(0u)));
        unsigned char val15 = (alu8?*(((unsigned char*)(val3))+alu0):((unsigned char)(0u)));
        __fp16 alu9 = (alu4?((__fp16)((((float)(__builtin_bit_cast(__fp16, (unsigned short)(((unsigned short)((((unsigned int)(((unsigned short)(val12))))+((unsigned int)(((unsigned short)((((unsigned int)(((unsigned short)(val8))))<<8u))))))))))))*((float)(__builtin_bit_cast(signed char, (unsigned char)(val4))))))):((__fp16)(0.0f)));
        __fp16 alu10 = (alu5?((__fp16)((((float)(__builtin_bit_cast(__fp16, (unsigned short)(((unsigned short)((((unsigned int)(((unsigned short)(val13))))+((unsigned int)(((unsigned short)((((unsigned int)(((unsigned short)(val9))))<<8u))))))))))))*((float)(__builtin_bit_cast(signed char, (unsigned char)(val5))))))):((__fp16)(0.0f)));
        __fp16 alu11 = (alu7?((__fp16)((((float)(__builtin_bit_cast(__fp16, (unsigned short)(((unsigned short)((((unsigned int)(((unsigned short)(val14))))+((unsigned int)(((unsigned short)((((unsigned int)(((unsigned short)(val10))))<<8u))))))))))))*((float)(__builtin_bit_cast(signed char, (unsigned char)(val6))))))):((__fp16)(0.0f)));
        __fp16 alu12 = (alu8?((__fp16)((((float)(__builtin_bit_cast(__fp16, (unsigned short)(((unsigned short)((((unsigned int)(((unsigned short)(val15))))+((unsigned int)(((unsigned short)((((unsigned int)(((unsigned short)(val11))))<<8u))))))))))))*((float)(__builtin_bit_cast(signed char, (unsigned char)(val7))))))):((__fp16)(0.0f)));
        *((__fp164*)((((__fp16*)(val2))+((Lidx1_0<<13)+(Lidx1_1<<8)+(Lidx2<<2))))) = (__fp164){alu12,alu11,alu9,alu10};
      }
    }
  }

}

