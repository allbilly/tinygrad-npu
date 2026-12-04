/* ONPU_EXACT_ROW_PARTITION */
typedef float float4 __attribute__((aligned(16),ext_vector_type(4)));
static void E_32_512_3_4_serial(float* restrict data0_196608, float* restrict data1_196608, float* restrict data2_196608, float* restrict data3_196608, float* restrict data4_196608, float* restrict data5_128, __fp16* restrict data6_1536) {
  for (int Lidx0 = 0; Lidx0 < 32; Lidx0++) {
    float4 val0 = (*((float4*)((data5_128+(Lidx0<<2)))));
    for (int Lidx1 = 0; Lidx1 < 512; Lidx1++) {
      int alu0 = (Lidx1*3);
      __fp16 val1 = (*(data6_1536+(alu0+1)));
      __fp16 val2 = (*(data6_1536+(alu0+2)));
      __fp16 val3 = (*(data6_1536+alu0));
      int alu1 = ((Lidx0*6144)+alu0);
      int alu2 = (alu1+1);
      float val4 = (*(data1_196608+alu2));
      int alu3 = (alu1+1536);
      float val5 = (*(data1_196608+alu3));
      int alu4 = (alu1+1537);
      float val6 = (*(data1_196608+alu4));
      int alu5 = (alu1+1538);
      float val7 = (*(data1_196608+alu5));
      int alu6 = (alu1+2);
      float val8 = (*(data1_196608+alu6));
      int alu7 = (alu1+3072);
      float val9 = (*(data1_196608+alu7));
      int alu8 = (alu1+3073);
      float val10 = (*(data1_196608+alu8));
      int alu9 = (alu1+3074);
      float val11 = (*(data1_196608+alu9));
      int alu10 = (alu1+4608);
      float val12 = (*(data1_196608+alu10));
      int alu11 = (alu1+4609);
      float val13 = (*(data1_196608+alu11));
      int alu12 = (alu1+4610);
      float val14 = (*(data1_196608+alu12));
      float val15 = (*(data1_196608+alu1));
      float val16 = (*(data2_196608+alu2));
      float val17 = (*(data2_196608+alu3));
      float val18 = (*(data2_196608+alu4));
      float val19 = (*(data2_196608+alu5));
      float val20 = (*(data2_196608+alu6));
      float val21 = (*(data2_196608+alu7));
      float val22 = (*(data2_196608+alu8));
      float val23 = (*(data2_196608+alu9));
      float val24 = (*(data2_196608+alu10));
      float val25 = (*(data2_196608+alu11));
      float val26 = (*(data2_196608+alu12));
      float val27 = (*(data2_196608+alu1));
      float val28 = (*(data3_196608+alu2));
      float val29 = (*(data3_196608+alu3));
      float val30 = (*(data3_196608+alu4));
      float val31 = (*(data3_196608+alu5));
      float val32 = (*(data3_196608+alu6));
      float val33 = (*(data3_196608+alu7));
      float val34 = (*(data3_196608+alu8));
      float val35 = (*(data3_196608+alu9));
      float val36 = (*(data3_196608+alu10));
      float val37 = (*(data3_196608+alu11));
      float val38 = (*(data3_196608+alu12));
      float val39 = (*(data3_196608+alu1));
      float val40 = (*(data4_196608+alu2));
      float val41 = (*(data4_196608+alu3));
      float val42 = (*(data4_196608+alu4));
      float val43 = (*(data4_196608+alu5));
      float val44 = (*(data4_196608+alu6));
      float val45 = (*(data4_196608+alu7));
      float val46 = (*(data4_196608+alu8));
      float val47 = (*(data4_196608+alu9));
      float val48 = (*(data4_196608+alu10));
      float val49 = (*(data4_196608+alu11));
      float val50 = (*(data4_196608+alu12));
      float val51 = (*(data4_196608+alu1));
      float cast0 = ((float)(val1));
      float cast1 = ((float)(val2));
      float cast2 = ((float)(val3));
      *(data0_196608+alu2) = (val4+(((val16+val28+val40)/val0[0])*cast0));
      *(data0_196608+alu3) = (val5+(((val17+val29+val41)/val0[1])*cast2));
      *(data0_196608+alu4) = (val6+(((val18+val30+val42)/val0[1])*cast0));
      *(data0_196608+alu5) = (val7+(((val19+val31+val43)/val0[1])*cast1));
      *(data0_196608+alu6) = (val8+(((val20+val32+val44)/val0[0])*cast1));
      *(data0_196608+alu7) = (val9+(((val21+val33+val45)/val0[2])*cast2));
      *(data0_196608+alu8) = (val10+(((val22+val34+val46)/val0[2])*cast0));
      *(data0_196608+alu9) = (val11+(((val23+val35+val47)/val0[2])*cast1));
      *(data0_196608+alu10) = (val12+(((val24+val36+val48)/val0[3])*cast2));
      *(data0_196608+alu11) = (val13+(((val25+val37+val49)/val0[3])*cast0));
      *(data0_196608+alu12) = (val14+(((val26+val38+val50)/val0[3])*cast1));
      *(data0_196608+alu1) = (val15+(((val27+val39+val51)/val0[0])*cast2));
    }
  }
}

