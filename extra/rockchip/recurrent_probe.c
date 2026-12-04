/* Standalone harness for recurrent.c: one step, one head, zero initial state.
   s[r,c] must equal (v[r] * beta) * k[c]. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "recurrent.c"

#define K 128
#define V 128

int main(void) {
  int B = 1, H = 1, T = 1;
  float *q = calloc(B*H*T*K, sizeof(float));
  float *k = calloc(B*H*T*K, sizeof(float));
  float *v = calloc(B*H*T*V, sizeof(float));
  float *beta = calloc(B*H*T, sizeof(float));
  float *alpha = calloc(B*H*T, sizeof(float));
  float *state = calloc(B*H*V*K, sizeof(float));
  float *out = calloc(B*H*T*V, sizeof(float));

  /* deterministic, non-constant-looking values */
  for (int i = 0; i < H*T*K; i++) { q[i] = 0.01f*(i%17) - 0.08f; k[i] = 0.02f*(i%13) - 0.12f; }
  for (int i = 0; i < H*T*V; i++) v[i] = 0.03f*(i%11) - 0.15f;
  beta[0] = 0.7f;
  alpha[0] = 0.9f;
  /* state stays zero: start=0 means the kernel must ignore it */

  int rc = cpu_gated_delta_scan(out, q, k, v, beta, alpha, state, 0, T, B, H, T, K, V, 1, NULL);
  printf("rc=%d\n", rc);

  printf("state[0,0,0,0]=%.6f  expected v[0]*beta*k[0] = %.6f\n",
         state[0], v[0]*beta[0]*k[0]);
  printf("state[0,0,1,0]=%.6f  expected v[1]*beta*k[0] = %.6f\n",
         state[0*K + 1*K + 0], v[1]*beta[0]*k[0]);
  printf("state[0,0,0,1]=%.6f  expected v[0]*beta*k[1] = %.6f\n",
         state[1], v[0]*beta[0]*k[1]);
  printf("out[0]=%.6f\n", out[0]);

  /* count how many state entries match the closed form */
  int bad = 0;
  for (int r = 0; r < V; r++)
    for (int c = 0; c < K; c++) {
      float want = v[r]*beta[0]*k[c];
      if (fabsf(state[r*K + c] - want) > 1e-5f*(fabsf(want)+1e-3f)) bad++;
    }
  printf("state entries off by >1e-5: %d of %d\n", bad, V*K);
  return 0;
}
