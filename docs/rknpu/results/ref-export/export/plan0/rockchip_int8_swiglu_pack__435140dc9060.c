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
  }typedef signed char char4 __attribute__((aligned(1),ext_vector_type(4)));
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
  typedef unsigned uint4 __attribute__((aligned(16),ext_vector_type(4)));
  static __attribute__((always_inline)) float4 project(const int *const *raw,const float *const *sa,const float *sw,int row,int column) {
    if(row>=0 && row<1 && column>=0 && column<6144) {
        int position=0+(row-0)*6144+column-0;
        float4 value=__builtin_convertvector(*(const int4*)(raw[0]+position),float4);
        return (value*(float4)sa[0][row-0])*(*(const float4*)(sw+column));
      }if(row>=0 && row<1 && column>=6144 && column<12288) {
        int position=6144+(row-0)*6144+column-6144;
        float4 value=__builtin_convertvector(*(const int4*)(raw[0]+position),float4);
        return (value*(float4)sa[0][row-0])*(*(const float4*)(sw+column));
      }if(row>=0 && row<1 && column>=12288 && column<18432) {
        int position=12288+(row-0)*6144+column-12288;
        float4 value=__builtin_convertvector(*(const int4*)(raw[0]+position),float4);
        return (value*(float4)sa[0][row-0])*(*(const float4*)(sw+column));
      }return (float4)__builtin_nanf("");
  }
  static void part_g0(unsigned char *out,const int *const *raw,const float *const *sa,const float *sw,float *scales,int active,int begin,int end) {
    for(int row=begin;row<end;row++) {
      int first=row/64*64,count=1-first<64?1-first:64;
      unsigned char *base=out+0+first*4096+first/64*256;
      signed char *dest=(signed char*)(base+((count*4+63)/64)*64)+(row-first)*4096;
      if(row>=active) {((float*)base)[row-first]=scales[0+row]=1e-8f;
        for(int c=0;c<4096;c++)dest[c]=0;continue;}
      float values[4096] __attribute__((aligned(16)));float4 maximum={0};uint4 bad={0};
      if(row>=0 && row<1) {for(int c=0;c<3072;c+=4) {
        float4 g=(__builtin_convertvector(*(const int4*)(raw[0]+(0+(row-0)*6144+c)),float4)*
          (float4)sa[0][row-0])*(*(const float4*)(sw+0+c)),u=(__builtin_convertvector(*(const int4*)(raw[0]+(9216+(row-0)*6144+c)),float4)*
          (float4)sa[0][row-0])*(*(const float4*)(sw+9216+c));
        float4 exponent=g*-1.4426950216293335f;
        float4 sigmoid=1.0f/(1.0f+rockchip_exp2_vector(exponent));float4 value=(g*sigmoid)*u;*(float4*)(values+c)=value;
        uint4 bits=__builtin_bit_cast(uint4,value);bad|=(bits&(uint4)0x7f800000)==(uint4)0x7f800000;
        float4 a=value>=(float4)0?value:-value;maximum=a>maximum?a:maximum;
      }for(int c=3072;c<4096;c+=4) {
        float4 g=(__builtin_convertvector(*(const int4*)(raw[0]+(0+(row-0)*6144+c)),float4)*
          (float4)sa[0][row-0])*(*(const float4*)(sw+0+c)),u=(__builtin_convertvector(*(const int4*)(raw[0]+(9216+(row-0)*6144+c)),float4)*
          (float4)sa[0][row-0])*(*(const float4*)(sw+9216+c));
        float4 exponent=g*-1.4426950216293335f;
        float4 sigmoid=1.0f/(1.0f+rockchip_exp2_vector(exponent));float4 value=(g*sigmoid)*u;*(float4*)(values+c)=value;
        uint4 bits=__builtin_bit_cast(uint4,value);bad|=(bits&(uint4)0x7f800000)==(uint4)0x7f800000;
        float4 a=value>=(float4)0?value:-value;maximum=a>maximum?a:maximum;
      }}
      float largest=maximum[0];for(int j=1;j<4;j++)if(maximum[j]>largest)largest=maximum[j];
      int invalid=__builtin_reduce_or(bad)!=0;float scale=largest/127.0f;if(scale<1e-8f)scale=1e-8f;
      ((float*)base)[row-first]=scales[0+row]=invalid?__builtin_nanf(""):scale;
      float inverse=1.0f/scale;int c=0;
      for(;c<4096;c+=4){float4 value=invalid?(float4)0:*(const float4*)(values+c);
        *(char4*)(dest+c)=rockchip_quantize_vector(value,inverse);}
      for(;c<4096;c++)dest[c]=0;
    }
  } static void part_g1(unsigned char *out,const int *const *raw,const float *const *sa,const float *sw,float *scales,int active,int begin,int end) {
    for(int row=begin;row<end;row++) {
      int first=row/64*64,count=1-first<64?1-first:64;
      unsigned char *base=out+4160+first*4096+first/64*256;
      signed char *dest=(signed char*)(base+((count*4+63)/64)*64)+(row-first)*4096;
      if(row>=active) {((float*)base)[row-first]=scales[1+row]=1e-8f;
        for(int c=0;c<4096;c++)dest[c]=0;continue;}
      float values[4096] __attribute__((aligned(16)));float4 maximum={0};uint4 bad={0};
      if(row>=0 && row<1) {for(int c=0;c<2048;c+=4) {
        float4 g=(__builtin_convertvector(*(const int4*)(raw[0]+(4096+(row-0)*6144+c)),float4)*
          (float4)sa[0][row-0])*(*(const float4*)(sw+4096+c)),u=(__builtin_convertvector(*(const int4*)(raw[0]+(13312+(row-0)*6144+c)),float4)*
          (float4)sa[0][row-0])*(*(const float4*)(sw+13312+c));
        float4 exponent=g*-1.4426950216293335f;
        float4 sigmoid=1.0f/(1.0f+rockchip_exp2_vector(exponent));float4 value=(g*sigmoid)*u;*(float4*)(values+c)=value;
        uint4 bits=__builtin_bit_cast(uint4,value);bad|=(bits&(uint4)0x7f800000)==(uint4)0x7f800000;
        float4 a=value>=(float4)0?value:-value;maximum=a>maximum?a:maximum;
      }for(int c=2048;c<4096;c+=4) {
        float4 g=(__builtin_convertvector(*(const int4*)(raw[0]+(4096+(row-0)*6144+c)),float4)*
          (float4)sa[0][row-0])*(*(const float4*)(sw+4096+c)),u=(__builtin_convertvector(*(const int4*)(raw[0]+(13312+(row-0)*6144+c)),float4)*
          (float4)sa[0][row-0])*(*(const float4*)(sw+13312+c));
        float4 exponent=g*-1.4426950216293335f;
        float4 sigmoid=1.0f/(1.0f+rockchip_exp2_vector(exponent));float4 value=(g*sigmoid)*u;*(float4*)(values+c)=value;
        uint4 bits=__builtin_bit_cast(uint4,value);bad|=(bits&(uint4)0x7f800000)==(uint4)0x7f800000;
        float4 a=value>=(float4)0?value:-value;maximum=a>maximum?a:maximum;
      }}
      float largest=maximum[0];for(int j=1;j<4;j++)if(maximum[j]>largest)largest=maximum[j];
      int invalid=__builtin_reduce_or(bad)!=0;float scale=largest/127.0f;if(scale<1e-8f)scale=1e-8f;
      ((float*)base)[row-first]=scales[1+row]=invalid?__builtin_nanf(""):scale;
      float inverse=1.0f/scale;int c=0;
      for(;c<4096;c+=4){float4 value=invalid?(float4)0:*(const float4*)(values+c);
        *(char4*)(dest+c)=rockchip_quantize_vector(value,inverse);}
      for(;c<4096;c++)dest[c]=0;
    }
  } static void part_g2(unsigned char *out,const int *const *raw,const float *const *sa,const float *sw,float *scales,int active,int begin,int end) {
    for(int row=begin;row<end;row++) {
      int first=row/128*128,count=1-first<128?1-first:128;
      unsigned char *base=out+8320+first*1024+first/128*512;
      signed char *dest=(signed char*)(base+((count*4+63)/64)*64)+(row-first)*1024;
      if(row>=active) {((float*)base)[row-first]=scales[2+row]=1e-8f;
        for(int c=0;c<1024;c++)dest[c]=0;continue;}
      float values[1024] __attribute__((aligned(16)));float4 maximum={0};uint4 bad={0};
      if(row>=0 && row<1) {for(int c=0;c<1024;c+=4) {
        float4 g=(__builtin_convertvector(*(const int4*)(raw[0]+(8192+(row-0)*6144+c)),float4)*
          (float4)sa[0][row-0])*(*(const float4*)(sw+8192+c)),u=(__builtin_convertvector(*(const int4*)(raw[0]+(17408+(row-0)*6144+c)),float4)*
          (float4)sa[0][row-0])*(*(const float4*)(sw+17408+c));
        float4 exponent=g*-1.4426950216293335f;
        float4 sigmoid=1.0f/(1.0f+rockchip_exp2_vector(exponent));float4 value=(g*sigmoid)*u;*(float4*)(values+c)=value;
        uint4 bits=__builtin_bit_cast(uint4,value);bad|=(bits&(uint4)0x7f800000)==(uint4)0x7f800000;
        float4 a=value>=(float4)0?value:-value;maximum=a>maximum?a:maximum;
      }}
      float largest=maximum[0];for(int j=1;j<4;j++)if(maximum[j]>largest)largest=maximum[j];
      int invalid=__builtin_reduce_or(bad)!=0;float scale=largest/127.0f;if(scale<1e-8f)scale=1e-8f;
      ((float*)base)[row-first]=scales[2+row]=invalid?__builtin_nanf(""):scale;
      float inverse=1.0f/scale;int c=0;
      for(;c<1024;c+=4){float4 value=invalid?(float4)0:*(const float4*)(values+c);
        *(char4*)(dest+c)=rockchip_quantize_vector(value,inverse);}
      for(;c<1024;c++)dest[c]=0;
    }
  }
  static void part(unsigned char *out,const int *const *raw,const float *const *sa,const float *sw,float *scales,int active,int begin,int end) {
    part_g0(out,raw,sa,sw,scales,active,begin,end); part_g1(out,raw,sa,sw,scales,active,begin,end); part_g2(out,raw,sa,sw,scales,active,begin,end);
  }
  
  void rockchip_int8_swiglu_pack(unsigned char *out,const int *r0,const float *a0,const float *sw,const int *active,float *scales) {
    if(*active<1 || *active>1)__builtin_trap();const int *raw[1]={r0};
    const float *sa[1]={a0};for(int i=4;i<64;i++)out[0+i]=0;for(int i=4;i<64;i++)out[4160+i]=0;for(int i=4;i<64;i++)out[8320+i]=0;part(out,raw,sa,sw,scales,*active,0,1);
  }