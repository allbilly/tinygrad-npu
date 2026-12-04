typedef float float4 __attribute__((aligned(4),ext_vector_type(4)));
  typedef int int4 __attribute__((aligned(4),ext_vector_type(4)));
  static void part(float *out,const int *const *raw,const float *const *sa,const float *sw,int begin,int end){for(int row=begin;row<end;row++) {
      int tile=row/128,local=row%128,m=tile==0?128:128;
      const int *source=raw[tile]+0*m;const int blocked[1]={0};
      float *dest=out+row*256+0;
      const float *scales=sw+0;float a=sa[tile][local];int c=0;
      for(;c+3<96;c+=4){int index=blocked[tile]?(c/4*m+local)*4:local*96+c;
        float4 value=__builtin_convertvector(*(const int4*)(source+index),float4);
        *(float4*)(dest+c)=(value*(float4)a)*(*(const float4*)(scales+c));}
      for(;c<96;c++){int index=blocked[tile]?(c/4*m+local)*4+c%4:local*96+c;
        dest[c]=((float)source[index]*a)*scales[c];}
    }for(int row=begin;row<end;row++) {
      int tile=row/128,local=row%128,m=tile==0?128:128;
      const int *source=raw[tile]+96*m;const int blocked[1]={0};
      float *dest=out+row*256+96;
      const float *scales=sw+96;float a=sa[tile][local];int c=0;
      for(;c+3<96;c+=4){int index=blocked[tile]?(c/4*m+local)*4:local*96+c;
        float4 value=__builtin_convertvector(*(const int4*)(source+index),float4);
        *(float4*)(dest+c)=(value*(float4)a)*(*(const float4*)(scales+c));}
      for(;c<96;c++){int index=blocked[tile]?(c/4*m+local)*4+c%4:local*96+c;
        dest[c]=((float)source[index]*a)*scales[c];}
    }for(int row=begin;row<end;row++) {
      int tile=row/128,local=row%128,m=tile==0?128:128;
      const int *source=raw[tile]+192*m;const int blocked[1]={0};
      float *dest=out+row*256+192;
      const float *scales=sw+192;float a=sa[tile][local];int c=0;
      for(;c+3<64;c+=4){int index=blocked[tile]?(c/4*m+local)*4:local*64+c;
        float4 value=__builtin_convertvector(*(const int4*)(source+index),float4);
        *(float4*)(dest+c)=(value*(float4)a)*(*(const float4*)(scales+c));}
      for(;c<64;c++){int index=blocked[tile]?(c/4*m+local)*4+c%4:local*64+c;
        dest[c]=((float)source[index]*a)*scales[c];}
    }}
  
  void rockchip_dequantize(float *out,const int *r0,const float *a0,const float *sw){const int *raw[1]={r0};
    const float *sa[1]={a0};part(out,raw,sa,sw,0,128);}