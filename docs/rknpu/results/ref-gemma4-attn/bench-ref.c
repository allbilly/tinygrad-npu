#define HEADS 8
#define KV_HEADS 1
#define DIM 256
#define CONTEXT 512
#define TOKENS 128
#define TOTAL 128
typedef float float4 __attribute__((aligned(16),ext_vector_type(4)));
  typedef __fp16 half4 __attribute__((aligned(8),ext_vector_type(4)));
  
  
  extern float expf(float);
  static void attention_part(float*,const float*,const __fp16*,int,int,int,int);
  typedef unsigned long thread_t;
  extern int pthread_create(thread_t*,const void*,void*(*)(void*),void*);
  extern int pthread_join(thread_t,void**);
  typedef struct {float *out;const float *query;const __fp16 *cache;int total,rows,begin,end;} Work;
  static void *attention_worker(void*);
  void rockchip_cpu_attention(float *out,const float *query,const __fp16 *cache) {
    const int total=128,active_rows=128;
    if(active_rows<1 || active_rows>128 || total<active_rows || total>512) {
      for(int i=0;i<262144;i++)out[i]=__builtin_nanf("");return;
    }
    if(active_rows<16) attention_part(out,query,cache,total,active_rows,0,8);
    else {
      Work work[4];thread_t threads[3];int created[3];
      for(int i=0;i<4;i++)work[i]=(Work){out,query,cache,total,active_rows,8*i/4,8*(i+1)/4};
      for(int i=0;i<3;i++){
        created[i]=0;
        if(!created[i])attention_part(out,query,cache,total,active_rows,work[i].begin,work[i].end);
      }
      attention_part(out,query,cache,total,active_rows,work[3].begin,work[3].end);
      for(int i=0;i<3;i++)if(created[i])pthread_join(threads[i],(void**)0);
    }
  }
  static void attention_part(float *out,const float *query,const __fp16 *cache,int total,int active_rows,int begin,int end) {
    
    for(int head=begin;head<end;head++) {
      const __fp16 *keys=cache+(head/8)*131072;
      const __fp16 *values=keys+131072;
      int row=0;
      for(;row+4<=active_rows;row+=4) {
    int used[4];for(int i=0;i<4;i++)used[i]=total-active_rows+row+i+1;
    float p[4][512],maximum[4]={-__builtin_inff(),-__builtin_inff(),-__builtin_inff(),-__builtin_inff()};
    const float4 *q0=(const float4*)(query+(head*128+row+0)*256);
const float4 *q1=(const float4*)(query+(head*128+row+1)*256);
const float4 *q2=(const float4*)(query+(head*128+row+2)*256);
const float4 *q3=(const float4*)(query+(head*128+row+3)*256);
    for(int t=0;t<used[3];t++) {
      const half4 *source=(const half4*)(keys+t*256);float4 a0={0},a1={0},a2={0},a3={0};
      for(int c=0;c<64;c++) {float4 key=__builtin_convertvector(source[c],float4);a0=a0+q0[c]*key;
a1=a1+q1[c]*key;
a2=a2+q2[c]*key;
a3=a3+q3[c]*key;}
      if(t<used[0]) {float v=(((a0[0]+a0[1])+a0[2])+a0[3])*0x1.0000000000000p-4f;
    
    p[0][t]=v;if(v>maximum[0])maximum[0]=v;}
if(t<used[1]) {float v=(((a1[0]+a1[1])+a1[2])+a1[3])*0x1.0000000000000p-4f;
    
    p[1][t]=v;if(v>maximum[1])maximum[1]=v;}
if(t<used[2]) {float v=(((a2[0]+a2[1])+a2[2])+a2[3])*0x1.0000000000000p-4f;
    
    p[2][t]=v;if(v>maximum[2])maximum[2]=v;}
if(t<used[3]) {float v=(((a3[0]+a3[1])+a3[2])+a3[3])*0x1.0000000000000p-4f;
    
    p[3][t]=v;if(v>maximum[3])maximum[3]=v;}
    }
    
    for(int i=0;i<4;i++) {
      float sum=0;for(int t=0;t<used[i];t++) {p[i][t]=expf(p[i][t]-maximum[i]);sum+=p[i][t];}
      for(int t=0;t<used[i];t++)p[i][t]/=sum;
    }
    for(int i=0;i<4;i++) {
      for(int t=used[i];t<used[3];t++)p[i][t]=0;
    }
    for(int c=0;c<64;c+=2) {
      float4 a00={0},a01={0},a10={0},a11={0},a20={0},a21={0},a30={0},a31={0};
      for(int t=0;t<used[0];t++) {const half4 *value=(const half4*)(values+t*256);float4 v0=__builtin_convertvector(value[c+0],float4);
float4 v1=__builtin_convertvector(value[c+1],float4);a00=a00+v0*(float4)p[0][t];
a01=a01+v1*(float4)p[0][t];
a10=a10+v0*(float4)p[1][t];
a11=a11+v1*(float4)p[1][t];
a20=a20+v0*(float4)p[2][t];
a21=a21+v1*(float4)p[2][t];
a30=a30+v0*(float4)p[3][t];
a31=a31+v1*(float4)p[3][t];}
      for(int t=used[0];t<used[3];t++) {const half4 *value=(const half4*)(values+t*256);float4 v0=__builtin_convertvector(value[c+0],float4);
float4 v1=__builtin_convertvector(value[c+1],float4);if(t<used[0]) {a00=a00+v0*(float4)p[0][t];a01=a01+v1*(float4)p[0][t];}
if(t<used[1]) {a10=a10+v0*(float4)p[1][t];a11=a11+v1*(float4)p[1][t];}
if(t<used[2]) {a20=a20+v0*(float4)p[2][t];a21=a21+v1*(float4)p[2][t];}
if(t<used[3]) {a30=a30+v0*(float4)p[3][t];a31=a31+v1*(float4)p[3][t];}}
      ((float4*)(out+(head*128+row+0)*256))[c+0]=a00;
((float4*)(out+(head*128+row+0)*256))[c+1]=a01;
((float4*)(out+(head*128+row+1)*256))[c+0]=a10;
((float4*)(out+(head*128+row+1)*256))[c+1]=a11;
((float4*)(out+(head*128+row+2)*256))[c+0]=a20;
((float4*)(out+(head*128+row+2)*256))[c+1]=a21;
((float4*)(out+(head*128+row+3)*256))[c+0]=a30;
((float4*)(out+(head*128+row+3)*256))[c+1]=a31;
    }
  }
      for(;row<active_rows;row++) {
      const int used=total-active_rows+row+1;
      const int first=0;
      const float4 *q=(const float4*)(query+(head*128+row)*256);
      float scores[512],maximum=-__builtin_inff(),denominator=0.0f;
      for(int t=first;t<used;t++) {
        const half4 *key=(const half4*)(keys+t*256);float4 acc={0};
        for(int c=0;c<64;c++)acc=acc+q[c]*__builtin_convertvector(key[c],float4);
        float score=((acc[0]+acc[1])+acc[2])+acc[3];
        scores[t]=score*0x1.0000000000000p-4f;
        
        if(scores[t]>maximum)maximum=scores[t];
      }
      for(int t=first;t<used;t++){scores[t]=expf(scores[t]-maximum);denominator+=scores[t];}
      float4 accum[64]={{0}};
      for(int t=first;t<used;t++) {
        const half4 *value=(const half4*)(values+t*256);float p=scores[t]/denominator;
        for(int c=0;c<64;c++)accum[c]=accum[c]+(float4){p,p,p,p}*__builtin_convertvector(value[c],float4);
      }
      for(int c=0;c<64;c++)((float4*)(out+(head*128+row)*256))[c]=accum[c];
      }
      
    }
  }
  static void *attention_worker(void *opaque) {
    Work *w=(Work*)opaque;attention_part(w->out,w->query,w->cache,w->total,w->rows,w->begin,w->end);return (void*)0;
  }
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

