/* ONPU_EXACT_ROW_PARTITION */
typedef float float4 __attribute__((aligned(16),ext_vector_type(4)));
static void r_128_384_4_serial(float* restrict data0_128, float* restrict data1_196608, float* restrict data2_196608, float* restrict data3_196608) {
  float buf0[1];
  for (int Lidx1 = 0; Lidx1 < 128; Lidx1++) {
    *(buf0+0) = 0.0f;
    for (int Lidx0 = 0; Lidx0 < 384; Lidx0++) {
      int alu1 = ((Lidx0<<2)+(Lidx1*1536));
      float4 val0 = (*((float4*)((data1_196608+alu1))));
      float4 val1 = (*((float4*)((data2_196608+alu1))));
      float4 val2 = (*((float4*)((data3_196608+alu1))));
      float alu2 = (val0[0]+val1[0]+val2[0]);
      float alu3 = (val0[1]+val1[1]+val2[1]);
      float alu4 = (val0[2]+val1[2]+val2[2]);
      float alu5 = (val0[3]+val1[3]+val2[3]);
      *(buf0+0) = ((*(buf0+0))+(alu2*alu2)+(alu3*alu3)+(alu4*alu4)+(alu5*alu5));
    }
    *(data0_128+Lidx1) = __builtin_sqrtf((((*(buf0+0))*0.0006510416860692203f)+9.999999974752427e-07f));
  }
}

static void r_128_384_4_part(float* restrict data0_128, float* restrict data1_196608, float* restrict data2_196608, float* restrict data3_196608,int worker) {
  float buf0[1];
  for (int Lidx1 = (128)*worker/4; Lidx1 < (128)*(worker+1)/4; Lidx1++) {
    *(buf0+0) = 0.0f;
    for (int Lidx0 = 0; Lidx0 < 384; Lidx0++) {
      int alu1 = ((Lidx0<<2)+(Lidx1*1536));
      float4 val0 = (*((float4*)((data1_196608+alu1))));
      float4 val1 = (*((float4*)((data2_196608+alu1))));
      float4 val2 = (*((float4*)((data3_196608+alu1))));
      float alu2 = (val0[0]+val1[0]+val2[0]);
      float alu3 = (val0[1]+val1[1]+val2[1]);
      float alu4 = (val0[2]+val1[2]+val2[2]);
      float alu5 = (val0[3]+val1[3]+val2[3]);
      *(buf0+0) = ((*(buf0+0))+(alu2*alu2)+(alu3*alu3)+(alu4*alu4)+(alu5*alu5));
    }
    *(data0_128+Lidx1) = __builtin_sqrtf((((*(buf0+0))*0.0006510416860692203f)+9.999999974752427e-07f));
  }
}

  typedef struct {float* data0_128;float* data1_196608;float* data2_196608;float* data3_196608;} PoolWork;
  static void callback(void**args,int unused,int worker) {PoolWork*w=args[0];r_128_384_4_part(w->data0_128,w->data1_196608,w->data2_196608,w->data3_196608,worker);}
  static int overlap(const void*a,unsigned long an,const void*b,unsigned long bn) {
    unsigned long x=(unsigned long)a,y=(unsigned long)b;return x<=y?y-x<an:x-y<bn;
  }
  void r_128_384_4(float* restrict data0_128, float* restrict data1_196608, float* restrict data2_196608, float* restrict data3_196608) {
    if(overlap(data0_128,512UL,data1_196608,786432UL)||overlap(data0_128,512UL,data2_196608,786432UL)||overlap(data0_128,512UL,data3_196608,786432UL)) {r_128_384_4_serial(data0_128,data1_196608,data2_196608,data3_196608);return;}
    PoolWork work={data0_128,data1_196608,data2_196608,data3_196608};void*args[4]={&work,0,0,0};
    if(((int(*)(void(*)(void**,int,int),void**,int))548072075264ULL)(callback,args,0)) {r_128_384_4_serial(data0_128,data1_196608,data2_196608,data3_196608);}
  }
  