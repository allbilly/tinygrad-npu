static void shared_work_callback(void**,int,int);
typedef float float4 __attribute__((aligned(4),ext_vector_type(4)));
  typedef int int4 __attribute__((aligned(4),ext_vector_type(4)));
  static void part(float *out,const int *const *raw,const float *const *sa,const float *sw,int begin,int end){for(int row=begin;row<end;row++) {
      int tile=row/64,local=row%64,m=tile==1?64:64;
      const int *source=raw[tile]+0*m;const int blocked[2]={0,0};
      float *dest=out+row*1536+0;
      const float *scales=sw+0;float a=sa[tile][local];int c=0;
      for(;c+3<512;c+=4){int index=blocked[tile]?(c/4*m+local)*4:local*512+c;
        float4 value=__builtin_convertvector(*(const int4*)(source+index),float4);
        *(float4*)(dest+c)=(value*(float4)a)*(*(const float4*)(scales+c));}
      for(;c<512;c++){int index=blocked[tile]?(c/4*m+local)*4+c%4:local*512+c;
        dest[c]=((float)source[index]*a)*scales[c];}
    }for(int row=begin;row<end;row++) {
      int tile=row/64,local=row%64,m=tile==1?64:64;
      const int *source=raw[tile]+512*m;const int blocked[2]={0,0};
      float *dest=out+row*1536+512;
      const float *scales=sw+512;float a=sa[tile][local];int c=0;
      for(;c+3<512;c+=4){int index=blocked[tile]?(c/4*m+local)*4:local*512+c;
        float4 value=__builtin_convertvector(*(const int4*)(source+index),float4);
        *(float4*)(dest+c)=(value*(float4)a)*(*(const float4*)(scales+c));}
      for(;c<512;c++){int index=blocked[tile]?(c/4*m+local)*4+c%4:local*512+c;
        dest[c]=((float)source[index]*a)*scales[c];}
    }for(int row=begin;row<end;row++) {
      int tile=row/64,local=row%64,m=tile==1?64:64;
      const int *source=raw[tile]+1024*m;const int blocked[2]={0,0};
      float *dest=out+row*1536+1024;
      const float *scales=sw+1024;float a=sa[tile][local];int c=0;
      for(;c+3<512;c+=4){int index=blocked[tile]?(c/4*m+local)*4:local*512+c;
        float4 value=__builtin_convertvector(*(const int4*)(source+index),float4);
        *(float4*)(dest+c)=(value*(float4)a)*(*(const float4*)(scales+c));}
      for(;c<512;c++){int index=blocked[tile]?(c/4*m+local)*4+c%4:local*512+c;
        dest[c]=((float)source[index]*a)*scales[c];}
    }}
  typedef unsigned long thread_t;
  extern int pthread_create(thread_t*,const void*,void*(*)(void*),void*);
  extern int pthread_join(thread_t,void**);
  typedef struct {float *out;const int *const *raw;const float *const *sa;const float *sw;int begin,end;} Work;
  static void *worker(void *p){Work *w=p;part(w->out,w->raw,w->sa,w->sw,w->begin,w->end);return (void*)0;}
  void rockchip_dequantize(float *out,const int *r0,const int *r1,const float *a0,const float *a1,const float *sw){const int *raw[2]={r0,r1};
    const float *sa[2]={a0,a1};Work work[4];
    for(int i=0;i<4;i++)work[i]=(Work){out,raw,sa,sw,128*i/4,128*(i+1)/4};
    void *shared_args[4]={work,0,0,0};
    if(((int(*)(void(*)(void**,int,int),void**,int))548072075264ULL)(shared_work_callback,shared_args,0)){
      for(int i=0;i<4;i++)worker(work+i);
    }}
    static void shared_work_callback(void **args,int unused,int group) {
      (void)unused;worker(((Work*)args[0])+group);
    }
  