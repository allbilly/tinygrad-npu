typedef __fp16 __fp164 __attribute__((aligned(2),ext_vector_type(4)));
typedef float float4 __attribute__((aligned(4),ext_vector_type(4)));

typedef void rk_fn_t(void **, int, int);
typedef int rk_dispatch_t(rk_fn_t *, void **, int);

/* --- 4-way split over Lidx1_0 of 8 iterations, dispatched through librkpool --- */
/* CPUProgram jumps to offset 0, so the ENTRY must be the first definition emitted.
   Putting _group first makes every call execute _group with a garbage group index: it runs one
   quarter of the work and never reaches the pool. That is measured, not hypothetical. */
static void r_8_64_4_28start_pos2B129_part(unsigned char *restrict args_32, int group);
static void r_8_64_4_28start_pos2B129_group(void **ctx, int unused, int group);
void r_8_64_4_28start_pos2B129(unsigned char *restrict args_32) {
  void *ctx[1];
  ctx[0] = (void *)args_32;
  /* The target must be loaded from memory. A materialised constant call never reaches the
     pool through jit_loader (measured: returns nonzero, fallback runs, no speedup), while this
     volatile round-trip does (measured: rc=0 and the workers write the output). */
  volatile unsigned long target[2];
  target[0] = 547218590192ULL >> 32; target[1] = 547218590192ULL & 0xFFFFFFFFUL;
  unsigned long addr = (target[0] << 32) | target[1];
  rk_dispatch_t *fp = (rk_dispatch_t *)addr;
  if (fp(r_8_64_4_28start_pos2B129_group, ctx, 4) != 0)
    for (int g = 0; g < 4; g++) r_8_64_4_28start_pos2B129_part(args_32, g);
}
static void r_8_64_4_28start_pos2B129_group(void **ctx, int unused, int group) {
  (void)unused;
  r_8_64_4_28start_pos2B129_part((unsigned char *)ctx[0], group);
}
static void r_8_64_4_28start_pos2B129_part(unsigned char *restrict args_32, int group) {
  float buf0[4];
  int val0 = (*(((int*)(args_32))+6));
  unsigned long val1 = (*(((unsigned long*)(args_32))+0));
  unsigned long val2 = (*(((unsigned long*)(args_32))+1));
  unsigned long val3 = (*(((unsigned long*)(args_32))+2));
  for (int Lidx1_0 = 8 * group / 4; Lidx1_0 < 8 * (group + 1) / 4; Lidx1_0++) {
    for (int Lidx1_1 = 0; Lidx1_1 < 64; Lidx1_1++) {
      int alu0 = (Lidx1_1<<2);
      *(buf0+0) = 0.0f;
      *(buf0+1) = 0.0f;
      *(buf0+2) = 0.0f;
      *(buf0+3) = 0.0f;
      for (int Lidx0 = 0; Lidx0 < (val0+1); Lidx0++) {
        __fp164 val4 = (*((__fp164*)((((__fp16*)(val3))+((Lidx0<<8)+alu0+131072)))));
        float val5 = (*(((float*)(val2))+((Lidx1_0<<9)+Lidx0)));
        *(buf0+0) = ((*(buf0+0))+(val5*((float)(val4[0]))));
        *(buf0+1) = ((*(buf0+1))+(val5*((float)(val4[1]))));
        *(buf0+2) = ((*(buf0+2))+(val5*((float)(val4[2]))));
        *(buf0+3) = ((*(buf0+3))+(val5*((float)(val4[3]))));
      }
      *((float4*)((((float*)(val1))+((Lidx1_0<<8)+alu0)))) = (float4){(*(buf0+0)),(*(buf0+1)),(*(buf0+2)),(*(buf0+3))};
    }
  }

}

