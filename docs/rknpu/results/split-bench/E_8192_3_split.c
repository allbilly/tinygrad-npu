

typedef void rk_fn_t(void **, int, int);
typedef int rk_dispatch_t(rk_fn_t *, void **, int);

/* --- 4-way split over Lidx0 of 8192 iterations, dispatched through librkpool --- */
/* CPUProgram jumps to offset 0, so the ENTRY must be the first definition emitted.
   Putting _group first makes every call execute _group with a garbage group index: it runs one
   quarter of the work and never reaches the pool. That is measured, not hypothetical. */
static void E_8192_3_part(unsigned char *restrict args_16, int group);
static void E_8192_3_group(void **ctx, int unused, int group);
void E_8192_3(unsigned char *restrict args_16) {
  void *ctx[1];
  ctx[0] = (void *)args_16;
  /* The target must be loaded from memory. A materialised constant call never reaches the
     pool through jit_loader (measured: returns nonzero, fallback runs, no speedup), while this
     volatile round-trip does (measured: rc=0 and the workers write the output). */
  volatile unsigned long target[2];
  target[0] = 547689924828ULL >> 32; target[1] = 547689924828ULL & 0xFFFFFFFFUL;
  unsigned long addr = (target[0] << 32) | target[1];
  rk_dispatch_t *fp = (rk_dispatch_t *)addr;
  if (fp(E_8192_3_group, ctx, 4) != 0)
    for (int g = 0; g < 4; g++) E_8192_3_part(args_16, g);
}
static void E_8192_3_group(void **ctx, int unused, int group) {
  (void)unused;
  E_8192_3_part((unsigned char *)ctx[0], group);
}
static void E_8192_3_part(unsigned char *restrict args_16, int group) {
  unsigned long val0 = (*(((unsigned long*)(args_16))+0));
  unsigned long val1 = (*(((unsigned long*)(args_16))+1));
  for (int Lidx0 = 8192 * group / 4; Lidx0 < 8192 * (group + 1) / 4; Lidx0++) {
    int alu0 = (Lidx0*3);
    float val2 = (*(((float*)(val1))+(alu0+8192)));
    float val3 = (*(((float*)(val1))+(alu0+8193)));
    float val4 = (*(((float*)(val1))+(alu0+8194)));
    *(((float*)(val0))+(alu0+1)) = val3;
    *(((float*)(val0))+(alu0+2)) = val4;
    *(((float*)(val0))+alu0) = val2;
  }

}

