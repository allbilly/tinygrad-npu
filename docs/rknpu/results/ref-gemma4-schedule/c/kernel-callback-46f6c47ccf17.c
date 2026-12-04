/* ONPU_EXACT_ROW_PARTITION */
typedef float float4 __attribute__((aligned(16),ext_vector_type(4)));
static void E_32_512_3_4_serial(float* restrict data0_196608, float* restrict data1_196608, float* restrict data2_196608, float* restrict data3_128, __fp16* restrict data4_1536, __fp16* restrict data5_1) {
  __fp16 val0 = (*(data5_1+0));
  float cast0 = ((float)(val0));
  for (int Lidx0 = 0; Lidx0 < 32; Lidx0++) {
    float4 val1 = (*((float4*)((data3_128+(Lidx0<<2)))));
    for (int Lidx1 = 0; Lidx1 < 512; Lidx1++) {
      int alu0 = (Lidx1*3);
      __fp16 val2 = (*(data4_1536+(alu0+1)));
      __fp16 val3 = (*(data4_1536+(alu0+2)));
      __fp16 val4 = (*(data4_1536+alu0));
      int alu1 = ((Lidx0*6144)+alu0);
      int alu2 = (alu1+1);
      float val5 = (*(data1_196608+alu2));
      int alu3 = (alu1+1536);
      float val6 = (*(data1_196608+alu3));
      int alu4 = (alu1+1537);
      float val7 = (*(data1_196608+alu4));
      int alu5 = (alu1+1538);
      float val8 = (*(data1_196608+alu5));
      int alu6 = (alu1+2);
      float val9 = (*(data1_196608+alu6));
      int alu7 = (alu1+3072);
      float val10 = (*(data1_196608+alu7));
      int alu8 = (alu1+3073);
      float val11 = (*(data1_196608+alu8));
      int alu9 = (alu1+3074);
      float val12 = (*(data1_196608+alu9));
      int alu10 = (alu1+4608);
      float val13 = (*(data1_196608+alu10));
      int alu11 = (alu1+4609);
      float val14 = (*(data1_196608+alu11));
      int alu12 = (alu1+4610);
      float val15 = (*(data1_196608+alu12));
      float val16 = (*(data1_196608+alu1));
      float val17 = (*(data2_196608+alu2));
      float val18 = (*(data2_196608+alu3));
      float val19 = (*(data2_196608+alu4));
      float val20 = (*(data2_196608+alu5));
      float val21 = (*(data2_196608+alu6));
      float val22 = (*(data2_196608+alu7));
      float val23 = (*(data2_196608+alu8));
      float val24 = (*(data2_196608+alu9));
      float val25 = (*(data2_196608+alu10));
      float val26 = (*(data2_196608+alu11));
      float val27 = (*(data2_196608+alu12));
      float val28 = (*(data2_196608+alu1));
      float cast1 = ((float)(val2));
      float cast2 = ((float)(val3));
      float cast3 = ((float)(val4));
      *(data0_196608+alu2) = ((val5+((val17/val1[0])*cast1))*cast0);
      *(data0_196608+alu3) = ((val6+((val18/val1[1])*cast3))*cast0);
      *(data0_196608+alu4) = ((val7+((val19/val1[1])*cast1))*cast0);
      *(data0_196608+alu5) = ((val8+((val20/val1[1])*cast2))*cast0);
      *(data0_196608+alu6) = ((val9+((val21/val1[0])*cast2))*cast0);
      *(data0_196608+alu7) = ((val10+((val22/val1[2])*cast3))*cast0);
      *(data0_196608+alu8) = ((val11+((val23/val1[2])*cast1))*cast0);
      *(data0_196608+alu9) = ((val12+((val24/val1[2])*cast2))*cast0);
      *(data0_196608+alu10) = ((val13+((val25/val1[3])*cast3))*cast0);
      *(data0_196608+alu11) = ((val14+((val26/val1[3])*cast1))*cast0);
      *(data0_196608+alu12) = ((val15+((val27/val1[3])*cast2))*cast0);
      *(data0_196608+alu1) = ((val16+((val28/val1[0])*cast3))*cast0);
    }
  }
}

