#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
typedef float F4 __attribute__((aligned(1), ext_vector_type(4)));
typedef float G4 __attribute__((vector_size(16)));
typedef int I4 __attribute__((aligned(1), ext_vector_type(4)));
static inline F4 ft_exp2(F4 x) {
  I4 nan = x != x;
  F4 safe = ((x == (F4)__builtin_inff()) | (x == (F4)-__builtin_inff()) | nan) ? (F4)0 : x;
  I4 q = __builtin_convertvector(safe + (safe < 0 ? (F4)-.5f : (F4).5f), I4), q1 = q >> 1;
  F4 s = safe - __builtin_convertvector(q, F4);
  F4 y = ((((((((((((0.00015359208919107914f*s)+0.0013392627006396651f)*s)+0.009618384763598442f)*s)
      +0.055503472685813904f)*s)+0.24022644758224487f)*s)+0.6931471824645996f)*s)+1.0f)
      * __builtin_bit_cast(F4, (q1+127)<<23) * __builtin_bit_cast(F4, (q-q1+127)<<23);
  y = x >= 128 ? (F4)__builtin_inff() : y;
  y = x < -150 ? (F4)0 : y;
  return nan ? (F4)__builtin_nanf("") : y;
}
static double now(void){struct timespec t;clock_gettime(1,&t);return t.tv_sec*1e3+t.tv_nsec/1e6;}
int main(void){
  int n=524288; float *in=aligned_alloc(64,n*4), *out=aligned_alloc(64,n*4);
  for(int i=0;i<n;i++) in[i]=((i%1000)-500)*0.01f;
  volatile float sink=0; float acc=0;
  for(int rep=0;rep<3;rep++){
    double t=now(); for(int i=0;i<n;i+=4) *(F4*)(out+i)=ft_exp2(*(F4*)(in+i)); double d=now()-t; acc+=out[0];
    printf("exp2  %8.3f ms  %6.2f ns/el\n", d, d*1e6/n);
    t=now(); for(int i=0;i<n;i++) out[i]=in[i]*in[i]*in[i]; d=now()-t; acc+=out[rep];
    printf("cube  %8.3f ms  %6.2f ns/el\n", d, d*1e6/n);
    t=now(); for(int i=0;i<n;i+=4){ F4 v=*(F4*)(in+i); *(F4*)(out+i)=v/((F4){1,1,1,1}+ft_exp2(v)); } d=now()-t;
    printf("gelu  %8.3f ms  %6.2f ns/el\n", d, d*1e6/n);
    acc+=out[n-1];
  }
  sink=acc; printf("sink %f\n", (float)sink);
  return 0;
}
