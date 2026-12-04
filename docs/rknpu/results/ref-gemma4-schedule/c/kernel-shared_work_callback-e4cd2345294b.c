static void shared_work_callback(void**,int,int);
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
  }
  static __attribute__((always_inline)) float4 transform(float4 x) {
    float4 y=rockchip_exp2_vector(x*-0x1.89f3b20000000p-4f);
    return (2.0f/(1.0f+y)-1.0f)*0x1.e000000000000p+4f;
  }
  static void part(float *out,const float *input,int first,int last) {
    for(int i=first;i<last;i++)*((float4*)out+i)=transform(*((const float4*)input+i));
  }
  typedef unsigned long Thread;
  extern int pthread_create(Thread*,const void*,void*(*)(void*),void*);
  extern int pthread_join(Thread,void**);
  typedef struct {float *out;const float *input;int first,last;} Work;
  static void *worker(void *p){Work *w=p;part(w->out,w->input,w->first,w->last);return (void*)0;}
  void rockchip_cpu_softcap(float *out,const float *input) {
    Work work[4];
    for(int i=0;i<4;i++)work[i]=(Work){out,input,65536*i/4,65536*(i+1)/4};
    void *shared_args[4]={work,0,0,0};
    if(((int(*)(void(*)(void**,int,int),void**,int))548072075264ULL)(shared_work_callback,shared_args,0)){
      for(int i=0;i<4;i++)worker(work+i);
    }
    
  }
    static void shared_work_callback(void **args,int unused,int group) {
      (void)unused;worker(((Work*)args[0])+group);
    }
  