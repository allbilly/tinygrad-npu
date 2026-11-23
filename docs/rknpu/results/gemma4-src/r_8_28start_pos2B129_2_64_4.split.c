typedef float float4 __attribute__((aligned(4),ext_vector_type(4)));

typedef void rk_fn_t(void **, int, int);
typedef int rk_dispatch_t(rk_fn_t *, void **, int);

/* --- 4-way split over Lidx1 of 8 iterations, dispatched through librkpool --- */
/* CPUProgram jumps to offset 0, so the ENTRY must be the first definition emitted.
   Putting _group first makes every call execute _group with a garbage group index: it runs one
   quarter of the work and never reaches the pool. That is measured, not hypothetical. */
static void r_8_28start_pos2B129_2_64_4_part(unsigned char *restrict args_40, int group);
static void r_8_28start_pos2B129_2_64_4_group(void **ctx, int unused, int group);
void r_8_28start_pos2B129_2_64_4(unsigned char *restrict args_40) {
  void *ctx[1];
  ctx[0] = (void *)args_40;
  /* The target must be loaded from memory. A materialised constant call never reaches the
     pool through jit_loader (measured: returns nonzero, fallback runs, no speedup), while this
     volatile round-trip does (measured: rc=0 and the workers write the output). */
  volatile unsigned long target[2];
  target[0] = 547218590192ULL >> 32; target[1] = 547218590192ULL & 0xFFFFFFFFUL;
  unsigned long addr = (target[0] << 32) | target[1];
  rk_dispatch_t *fp = (rk_dispatch_t *)addr;
  if (fp(r_8_28start_pos2B129_2_64_4_group, ctx, 4) != 0)
    for (int g = 0; g < 4; g++) r_8_28start_pos2B129_2_64_4_part(args_40, g);
}
static void r_8_28start_pos2B129_2_64_4_group(void **ctx, int unused, int group) {
  (void)unused;
  r_8_28start_pos2B129_2_64_4_part((unsigned char *)ctx[0], group);
}
static void r_8_28start_pos2B129_2_64_4_part(unsigned char *restrict args_40, int group) {
  float buf0[1];
  int val0 = (*(((int*)(args_40))+8));
  unsigned long val1 = (*(((unsigned long*)(args_40))+0));
  unsigned long val2 = (*(((unsigned long*)(args_40))+1));
  unsigned long val3 = (*(((unsigned long*)(args_40))+2));
  unsigned long val4 = (*(((unsigned long*)(args_40))+3));
  int alu0 = (val0+1);
  for (int Lidx1 = 8 * group / 4; Lidx1 < 8 * (group + 1) / 4; Lidx1++) {
    for (int Lidx2 = 0; Lidx2 < alu0; Lidx2++) {
      int alu1 = ((((val0<<9)+512)*Lidx1)+Lidx2);
      int alu2 = ((alu1%alu0)<<9);
      *(buf0+0) = 0.0f;
      for (int Lidx0_0 = 0; Lidx0_0 < 2; Lidx0_0++) {
        _Bool alu4 = (Lidx0_0<1);
        for (int Lidx0_1 = 0; Lidx0_1 < 64; Lidx0_1++) {
          int alu5 = (Lidx0_1<<2);
          int alu6 = ((Lidx0_0<<8)+alu5+(alu1/alu0));
          __fp16 val5 = (*(((__fp16*)(val4))+(alu2+((alu6+1)&511))));
          __fp16 val6 = (*(((__fp16*)(val4))+(alu2+((alu6+2)&511))));
          __fp16 val7 = (*(((__fp16*)(val4))+(alu2+((alu6+3)&511))));
          __fp16 val8 = (*(((__fp16*)(val4))+(alu2+(alu6&511))));
          int alu7 = (alu5+(Lidx1<<8));
          float4 val9 = (*((float4*)((((float*)(val2))+alu7))));
          float4 val10 = (*((float4*)((((float*)(val3))+alu7))));
          float alu8 = (alu4?val9[0]:val10[0]);
          float alu9 = (alu4?val9[1]:val10[1]);
          float alu10 = (alu4?val9[2]:val10[2]);
          float alu11 = (alu4?val9[3]:val10[3]);
          *(buf0+0) = ((*(buf0+0))+(alu8*((float)(val8)))+(alu9*((float)(val5)))+(alu10*((float)(val6)))+(alu11*((float)(val7))));
        }
      }
      float alu15 = ((val0<Lidx2)?((float)(-__builtin_inff())):0.0f);
      *(((float*)(val1))+((Lidx1<<9)+Lidx2)) = ((*(buf0+0))+alu15);
    }
  }

}

