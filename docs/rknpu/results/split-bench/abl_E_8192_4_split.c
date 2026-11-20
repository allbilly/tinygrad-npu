

typedef void rk_fn_t(void **, int, int);
typedef int rk_dispatch_t(rk_fn_t *, void **, int);

/* --- 4-way split over Lidx1 of 8192 iterations, dispatched through librkpool --- */
/* CPUProgram jumps to offset 0, so the ENTRY must be the first definition emitted.
   Putting _group first makes every call execute _group with a garbage group index: it runs one
   quarter of the work and never reaches the pool. That is measured, not hypothetical. */
static void E_8192_4_part(unsigned char *restrict args_32, int group);
static void E_8192_4_group(void **ctx, int unused, int group);
void E_8192_4(unsigned char *restrict args_32) {
  void *ctx[1];
  ctx[0] = (void *)args_32;
  /* The target must be loaded from memory. A materialised constant call never reaches the
     pool through jit_loader (measured: returns nonzero, fallback runs, no speedup), while this
     volatile round-trip does (measured: rc=0 and the workers write the output). */
  volatile unsigned long target[2];
  target[0] = 547714762972ULL >> 32; target[1] = 547714762972ULL & 0xFFFFFFFFUL;
  unsigned long addr = (target[0] << 32) | target[1];
  rk_dispatch_t *fp = (rk_dispatch_t *)addr;
  if (fp(E_8192_4_group, ctx, 4) != 0)
    for (int g = 0; g < 4; g++) E_8192_4_part(args_32, g);
}
static void E_8192_4_group(void **ctx, int unused, int group) {
  (void)unused;
  E_8192_4_part((unsigned char *)ctx[0], group);
}
static void E_8192_4_part(unsigned char *restrict args_32, int group) {
  int val0 = (*(((int*)(args_32))+6));
  unsigned long val1 = (*(((unsigned long*)(args_32))+0));
  unsigned long val2 = (*(((unsigned long*)(args_32))+1));
  unsigned long val3 = (*(((unsigned long*)(args_32))+2));
  _Bool alu0 = (val0!=0);
  for (int Lidx1 = 8192 * group / 4; Lidx1 < 8192 * (group + 1) / 4; Lidx1++) {
    int alu1 = (Lidx1+16384);
    float val4 = (alu0?*(((float*)(val2))+alu1):0.0f);
    int alu2 = (Lidx1+8192);
    float val5 = (alu0?*(((float*)(val2))+alu2):0.0f);
    float val6 = (alu0?*(((float*)(val2))+Lidx1):0.0f);
    float val7 = (*(((float*)(val3))+Lidx1));
    *(((float*)(val1))+alu1) = val4;
    *(((float*)(val1))+(Lidx1+24576)) = val7;
    *(((float*)(val1))+alu2) = val5;
    *(((float*)(val1))+Lidx1) = val6;
  }

}

