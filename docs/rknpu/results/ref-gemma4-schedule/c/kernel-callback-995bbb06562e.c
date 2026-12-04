/* ONPU_EXACT_ROW_PARTITION */
typedef float float4 __attribute__((aligned(16),ext_vector_type(4)));
static void r_8_128_128_4_serial(float* restrict data0_1024, float* restrict data1_655360) {
  float buf0[1];
  for (int Lidx1 = 0; Lidx1 < 8; Lidx1++) {
    for (int Lidx2 = 0; Lidx2 < 128; Lidx2++) {
      *(buf0+0) = 0.0f;
      for (int Lidx0 = 0; Lidx0 < 128; Lidx0++) {
        float4 val0 = (*((float4*)((data1_655360+((Lidx0<<2)+(Lidx1<<9)+(Lidx2*5120))))));
        *(buf0+0) = ((*(buf0+0))+(val0[0]*val0[0])+(val0[1]*val0[1])+(val0[2]*val0[2])+(val0[3]*val0[3]));
      }
      *(data0_1024+((Lidx1<<7)+Lidx2)) = __builtin_sqrtf((((*(buf0+0))*0.001953125f)+9.999999974752427e-07f));
    }
  }
}

static void r_8_128_128_4_part(float* restrict data0_1024, float* restrict data1_655360,int worker) {
  float buf0[1];
  for (int Lidx1 = 0; Lidx1 < 8; Lidx1++) {
    for (int Lidx2 = (128)*worker/4; Lidx2 < (128)*(worker+1)/4; Lidx2++) {
      *(buf0+0) = 0.0f;
      for (int Lidx0 = 0; Lidx0 < 128; Lidx0++) {
        float4 val0 = (*((float4*)((data1_655360+((Lidx0<<2)+(Lidx1<<9)+(Lidx2*5120))))));
        *(buf0+0) = ((*(buf0+0))+(val0[0]*val0[0])+(val0[1]*val0[1])+(val0[2]*val0[2])+(val0[3]*val0[3]));
      }
      *(data0_1024+((Lidx1<<7)+Lidx2)) = __builtin_sqrtf((((*(buf0+0))*0.001953125f)+9.999999974752427e-07f));
    }
  }
}

  typedef struct {float* data0_1024;float* data1_655360;} PoolWork;
  static void callback(void**args,int unused,int worker) {PoolWork*w=args[0];r_8_128_128_4_part(w->data0_1024,w->data1_655360,worker);}
  static int overlap(const void*a,unsigned long an,const void*b,unsigned long bn) {
    unsigned long x=(unsigned long)a,y=(unsigned long)b;return x<=y?y-x<an:x-y<bn;
  }
  void r_8_128_128_4(float* restrict data0_1024, float* restrict data1_655360) {
    if(overlap(data0_1024,4096UL,data1_655360,2621440UL)) {r_8_128_128_4_serial(data0_1024,data1_655360);return;}
    PoolWork work={data0_1024,data1_655360};void*args[4]={&work,0,0,0};
    if(((int(*)(void(*)(void**,int,int),void**,int))548072075264ULL)(callback,args,0)) {r_8_128_128_4_serial(data0_1024,data1_655360);}
  }
  