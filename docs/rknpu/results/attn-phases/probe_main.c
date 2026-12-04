// Appended after `attn_native._source(128, 512, 8, 1, 256)` by `attn_probe.py`, so it sees the
// kernel's own typedefs and static functions. Not a translation unit on its own.
static double probe_now(void){struct timespec t;clock_gettime(1,&t);return t.tv_sec*1e3+t.tv_nsec*1e-6;}

int probe_main(int pos, int reps) {
  size_t nq = (size_t)H_ * TOK * D_, nk = (size_t)2 * KVH_ * CAP * D_;
  float *q = malloc(nq * 4), *out = malloc(nq * 4), *first_out = malloc(nq * 4);
  __fp16 *kv = malloc(nk * 2);
  srand(9);
  for (size_t i = 0; i < nq; i++) q[i] = (float)rand() / RAND_MAX - 0.5f;
  for (size_t i = 0; i < nk; i++) kv[i] = (float)rand() / RAND_MAX - 0.5f;
  float posbuf = (float)pos;
  void *args[4] = {out, q, (void *)kv, &posbuf};

  rockchip_attn(args);
  memcpy(first_out, out, nq * 4);

  double worst = 0.0;
  for (int h = 0; h < H_; h++) {
    int bh_kv = h / (H_ / KVH_);
    for (int i = 0; i < TOK; i++) {
      int last = pos + i;
      double *s = (double *)malloc(sizeof(double) * (size_t)(last + 1));
      double mx = -1e30;
      for (int j = 0; j <= last; j++) {
        double a = 0.0;
        const float *qi = q + (size_t)(h * TOK + i) * D_;
        const __fp16 *kj = kv + (size_t)(bh_kv * CAP + j) * D_;
        for (int d = 0; d < D_; d++) a += (double)qi[d] * (double)kj[d];
        s[j] = a / 16.0;
        if (s[j] > mx) mx = s[j];
      }
      double sum = 0.0;
      for (int j = 0; j <= last; j++) { s[j] = exp(s[j] - mx); sum += s[j]; }
      for (int j = 0; j <= last; j++) s[j] /= sum;
      for (int d = 0; d < D_; d++) {
        double a = 0.0;
        for (int j = 0; j <= last; j++)
          a += s[j] * (double)kv[(size_t)KVH_ * CAP * D_ + (size_t)(bh_kv * CAP + j) * D_ + d];
        double got = out[(size_t)(i * H_ + h) * D_ + d];   /* the kernel writes (token, head, d) */
        double den = fabs(a) > 1e-9 ? fabs(a) : 1e-9;
        double rel = fabs(got - a) / den;
        if (rel > worst) worst = rel;
      }
      free(s);
    }
  }
  printf("geometry TOK=%d CAP=%d H_=%d KVH_=%d D_=%d pos=%d  max rel err vs fp64 %.3e\n",
         TOK, CAP, H_, KVH_, D_, pos, worst);

  double best = 1e9;
  for (int r = 0; r < reps + 3; r++) {
    double t = probe_now();
    rockchip_attn(args);
    double d = probe_now() - t;
    if (r >= 3 && d < best) best = d;
  }
  double pairs = 0;
  for (int i = 0; i < TOK; i++) pairs += (pos + i + 1);
  double flop = 2.0 * 2.0 * pairs * D_ * H_;
  printf("serial whole kernel %.3f ms  %.2f GFLOP/s  (%.4f GFLOP)\n", best, flop / best / 1e6, flop / 1e9);

  double worst_g = 0, sum_g = 0;
  for (int g = 0; g < 4; g++) {
    double bg = 1e9;
    for (int r = 0; r < reps + 3; r++) {
      double t = probe_now();
      rockchip_attn_part(args, g);
      double d = probe_now() - t;
      if (r >= 3 && d < bg) bg = d;
    }
    if (bg > worst_g) worst_g = bg;
    sum_g += bg;
    printf("  group %d %.3f ms\n", g, bg);
  }
  printf("groups serial %.3f ms  max group %.3f ms (parallel floor, one group per core)\n", sum_g, worst_g);
  rockchip_attn(args);
  printf("deterministic: %s\n", memcmp(out, first_out, nq * 4) == 0 ? "yes" : "NO");
  return 0;
}

int main(int argc, char **argv) {
  return probe_main(argc > 1 ? atoi(argv[1]) : 120, argc > 2 ? atoi(argv[2]) : 30);
}
