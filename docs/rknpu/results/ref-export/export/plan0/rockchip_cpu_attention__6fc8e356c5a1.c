typedef float float4 __attribute__((aligned(16),ext_vector_type(4)));
  typedef __fp16 half4 __attribute__((aligned(8),ext_vector_type(4)));
  extern float expf(float);
typedef float float4 __attribute__((aligned(16),ext_vector_type(4)));
  typedef int int4 __attribute__((aligned(16),ext_vector_type(4)));
  typedef __fp16 half4 __attribute__((aligned(8),ext_vector_type(4)));static __attribute__((always_inline)) float4 rockchip_exp2_slow(float4 x) {int4 nan=x!=x;
    float4 safe=((x==(float4)__builtin_inff())|(x==(float4)-__builtin_inff())|nan)?(float4)0:x;
    int4 q=__builtin_convertvector(safe+(safe<0?(float4)-.5f:(float4).5f),int4),q1=q>>1;
    float4 s=safe-__builtin_convertvector(q,float4);
    float4 y=((((((0.00015359208919107914f*s+0.0013392627006396651f)*s+0.009618384763598442f)*s+
      0.055503472685813904f)*s+0.24022644758224487f)*s+0.6931471824645996f)*s+1.0f)*__builtin_bit_cast(float4,(q1+127)<<23)*__builtin_bit_cast(float4,(q-q1+127)<<23);
    y=x>=128?(float4)__builtin_inff():y;
    y=x<-150?(float4)0:y;
    y=nan?(float4)__builtin_nanf(""):y;
    return y;}
  static __attribute__((always_inline)) float4 rockchip_exp2_vector(float4 x) {
    int4 magnitude=__builtin_bit_cast(int4,x)&(int4)0x7fffffff;
    if(__builtin_expect(__builtin_reduce_max(magnitude)>=0x42fa0000,0))return rockchip_exp2_slow(x);
    int4 q=__builtin_convertvector(x+(x<0?(float4)-.5f:(float4).5f),int4);
    float4 s=x-__builtin_convertvector(q,float4);
    float4 y=((((((0.00015359208919107914f*s+0.0013392627006396651f)*s+0.009618384763598442f)*s+
      0.055503472685813904f)*s+0.24022644758224487f)*s+0.6931471824645996f)*s+1.0f);
    return __builtin_bit_cast(float4,__builtin_bit_cast(int4,y)+q*(int4)0x800000);
  }static void rockchip_softmax_vector(float *values,int count,float maximum) {
    float sum=0;int t=0;
    for(;t+3<count;t+=4){float4 x;__builtin_memcpy(&x,values+t,16);
      float4 y=rockchip_exp2_vector((x-(float4)maximum)*(float4)1.4426950216293335f);
      __builtin_memcpy(values+t,&y,16);
      sum+=y[0];sum+=y[1];sum+=y[2];sum+=y[3];
    }
    for(;t<count;t++){values[t]=expf(values[t]-maximum);sum+=values[t];}
    for(t=0;t+3<count;t+=4){float4 x;__builtin_memcpy(&x,values+t,16);x=x/(float4)sum;__builtin_memcpy(values+t,&x,16);}
    for(;t<count;t++)values[t]/=sum;
  }
  
  extern float expf(float);
  static void attention_part(float*,const float*,const __fp16*,int,int,int,int);
  static void pool_part(void **args,int total,int group) {
      attention_part(args[0],args[1],args[2],total,1,(4*group/4)*4,
                     (4*(group+1)/4)*4);
    }
  void rockchip_cpu_attention(float *out,const float *query,const __fp16 *cache,const int *length) {
    const int total=*length,active_rows=1;
    if(active_rows<1 || active_rows>1 || total<active_rows || total>512) {
      for(int i=0;i<4096;i++)out[i]=__builtin_nanf("");return;
    }
    if(total>=16){void *args[4]={out,(void*)query,(void*)cache,0};
      if(!((int(*)(void(*)(void**,int,int),void**,int))548367635104ULL)(pool_part,args,total))return;
    }attention_part(out,query,cache,total,active_rows,0,16);
  }
  static void attention_part(float *out,const float *query,const __fp16 *cache,int total,int active_rows,int begin,int end) {
    for(int kv=begin/4;kv<end/4;kv++) {
    const __fp16 *keys=cache+kv*131072,*values=keys+524288;
    const int first=0;
    float p[4][512],maximum[4]={-__builtin_inff(),-__builtin_inff(),-__builtin_inff(),-__builtin_inff()};const float4 *q0=(const float4*)(query+(kv*4+0)*256);
const float4 *q1=(const float4*)(query+(kv*4+1)*256);
const float4 *q2=(const float4*)(query+(kv*4+2)*256);
const float4 *q3=(const float4*)(query+(kv*4+3)*256);
    for(int t=first;t<total;t++) {const half4 *source=(const half4*)(keys+t*256);float4 a0={0},a1={0},a2={0},a3={0};
      for(int c=0;c<64;c++) {float4 key=__builtin_convertvector(source[c],float4);a0=a0+q0[c]*key;
a1=a1+q1[c]*key;
a2=a2+q2[c]*key;
a3=a3+q3[c]*key;}
      p[0][t]=(((a0[0]+a0[1])+a0[2])+a0[3])*0x1.0000000000000p-4f;
    
    if(p[0][t]>maximum[0])maximum[0]=p[0][t];
p[1][t]=(((a1[0]+a1[1])+a1[2])+a1[3])*0x1.0000000000000p-4f;
    
    if(p[1][t]>maximum[1])maximum[1]=p[1][t];
p[2][t]=(((a2[0]+a2[1])+a2[2])+a2[3])*0x1.0000000000000p-4f;
    
    if(p[2][t]>maximum[2])maximum[2]=p[2][t];
p[3][t]=(((a3[0]+a3[1])+a3[2])+a3[3])*0x1.0000000000000p-4f;
    
    if(p[3][t]>maximum[3])maximum[3]=p[3][t];
    }
    for(int i=0;i<4;i++)rockchip_softmax_vector(p[i]+first,total-first,maximum[i]);
    for(int c=0;c<64;c+=4) {float4 a00={0},a01={0},a02={0},a03={0},a10={0},a11={0},a12={0},a13={0},a20={0},a21={0},a22={0},a23={0},a30={0},a31={0},a32={0},a33={0};
      for(int t=first;t<total;t++) {const half4 *value=(const half4*)(values+t*256);float4 v0=__builtin_convertvector(value[c+0],float4);
float4 v1=__builtin_convertvector(value[c+1],float4);
float4 v2=__builtin_convertvector(value[c+2],float4);
float4 v3=__builtin_convertvector(value[c+3],float4);a00=a00+v0*(float4)p[0][t];
a01=a01+v1*(float4)p[0][t];
a02=a02+v2*(float4)p[0][t];
a03=a03+v3*(float4)p[0][t];
a10=a10+v0*(float4)p[1][t];
a11=a11+v1*(float4)p[1][t];
a12=a12+v2*(float4)p[1][t];
a13=a13+v3*(float4)p[1][t];
a20=a20+v0*(float4)p[2][t];
a21=a21+v1*(float4)p[2][t];
a22=a22+v2*(float4)p[2][t];
a23=a23+v3*(float4)p[2][t];
a30=a30+v0*(float4)p[3][t];
a31=a31+v1*(float4)p[3][t];
a32=a32+v2*(float4)p[3][t];
a33=a33+v3*(float4)p[3][t];}
      ((float4*)(out+(kv*4+0)*256))[c+0]=a00;
((float4*)(out+(kv*4+0)*256))[c+1]=a01;
((float4*)(out+(kv*4+0)*256))[c+2]=a02;
((float4*)(out+(kv*4+0)*256))[c+3]=a03;
((float4*)(out+(kv*4+1)*256))[c+0]=a10;
((float4*)(out+(kv*4+1)*256))[c+1]=a11;
((float4*)(out+(kv*4+1)*256))[c+2]=a12;
((float4*)(out+(kv*4+1)*256))[c+3]=a13;
((float4*)(out+(kv*4+2)*256))[c+0]=a20;
((float4*)(out+(kv*4+2)*256))[c+1]=a21;
((float4*)(out+(kv*4+2)*256))[c+2]=a22;
((float4*)(out+(kv*4+2)*256))[c+3]=a23;
((float4*)(out+(kv*4+3)*256))[c+0]=a30;
((float4*)(out+(kv*4+3)*256))[c+1]=a31;
((float4*)(out+(kv*4+3)*256))[c+2]=a32;
((float4*)(out+(kv*4+3)*256))[c+3]=a33;
    }
  }return;
    for(int head=begin;head<end;head++) {
      const __fp16 *keys=cache+(head/4)*131072;
      const __fp16 *values=keys+524288;
      int row=0;
      
      for(;row<active_rows;row++) {
      const int used=total-active_rows+row+1;
      const int first=0;
      const float4 *q=(const float4*)(query+(head*1+row)*256);
      float scores[512],maximum=-__builtin_inff(),denominator=0.0f;
      for(int t=first;t<used;t++) {
        const half4 *key=(const half4*)(keys+t*256);float4 acc={0};
        for(int c=0;c<64;c++)acc=acc+q[c]*__builtin_convertvector(key[c],float4);
        float score=((acc[0]+acc[1])+acc[2])+acc[3];
        scores[t]=score*0x1.0000000000000p-4f;
        
        if(scores[t]>maximum)maximum=scores[t];
      }
      rockchip_softmax_vector(scores+first,used-first,maximum);denominator=1.0f;
      float4 accum[64]={{0}};
      for(int t=first;t<used;t++) {
        const half4 *value=(const half4*)(values+t*256);float p=scores[t]/denominator;
        for(int c=0;c<64;c++)accum[c]=accum[c]+(float4){p,p,p,p}*__builtin_convertvector(value[c],float4);
      }
      for(int c=0;c<64;c++)((float4*)(out+(head*1+row)*256))[c]=accum[c];
      }
      
    }
  }
  