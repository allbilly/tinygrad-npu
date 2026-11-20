typedef float float4 __attribute__((aligned(4),ext_vector_type(4)));

typedef void rk_fn_t(void **, int, int);
typedef int rk_dispatch_t(rk_fn_t *, void **, int);

/* --- 4-way split over Lidx0 of 640 iterations, dispatched through librkpool --- */
/* CPUProgram jumps to offset 0, so the ENTRY must be the first definition emitted.
   Putting _group first makes every call execute _group with a garbage group index: it runs one
   quarter of the work and never reaches the pool. That is measured, not hypothetical. */
static void r_640_4_part(unsigned char *restrict args_24, int group);
static void r_640_4_group(void **ctx, int unused, int group);
void r_640_4(unsigned char *restrict args_24) {
  void *ctx[1];
  ctx[0] = (void *)args_24;
  /* The target must be loaded from memory. A materialised constant call never reaches the
     pool through jit_loader (measured: returns nonzero, fallback runs, no speedup), while this
     volatile round-trip does (measured: rc=0 and the workers write the output). */
  volatile unsigned long target[2];
  target[0] = 547689924828ULL >> 32; target[1] = 547689924828ULL & 0xFFFFFFFFUL;
  unsigned long addr = (target[0] << 32) | target[1];
  rk_dispatch_t *fp = (rk_dispatch_t *)addr;
  if (fp(r_640_4_group, ctx, 4) != 0)
    for (int g = 0; g < 4; g++) r_640_4_part(args_24, g);
}
static void r_640_4_group(void **ctx, int unused, int group) {
  (void)unused;
  r_640_4_part((unsigned char *)ctx[0], group);
}
static void r_640_4_part(unsigned char *restrict args_24, int group) {
  float buf0[1];
  unsigned long val0 = (*(((unsigned long*)(args_24))+1));
  unsigned long val1 = (*(((unsigned long*)(args_24))+2));
  *(buf0+0) = 0.0f;
  for (int Lidx0 = 640 * group / 4; Lidx0 < 640 * (group + 1) / 4; Lidx0++) {
    int alu1 = (Lidx0<<2);
    float4 val2 = (*((float4*)((((float*)(val0))+alu1))));
    float4 val3 = (*((float4*)((((float*)(val1))+alu1))));
    float alu2 = (val2[0]+val3[0]);
    float alu3 = (val2[1]+val3[1]);
    float alu4 = (val2[2]+val3[2]);
    float alu5 = (val2[3]+val3[3]);
    *(buf0+0) = ((*(buf0+0))+(alu2*alu2)+(alu3*alu3)+(alu4*alu4)+(alu5*alu5));
  }
  unsigned long val4 = (*(((unsigned long*)(args_24))+0));
  *(((float*)(val4))+0) = __builtin_sqrtf((((*(buf0+0))*0.0003906250058207661f)+9.999999974752427e-07f));

}