static double now(void) { struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t);
  return t.tv_sec + t.tv_nsec * 1e-9; }
static unsigned rng_state = 12345u;
static float frand(void) { rng_state = rng_state * 1103515245u + 12345u;
  return ((rng_state >> 8) & 0xffff) / 32768.0f - 1.0f; }

int main(int argc, char **argv) {
  const int reps = argc > 1 ? atoi(argv[1]) : 20;
  const size_t nq = (size_t)HEADS * TOKENS * DIM, nk = (size_t)2 * KV_HEADS * CONTEXT * DIM;
  float *q = malloc(nq * 4), *out = calloc(nq, 4);
  __fp16 *kv = malloc(nk * 2);
  for (size_t i = 0; i < nq; i++) q[i] = frand();
  for (size_t i = 0; i < nk; i++) kv[i] = (__fp16)frand();

  for (int r = 0; r < 3; r++) rockchip_cpu_attention(out, q, kv);   /* warm */
  double best = 1e9, total = 0.0;
  for (int r = 0; r < reps; r++) {
    double t0 = now(); rockchip_cpu_attention(out, q, kv); double dt = (now() - t0) * 1e3;
    total += dt; if (dt < best) best = dt;
  }
  double checksum = 0.0;
  for (size_t i = 0; i < nq; i++) checksum += out[i];
  printf("%.3f %.3f %.6f\n", total / reps, best, checksum);
  return 0;
}