static void E_32_512_3_4_part(float* restrict data0_196608, float* restrict data1_196608, float* restrict data2_196608, float* restrict data3_196608, float* restrict data4_196608, float* restrict data5_128, __fp16* restrict data6_1536,int worker) {
  for (int Lidx0 = (32)*worker/4; Lidx0 < (32)*(worker+1)/4; Lidx0++) {
    float4 val0 = (*((float4*)((data5_128+(Lidx0<<2)))));
    for (int Lidx1 = 0; Lidx1 < 512; Lidx1++) {
      int alu0 = (Lidx1*3);
      __fp16 val1 = (*(data6_1536+(alu0+1)));
      __fp16 val2 = (*(data6_1536+(alu0+2)));
      __fp16 val3 = (*(data6_1536+alu0));
      int alu1 = ((Lidx0*6144)+alu0);
      int alu2 = (alu1+1);
      float val4 = (*(data1_196608+alu2));
      int alu3 = (alu1+1536);
      float val5 = (*(data1_196608+alu3));
      int alu4 = (alu1+1537);
      float val6 = (*(data1_196608+alu4));
      int alu5 = (alu1+1538);
      float val7 = (*(data1_196608+alu5));
      int alu6 = (alu1+2);
      float val8 = (*(data1_196608+alu6));
      int alu7 = (alu1+3072);
      float val9 = (*(data1_196608+alu7));
      int alu8 = (alu1+3073);
      float val10 = (*(data1_196608+alu8));
      int alu9 = (alu1+3074);
      float val11 = (*(data1_196608+alu9));
      int alu10 = (alu1+4608);
      float val12 = (*(data1_196608+alu10));
      int alu11 = (alu1+4609);
      float val13 = (*(data1_196608+alu11));
      int alu12 = (alu1+4610);
      float val14 = (*(data1_196608+alu12));
      float val15 = (*(data1_196608+alu1));
      float val16 = (*(data2_196608+alu2));
      float val17 = (*(data2_196608+alu3));
      float val18 = (*(data2_196608+alu4));
      float val19 = (*(data2_196608+alu5));
      float val20 = (*(data2_196608+alu6));
      float val21 = (*(data2_196608+alu7));
      float val22 = (*(data2_196608+alu8));
      float val23 = (*(data2_196608+alu9));
      float val24 = (*(data2_196608+alu10));
      float val25 = (*(data2_196608+alu11));
      float val26 = (*(data2_196608+alu12));
      float val27 = (*(data2_196608+alu1));
      float val28 = (*(data3_196608+alu2));
      float val29 = (*(data3_196608+alu3));
      float val30 = (*(data3_196608+alu4));
      float val31 = (*(data3_196608+alu5));
      float val32 = (*(data3_196608+alu6));
      float val33 = (*(data3_196608+alu7));
      float val34 = (*(data3_196608+alu8));
      float val35 = (*(data3_196608+alu9));
      float val36 = (*(data3_196608+alu10));
      float val37 = (*(data3_196608+alu11));
      float val38 = (*(data3_196608+alu12));
      float val39 = (*(data3_196608+alu1));
      float val40 = (*(data4_196608+alu2));
      float val41 = (*(data4_196608+alu3));
      float val42 = (*(data4_196608+alu4));
      float val43 = (*(data4_196608+alu5));
      float val44 = (*(data4_196608+alu6));
      float val45 = (*(data4_196608+alu7));
      float val46 = (*(data4_196608+alu8));
      float val47 = (*(data4_196608+alu9));
      float val48 = (*(data4_196608+alu10));
      float val49 = (*(data4_196608+alu11));
      float val50 = (*(data4_196608+alu12));
      float val51 = (*(data4_196608+alu1));
      float cast0 = ((float)(val1));
      float cast1 = ((float)(val2));
      float cast2 = ((float)(val3));
      *(data0_196608+alu2) = (val4+(((val16+val28+val40)/val0[0])*cast0));
      *(data0_196608+alu3) = (val5+(((val17+val29+val41)/val0[1])*cast2));
      *(data0_196608+alu4) = (val6+(((val18+val30+val42)/val0[1])*cast0));
      *(data0_196608+alu5) = (val7+(((val19+val31+val43)/val0[1])*cast1));
      *(data0_196608+alu6) = (val8+(((val20+val32+val44)/val0[0])*cast1));
      *(data0_196608+alu7) = (val9+(((val21+val33+val45)/val0[2])*cast2));
      *(data0_196608+alu8) = (val10+(((val22+val34+val46)/val0[2])*cast0));
      *(data0_196608+alu9) = (val11+(((val23+val35+val47)/val0[2])*cast1));
      *(data0_196608+alu10) = (val12+(((val24+val36+val48)/val0[3])*cast2));
      *(data0_196608+alu11) = (val13+(((val25+val37+val49)/val0[3])*cast0));
      *(data0_196608+alu12) = (val14+(((val26+val38+val50)/val0[3])*cast1));
      *(data0_196608+alu1) = (val15+(((val27+val39+val51)/val0[0])*cast2));
    }
  }
}

  typedef struct {float* data0_196608;float* data1_196608;float* data2_196608;float* data3_196608;float* data4_196608;float* data5_128;__fp16* data6_1536;} PoolWork;
  static void callback(void**args,int unused,int worker) {PoolWork*w=args[0];E_32_512_3_4_part(w->data0_196608,w->data1_196608,w->data2_196608,w->data3_196608,w->data4_196608,w->data5_128,w->data6_1536,worker);}
  static int overlap(const void*a,unsigned long an,const void*b,unsigned long bn) {
    unsigned long x=(unsigned long)a,y=(unsigned long)b;return x<=y?y-x<an:x-y<bn;
  }
  void E_32_512_3_4(float* restrict data0_196608, float* restrict data1_196608, float* restrict data2_196608, float* restrict data3_196608, float* restrict data4_196608, float* restrict data5_128, __fp16* restrict data6_1536) {
    if(overlap(data0_196608,786432UL,data1_196608,786432UL)||overlap(data0_196608,786432UL,data2_196608,786432UL)||overlap(data0_196608,786432UL,data3_196608,786432UL)||overlap(data0_196608,786432UL,data4_196608,786432UL)||overlap(data0_196608,786432UL,data5_128,512UL)||overlap(data0_196608,786432UL,data6_1536,3072UL)) {E_32_512_3_4_serial(data0_196608,data1_196608,data2_196608,data3_196608,data4_196608,data5_128,data6_1536);return;}
    PoolWork work={data0_196608,data1_196608,data2_196608,data3_196608,data4_196608,data5_128,data6_1536};void*args[4]={&work,0,0,0};
    if(((int(*)(void(*)(void**,int,int),void**,int))548072075264ULL)(callback,args,0)) {E_32_512_3_4_serial(data0_196608,data1_196608,data2_196608,data3_196608,data4_196608,data5_128,data6_1536);}
  }
  