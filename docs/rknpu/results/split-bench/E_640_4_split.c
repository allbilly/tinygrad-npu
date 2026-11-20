static __attribute__((always_inline)) unsigned int rk_pack_load4(const unsigned char *p){ unsigned int v; __builtin_memcpy(&v, p, 4); return v; }
typedef float float4 __attribute__((aligned(4),ext_vector_type(4)));

typedef void rk_fn_t(void **, int, int);
typedef int rk_dispatch_t(rk_fn_t *, void **, int);

/* --- 4-way split over Lidx0 of 640 iterations, dispatched through librkpool --- */
/* CPUProgram jumps to offset 0, so the ENTRY must be the first definition emitted.
   Putting _group first makes every call execute _group with a garbage group index: it runs one
   quarter of the work and never reaches the pool. That is measured, not hypothetical. */
static void E_640_4_part(unsigned char *restrict args_40, int group);
static void E_640_4_group(void **ctx, int unused, int group);
void E_640_4(unsigned char *restrict args_40) {
  void *ctx[1];
  ctx[0] = (void *)args_40;
  /* The target must be loaded from memory. A materialised constant call never reaches the
     pool through jit_loader (measured: returns nonzero, fallback runs, no speedup), while this
     volatile round-trip does (measured: rc=0 and the workers write the output). */
  volatile unsigned long target[2];
  target[0] = 547537488092ULL >> 32; target[1] = 547537488092ULL & 0xFFFFFFFFUL;
  unsigned long addr = (target[0] << 32) | target[1];
  rk_dispatch_t *fp = (rk_dispatch_t *)addr;
  if (fp(E_640_4_group, ctx, 4) != 0)
    for (int g = 0; g < 4; g++) E_640_4_part(args_40, g);
}
static void E_640_4_group(void **ctx, int unused, int group) {
  (void)unused;
  E_640_4_part((unsigned char *)ctx[0], group);
}
static void E_640_4_part(unsigned char *restrict args_40, int group) {
  unsigned long val0 = (*(((unsigned long*)(args_40))+0));
  unsigned long val1 = (*(((unsigned long*)(args_40))+1));
  unsigned long val2 = (*(((unsigned long*)(args_40))+2));
  unsigned long val3 = (*(((unsigned long*)(args_40))+3));
  unsigned long val4 = (*(((unsigned long*)(args_40))+4));
  float val5 = (*(((float*)(val3))+0));
  for (int Lidx0 = 640 * group / 4; Lidx0 < 640 * (group + 1) / 4; Lidx0++) {
    int alu0 = (Lidx0<<4);
    unsigned char val6 = (*(((unsigned char*)(val4))+(alu0+1)));
    unsigned char val7 = (*(((unsigned char*)(val4))+(alu0+10)));
    unsigned char val8 = (*(((unsigned char*)(val4))+(alu0+11)));
    unsigned char val9 = (*(((unsigned char*)(val4))+(alu0+12)));
    unsigned char val10 = (*(((unsigned char*)(val4))+(alu0+13)));
    unsigned char val11 = (*(((unsigned char*)(val4))+(alu0+14)));
    unsigned char val12 = (*(((unsigned char*)(val4))+(alu0+15)));
    unsigned char val13 = (*(((unsigned char*)(val4))+(alu0+2)));
    unsigned char val14 = (*(((unsigned char*)(val4))+(alu0+3)));
    unsigned char val15 = (*(((unsigned char*)(val4))+(alu0+4)));
    unsigned char val16 = (*(((unsigned char*)(val4))+(alu0+5)));
    unsigned char val17 = (*(((unsigned char*)(val4))+(alu0+6)));
    unsigned char val18 = (*(((unsigned char*)(val4))+(alu0+7)));
    unsigned char val19 = (*(((unsigned char*)(val4))+(alu0+8)));
    unsigned char val20 = (*(((unsigned char*)(val4))+(alu0+9)));
    unsigned char val21 = (*(((unsigned char*)(val4))+alu0));
    int alu1 = (Lidx0<<2);
    float4 val22 = (*((float4*)((((float*)(val1))+alu1))));
    float4 val23 = (*((float4*)((((float*)(val2))+alu1))));
    *((float4*)((((float*)(val0))+alu1))) = (float4){(((val22[0]+val23[0])/val5)*((float)(((__fp16)(__builtin_bit_cast(float, rk_pack_load4((const unsigned char*)(val4) + (alu0)))))))),(((val22[1]+val23[1])/val5)*((float)(((__fp16)(__builtin_bit_cast(float, rk_pack_load4((const unsigned char*)(val4) + ((alu0+4))))))))),(((val22[2]+val23[2])/val5)*((float)(((__fp16)(__builtin_bit_cast(float, rk_pack_load4((const unsigned char*)(val4) + ((alu0+8))))))))),(((val22[3]+val23[3])/val5)*((float)(((__fp16)(__builtin_bit_cast(float, rk_pack_load4((const unsigned char*)(val4) + ((alu0+12)))))))))};
  }

}

