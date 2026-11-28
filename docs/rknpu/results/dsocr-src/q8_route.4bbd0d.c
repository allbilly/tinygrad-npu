
/* args: slots (int*), counts (int*), sel (int*) - counting sort of pairs into expert buckets */
void q8_route(unsigned char *restrict args) {
  int *slots = *(int**)args;
  int *counts = *((int**)args + 1);
  const int *sel = *((const int**)args + 2);
  int cursor[64], off = 0;
  for (int e = 0; e < 64; e++) counts[e] = 0;
  for (int i = 0; i < 768; i++) counts[sel[i]]++;
  for (int e = 0; e < 64; e++) { cursor[e] = off; off += counts[e]; }
  for (int i = 0; i < 768; i++) { int e = sel[i]; slots[cursor[e]++] = i; }
}
