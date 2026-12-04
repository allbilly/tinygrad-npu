#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
typedef float F4 __attribute__((aligned(1), ext_vector_type(4)));
typedef int I4 __attribute__((aligned(1), ext_vector_type(4)));
typedef float G4 __attribute__((vector_size(16)));
typedef int J4 __attribute__((vector_size(16)));
static double now(void){struct timespec t;clock_gettime(1,&t);return t.tv_sec*1e3+t.tv_nsec/1e6;}

/* shipped transcription (ffn_tail_native._ACT) */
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
/* round-to-nearest via the magic constant, no NaN/Inf paths: gelu's z is within [-1e2, 0] here */
static inline F4 fast_exp2(F4 x) {
  const F4 MAGIC = (F4){12582912.0f,12582912.0f,12582912.0f,12582912.0f};
  F4 t = x + MAGIC;
  I4 n = __builtin_bit_cast(I4, t);
  F4 f = x - (t - MAGIC);
  F4 p = (((((((0.00015359208919107914f*f)+0.0013392627006396651f)*f)+0.009618384763598442f)*f)
      +0.055503472685813904f)*f+0.24022644758224487f)*f+0.6931471824645996f;
  p = p*f+1.0f;
  return p * __builtin_bit_cast(F4, (n<<23) + (127<<23));
}
int main(void){
  int m=8;
  int n=524288;
  float *in=aligned_alloc(64,n*4),*o1=aligned_alloc(64,n*4),*o2=aligned_alloc(64,n*4);
  for(int i=0;i<n;i++) in[i]= -((i%997)/997.0f)*12.0f - 0.001f;
  for(int r=0;r<3;r++){
    double t=now(); for(int i=0;i<n;i+=4) *(F4*)(o1+i)=ft_exp2(*(F4*)(in+i)); double a=now()-t;
    t=now(); for(int i=0;i<n;i+=4) *(F4*)(o2+i)=fast_exp2(*(F4*)(in+i)); double b=now()-t;
    printf("ft_exp2 %7.3f ms %5.2f ns/el | fast_exp2 %7.3f ms %5.2f ns/el | speedup %.2fx\n",
           a,a*1e6/n,b,b*1e6/n,a/b);
  }
  double worst=0; long bad=0;
  for(int i=0;i<n;i++){ double ref=exp2((double)in[i]); if(fabs(o1[i]-o2[i])>worst) worst=fabs(o1[i]-o2[i]);
    if(ref>0 && fabs(o2[i]-ref)/ref>2e-7) bad++; }
  printf("max |ft-fast| %.3g   points outside 2e-7 relative of double exp2: %ld/%d\n", worst,bad,n);
  double s=0; for(int i=0;i<n;i++) s+=o2[i]; printf("sink %.6f\n",s);
  return 0;
}
