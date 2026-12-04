typedef float float4 __attribute__((aligned(4),ext_vector_type(4)));
  typedef int int4 __attribute__((aligned(4),ext_vector_type(4)));
  static void part(float *out,const int *const *raw,const float *const *sa,const float *sw,int begin,int end){for(int row=begin;row<end;row++) {
      int tile=row/1,local=row%1,m=tile==0?1:1;
      const int *source=raw[tile]+0*m;const int blocked[1]={0};
      float *dest=out+row*5120+0;
      const float *scales=sw+0;float a=sa[tile][local];int c=0;
      for(;c+3<1728;c+=4){int index=blocked[tile]?(c/4*m+local)*4:local*1728+c;
        float4 value=__builtin_convertvector(*(const int4*)(source+index),float4);
        *(float4*)(dest+c)=(value*(float4)a)*(*(const float4*)(scales+c));}
      for(;c<1728;c++){int index=blocked[tile]?(c/4*m+local)*4+c%4:local*1728+c;
        dest[c]=((float)source[index]*a)*scales[c];}
    }for(int row=begin;row<end;row++) {
      int tile=row/1,local=row%1,m=tile==0?1:1;
      const int *source=raw[tile]+1728*m;const int blocked[1]={0};
      float *dest=out+row*5120+1728;
      const float *scales=sw+1728;float a=sa[tile][local];int c=0;
      for(;c+3<1728;c+=4){int index=blocked[tile]?(c/4*m+local)*4:local*1728+c;
        float4 value=__builtin_convertvector(*(const int4*)(source+index),float4);
        *(float4*)(dest+c)=(value*(float4)a)*(*(const float4*)(scales+c));}
      for(;c<1728;c++){int index=blocked[tile]?(c/4*m+local)*4+c%4:local*1728+c;
        dest[c]=((float)source[index]*a)*scales[c];}
    }for(int row=begin;row<end;row++) {
      int tile=row/1,local=row%1,m=tile==0?1:1;
      const int *source=raw[tile]+3456*m;const int blocked[1]={0};
      float *dest=out+row*5120+3456;
      const float *scales=sw+3456;float a=sa[tile][local];int c=0;
      for(;c+3<1664;c+=4){int index=blocked[tile]?(c/4*m+local)*4:local*1664+c;
        float4 value=__builtin_convertvector(*(const int4*)(source+index),float4);
        *(float4*)(dest+c)=(value*(float4)a)*(*(const float4*)(scales+c));}
      for(;c<1664;c++){int index=blocked[tile]?(c/4*m+local)*4+c%4:local*1664+c;
        dest[c]=((float)source[index]*a)*scales[c];}
    }}
  
  void rockchip_dequantize(float *out,const int *r0,const float *a0,const float *sw){const int *raw[1]={r0};
    const float *sa[1]={a0};part(out,raw,sa,sw,0,1);}