static void E_32_512_3_4_part(float* restrict data0_196608, float* restrict data1_196608, float* restrict data2_196608, float* restrict data3_128, __fp16* restrict data4_1536, __fp16* restrict data5_1,int worker) {
  __fp16 val0 = (*(data5_1+0));
  float cast0 = ((float)(val0));
  for (int Lidx0 = (32)*worker/4; Lidx0 < (32)*(worker+1)/4; Lidx0++) {
    float4 val1 = (*((float4*)((data3_128+(Lidx0<<2)))));
    for (int Lidx1 = 0; Lidx1 < 512; Lidx1++) {
      int alu0 = (Lidx1*3);
      __fp16 val2 = (*(data4_1536+(alu0+1)));
      __fp16 val3 = (*(data4_1536+(alu0+2)));
      __fp16 val4 = (*(data4_1536+alu0));
      int alu1 = ((Lidx0*6144)+alu0);
      int alu2 = (alu1+1);
      float val5 = (*(data1_196608+alu2));
      int alu3 = (alu1+1536);
      float val6 = (*(data1_196608+alu3));
      int alu4 = (alu1+1537);
      float val7 = (*(data1_196608+alu4));
      int alu5 = (alu1+1538);
      float val8 = (*(data1_196608+alu5));
      int alu6 = (alu1+2);
      float val9 = (*(data1_196608+alu6));
      int alu7 = (alu1+3072);
      float val10 = (*(data1_196608+alu7));
      int alu8 = (alu1+3073);
      float val11 = (*(data1_196608+alu8));
      int alu9 = (alu1+3074);
      float val12 = (*(data1_196608+alu9));
      int alu10 = (alu1+4608);
      float val13 = (*(data1_196608+alu10));
      int alu11 = (alu1+4609);
      float val14 = (*(data1_196608+alu11));
      int alu12 = (alu1+4610);
      float val15 = (*(data1_196608+alu12));
      float val16 = (*(data1_196608+alu1));
      float val17 = (*(data2_196608+alu2));
      float val18 = (*(data2_196608+alu3));
      float val19 = (*(data2_196608+alu4));
      float val20 = (*(data2_196608+alu5));
      float val21 = (*(data2_196608+alu6));
      float val22 = (*(data2_196608+alu7));
      float val23 = (*(data2_196608+alu8));
      float val24 = (*(data2_196608+alu9));
      float val25 = (*(data2_196608+alu10));
      float val26 = (*(data2_196608+alu11));
      float val27 = (*(data2_196608+alu12));
      float val28 = (*(data2_196608+alu1));
      float cast1 = ((float)(val2));
      float cast2 = ((float)(val3));
      float cast3 = ((float)(val4));
      *(data0_196608+alu2) = ((val5+((val17/val1[0])*cast1))*cast0);
      *(data0_196608+alu3) = ((val6+((val18/val1[1])*cast3))*cast0);
      *(data0_196608+alu4) = ((val7+((val19/val1[1])*cast1))*cast0);
      *(data0_196608+alu5) = ((val8+((val20/val1[1])*cast2))*cast0);
      *(data0_196608+alu6) = ((val9+((val21/val1[0])*cast2))*cast0);
      *(data0_196608+alu7) = ((val10+((val22/val1[2])*cast3))*cast0);
      *(data0_196608+alu8) = ((val11+((val23/val1[2])*cast1))*cast0);
      *(data0_196608+alu9) = ((val12+((val24/val1[2])*cast2))*cast0);
      *(data0_196608+alu10) = ((val13+((val25/val1[3])*cast3))*cast0);
      *(data0_196608+alu11) = ((val14+((val26/val1[3])*cast1))*cast0);
      *(data0_196608+alu12) = ((val15+((val27/val1[3])*cast2))*cast0);
      *(data0_196608+alu1) = ((val16+((val28/val1[0])*cast3))*cast0);
    }
  }
}

  typedef struct {float* data0_196608;float* data1_196608;float* data2_196608;float* data3_128;__fp16* data4_1536;__fp16* data5_1;} PoolWork;
  static void callback(void**args,int unused,int worker) {PoolWork*w=args[0];E_32_512_3_4_part(w->data0_196608,w->data1_196608,w->data2_196608,w->data3_128,w->data4_1536,w->data5_1,worker);}
  static int overlap(const void*a,unsigned long an,const void*b,unsigned long bn) {
    unsigned long x=(unsigned long)a,y=(unsigned long)b;return x<=y?y-x<an:x-y<bn;
  }
  void E_32_512_3_4(float* restrict data0_196608, float* restrict data1_196608, float* restrict data2_196608, float* restrict data3_128, __fp16* restrict data4_1536, __fp16* restrict data5_1) {
    if(overlap(data0_196608,786432UL,data1_196608,786432UL)||overlap(data0_196608,786432UL,data2_196608,786432UL)||overlap(data0_196608,786432UL,data3_128,512UL)||overlap(data0_196608,786432UL,data4_1536,3072UL)||overlap(data0_196608,786432UL,data5_1,2UL)) {E_32_512_3_4_serial(data0_196608,data1_196608,data2_196608,data3_128,data4_1536,data5_1);return;}
    PoolWork work={data0_196608,data1_196608,data2_196608,data3_128,data4_1536,data5_1};void*args[4]={&work,0,0,0};
    if(((int(*)(void(*)(void**,int,int),void**,int))548072075264ULL)(callback,args,0)) {E_32_512_3_4_serial(data0_196608,data1_196608,data2_196608,data3_128,data4_1536,data5_1);}
  }
  