typedef __fp16 __fp164 __attribute__((aligned(2),ext_vector_type(4)));
typedef float float4 __attribute__((aligned(4),ext_vector_type(4)));

typedef void rk_fn_t(void **, int, int);
typedef int rk_dispatch_t(rk_fn_t *, void **, int);

/* --- 4-way split over Lidx1 of 128 iterations, dispatched through librkpool --- */
/* CPUProgram jumps to offset 0, so the ENTRY must be the first definition emitted.
   Putting _group first makes every call execute _group with a garbage group index: it runs one
   quarter of the work and never reaches the pool. That is measured, not hypothetical. */
static void r_128_2_128_4_4_28start_pos2B12829_part(unsigned char *restrict args_32, int group);
static void r_128_2_128_4_4_28start_pos2B12829_group(void **ctx, int unused, int group);
void r_128_2_128_4_4_28start_pos2B12829(unsigned char *restrict args_32) {
  void *ctx[1];
  ctx[0] = (void *)args_32;
  /* The target must be loaded from memory. A materialised constant call never reaches the
     pool through jit_loader (measured: returns nonzero, fallback runs, no speedup), while this
     volatile round-trip does (measured: rc=0 and the workers write the output). */
  volatile unsigned long target[2];
  target[0] = 547218590192ULL >> 32; target[1] = 547218590192ULL & 0xFFFFFFFFUL;
  unsigned long addr = (target[0] << 32) | target[1];
  rk_dispatch_t *fp = (rk_dispatch_t *)addr;
  if (fp(r_128_2_128_4_4_28start_pos2B12829_group, ctx, 4) != 0)
    for (int g = 0; g < 4; g++) r_128_2_128_4_4_28start_pos2B12829_part(args_32, g);
}
static void r_128_2_128_4_4_28start_pos2B12829_group(void **ctx, int unused, int group) {
  (void)unused;
  r_128_2_128_4_4_28start_pos2B12829_part((unsigned char *)ctx[0], group);
}
static void r_128_2_128_4_4_28start_pos2B12829_part(unsigned char *restrict args_32, int group) {
  float buf0[16];
  int val0 = (*(((int*)(args_32))+6));
  unsigned long val1 = (*(((unsigned long*)(args_32))+0));
  unsigned long val2 = (*(((unsigned long*)(args_32))+1));
  unsigned long val3 = (*(((unsigned long*)(args_32))+2));
  int alu0 = (val0+128);
  int alu1 = ((val0<<7)+16384);
  for (int Lidx1 = 128 * group / 4; Lidx1 < 128 * (group + 1) / 4; Lidx1++) {
    for (int Lidx2_0 = 0; Lidx2_0 < 2; Lidx2_0++) {
      int alu2 = (Lidx2_0<<2);
      for (int Lidx2_1 = 0; Lidx2_1 < 128; Lidx2_1++) {
        int alu3 = (Lidx2_1<<2);
        *(buf0+0) = 0.0f;
        *(buf0+1) = 0.0f;
        *(buf0+10) = 0.0f;
        *(buf0+11) = 0.0f;
        *(buf0+12) = 0.0f;
        *(buf0+13) = 0.0f;
        *(buf0+14) = 0.0f;
        *(buf0+15) = 0.0f;
        *(buf0+2) = 0.0f;
        *(buf0+3) = 0.0f;
        *(buf0+4) = 0.0f;
        *(buf0+5) = 0.0f;
        *(buf0+6) = 0.0f;
        *(buf0+7) = 0.0f;
        *(buf0+8) = 0.0f;
        *(buf0+9) = 0.0f;
        for (int Lidx0 = 0; Lidx0 < alu0; Lidx0++) {
          __fp164 val4 = (*((__fp164*)((((__fp16*)(val3))+(((Lidx0&511)<<9)+alu3+((Lidx0>>9)*-262144)+262144)))));
          int alu20 = ((alu1*(alu2+1))+Lidx0);
          float val5 = (*(((float*)(val2))+(((((alu20/alu0)+Lidx1)&1023)*639)+(alu20%alu0))));
          int alu21 = ((alu1*(alu2+2))+Lidx0);
          float val6 = (*(((float*)(val2))+(((((alu21/alu0)+Lidx1)&1023)*639)+(alu21%alu0))));
          int alu22 = ((alu1*(alu2+3))+Lidx0);
          float val7 = (*(((float*)(val2))+(((((alu22/alu0)+Lidx1)&1023)*639)+(alu22%alu0))));
          int alu23 = (((alu1*Lidx2_0)<<2)+Lidx0);
          float val8 = (*(((float*)(val2))+(((((alu23/alu0)+Lidx1)&1023)*639)+(alu23%alu0))));
          float cast0 = ((float)(val4[0]));
          float cast1 = ((float)(val4[1]));
          float cast2 = ((float)(val4[2]));
          float cast3 = ((float)(val4[3]));
          *(buf0+0) = ((*(buf0+0))+(val8*cast0));
          *(buf0+1) = ((*(buf0+1))+(val8*cast1));
          *(buf0+10) = ((*(buf0+10))+(val6*cast2));
          *(buf0+11) = ((*(buf0+11))+(val6*cast3));
          *(buf0+12) = ((*(buf0+12))+(val7*cast0));
          *(buf0+13) = ((*(buf0+13))+(val7*cast1));
          *(buf0+14) = ((*(buf0+14))+(val7*cast2));
          *(buf0+15) = ((*(buf0+15))+(val7*cast3));
          *(buf0+2) = ((*(buf0+2))+(val8*cast2));
          *(buf0+3) = ((*(buf0+3))+(val8*cast3));
          *(buf0+4) = ((*(buf0+4))+(val5*cast0));
          *(buf0+5) = ((*(buf0+5))+(val5*cast1));
          *(buf0+6) = ((*(buf0+6))+(val5*cast2));
          *(buf0+7) = ((*(buf0+7))+(val5*cast3));
          *(buf0+8) = ((*(buf0+8))+(val6*cast0));
          *(buf0+9) = ((*(buf0+9))+(val6*cast1));
        }
        int alu41 = ((Lidx2_0<<11)+alu3+(Lidx1<<12));
        *((float4*)((((float*)(val1))+(alu41+1024)))) = (float4){(*(buf0+8)),(*(buf0+9)),(*(buf0+10)),(*(buf0+11))};
        *((float4*)((((float*)(val1))+(alu41+1536)))) = (float4){(*(buf0+12)),(*(buf0+13)),(*(buf0+14)),(*(buf0+15))};
        *((float4*)((((float*)(val1))+(alu41+512)))) = (float4){(*(buf0+4)),(*(buf0+5)),(*(buf0+6)),(*(buf0+7))};
        *((float4*)((((float*)(val1))+alu41))) = (float4){(*(buf0+0)),(*(buf0+1)),(*(buf0+2)),(*(buf0+3))};
      }
    }
  }

}

