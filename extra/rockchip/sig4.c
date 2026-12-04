/* Lane-wise float4 replica of tinygrad's emitted sigmoid (the E_589824_2 kernel).
 *
 * Same operations, same association order, per lane, so results are bit-identical by construction:
 *   u = x * -log2(e); NaN/+-inf scrubbed; ci = (int)(u + copysign(0.5,u)); hi = ci>>1
 *   poly(frac) * 2^hi * 2^(ci-hi)   [two factors to avoid overflow]
 *   inf if u>=128, 0 if u<-150, NaN if u was NaN; out = 1/(1+r)
 * Read/write flat float arrays; numel must be a multiple of 4.
 */
typedef float f4 __attribute__((ext_vector_type(4)));
typedef int   i4 __attribute__((ext_vector_type(4)));

void sigmoid4(const float *in, float *out, long n) {
  const f4 zero = (f4){0,0,0,0}, one = (f4){1,1,1,1};
  const f4 ninf = (f4){-__builtin_inff(),-__builtin_inff(),-__builtin_inff(),-__builtin_inff()};
  const f4 pinf = (f4){ __builtin_inff(), __builtin_inff(), __builtin_inff(), __builtin_inff()};
  const f4 nanv = (f4){__builtin_nanf(""),__builtin_nanf(""),__builtin_nanf(""),__builtin_nanf("")};
  for (long i = 0; i < n; i += 4) {
    f4 x = *(const f4 *)(in + i);
    f4 u = x * -1.4426950216293335f;
    i4 nan = (u != u);
    f4 t1 = (u != ninf) ? u : zero;
    f4 t2 = nan ? zero : t1;
    f4 t3 = (u != pinf) ? t2 : zero;
    f4 adj = (t3 < zero) ? (f4){-0.5f,-0.5f,-0.5f,-0.5f} : (f4){0.5f,0.5f,0.5f,0.5f};
    i4 ci = __builtin_convertvector(t3 + adj, i4);
    i4 hi = ci >> 1;
    f4 frac = t3 - __builtin_convertvector(ci, f4);
    f4 poly = ((((((0.00015359208919107914f*frac + 0.0013392627006396651f)*frac
                + 0.009618384763598442f)*frac + 0.055503472685813904f)*frac
                + 0.24022644758224487f)*frac + 0.6931471824645996f)*frac + 1.0f);
    f4 b1 = __builtin_bit_cast(f4, (hi + 127) << 23);
    f4 b2 = __builtin_bit_cast(f4, ((ci - hi) + 127) << 23);
    f4 r = ((u < (f4){128.0f,128.0f,128.0f,128.0f}) == (i4){0,0,0,0}) ? pinf : poly * b1 * b2;
    r = (u < (f4){-150.0f,-150.0f,-150.0f,-150.0f}) ? zero : r;
    r = nan ? nanv : r;
    *(f4 *)(out + i) = one / (one + r);
  }
}
