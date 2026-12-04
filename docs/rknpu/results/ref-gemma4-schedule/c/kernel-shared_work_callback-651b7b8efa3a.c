static void shared_work_callback(void**,int,int);
typedef float float4 __attribute__((aligned(4),ext_vector_type(4)));
  typedef unsigned uint4 __attribute__((aligned(4),ext_vector_type(4)));
  typedef signed char char4 __attribute__((aligned(1),ext_vector_type(4)));
  static __attribute__((always_inline)) float4 rockchip_round_even(float4 x) {
    #if defined(__aarch64__)
    float4 result;__asm__("frintn %0.4s, %1.4s":"=w"(result):"w"(x));return result;
    #else
    return (float4){__builtin_nearbyintf(x[0]),__builtin_nearbyintf(x[1]),__builtin_nearbyintf(x[2]),__builtin_nearbyintf(x[3])};
    #endif
  }
  static __attribute__((always_inline)) char4 rockchip_quantize_vector(float4 x,float inverse) {
    float4 q=rockchip_round_even(x*(float4)inverse);
    q=q>(float4)127?(float4)127:q;q=q<(float4)-127?(float4)-127:q;
    return __builtin_convertvector(q,char4);
  }
  static void part(unsigned char *raw,const float *input,float *scale_out,int begin,int end) {
    float *scales=(float*)raw;signed char *output=(signed char*)(raw+512);
    for(int first=begin;first<end;first+=4) {
      int count=end-first<4?end-first:4;float inverse[4];int invalid[4];
      for(int r=0;r<count;r++) {
        const float *x=input+(first+r)*1536;float4 maximum={0};uint4 bad={0};int i=0;
        for(;i+3<1536;i+=4) {
          float4 v=*(const float4*)(x+i);uint4 bits=*(const uint4*)(x+i);
          bad|=(bits&(uint4)0x7f800000)==(uint4)0x7f800000;
          float4 a=v>=(float4)0?v:-v;maximum=a>maximum?a:maximum;
        }
        float largest=maximum[0];for(int j=1;j<4;j++)if(maximum[j]>largest)largest=maximum[j];
        invalid[r]=__builtin_reduce_or(bad)!=0;
        for(;i<1536;i++){unsigned bits=*((const unsigned*)(x+i));
          invalid[r]|=(bits&0x7f800000)==0x7f800000;float a=__builtin_fabsf(x[i]);if(a>largest)largest=a;}
        float scale=largest/127.0f;if(scale<1e-8f)scale=1e-8f;
        scales[first+r]=scale_out[first+r]=invalid[r]?__builtin_nanf(""):scale;inverse[r]=1.0f/scale;
      }
      for(int c=0;c<1536;c+=16)for(int r=0;r<count;r++) {
        const float *x=input+(first+r)*1536;signed char *dest=output+(c/16*128+first+r)*16;
        for(int j=0;j<16;j+=4) {
          if(c+j+3<1536) {float4 value=invalid[r]?(float4)0:*(const float4*)(x+c+j);
            *(char4*)(dest+j)=rockchip_quantize_vector(value,inverse[r]);}
          else for(int lane=0;lane<4;lane++) {int i=c+j+lane;float q=0;
            if(i<1536 && !invalid[r])q=__builtin_nearbyintf(x[i]*inverse[r]);
            if(q>127)q=127;if(q< -127)q=-127;dest[j+lane]=(signed char)q;
          }
        }
      }
    }
  }
  typedef unsigned long thread_t;
  extern int pthread_create(thread_t*,const void*,void*(*)(void*),void*);
  extern int pthread_join(thread_t,void**);
  typedef struct {unsigned char *raw;const float *input;float *scales;int begin,end;} Work;
  static void *worker(void *p){Work *w=p;part(w->raw,w->input,w->scales,w->begin,w->end);return (void*)0;}
  void rockchip_quantize(unsigned char *raw,const float *input,float *scale_out) {
    for(int i=512;i<512;i++)raw[i]=0;Work work[4];
    for(int i=0;i<4;i++)work[i]=(Work){raw,input,scale_out,128*i/4,128*(i+1)/4};
    void *shared_args[4]={work,0,0,0};
    if(((int(*)(void(*)(void**,int,int),void**,int))548072075264ULL)(shared_work_callback,shared_args,0)){
      for(int i=0;i<4;i++)worker(work+i);
    }
  }
    static void shared_work_callback(void **args,int unused,int group) {
      (void)unused;worker(((Work*)args[0])+group);
    }
  