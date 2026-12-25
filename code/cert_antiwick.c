/* cert_antiwick.c
 *
 * Zero-libm interval certificate for the anti-Wick phase-space paper.
 *
 * Every floating-point operation is one SSE2 instruction executed under an explicit
 * MXCSR rounding mode (downward for lower ends, upward for upper ends), inside one
 * volatile asm block, so the compiler can neither fold nor move it. No libm, no FMA.
 * Logarithm, exponential, log-Gamma and digamma are built here from series with
 * explicit tail bounds.
 *
 * Notation: x = k + d,
 *   m_p(x) = (Gamma(x+p)/Gamma(x))^(1/p), m_0(x) = exp(psi(x)),
 *   g(x) = (x (x-1) ... (x-d+1))^(1/d), D = ln g - ln m_p,
 *   counting ratio N/W at level k = exp(d D(k+d)),
 *   delta(x) = D(x+1) - D(x) = ln((x+1)/(x+1-d))/d - ln(1+p/x)/p.
 *
 * Usage: cert_antiwick roots|staircase|polya|endpoint     (exit 0 = PASS)
 *        cert_antiwick sabotage-threshold|sabotage-constant|sabotage-root (must exit 1)
 */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define RD 0x3F80u /* round toward -inf, all exceptions masked */
#define RU 0x5F80u /* round toward +inf */
#define RN 0x1F80u

#define OP(name, ins)                                                         \
  static double name(double a, double b, unsigned mode) {                     \
    unsigned rn = RN;                                                         \
    __asm__ volatile("ldmxcsr %[m]\n\t" ins " %[b], %[a]\n\tldmxcsr %[r]"     \
                     : [a] "+x"(a)                                            \
                     : [b] "x"(b), [m] "m"(mode), [r] "m"(rn));               \
    return a;                                                                 \
  }
OP(op_add, "addsd")
OP(op_sub, "subsd")
OP(op_mul, "mulsd")
OP(op_div, "divsd")

typedef struct { double lo, hi; } iv;

static void die(const char *s) {
  printf("ABORT %s\n", s);
  fflush(stdout);
  __builtin_trap();
}
static iv pt(double a) { iv r = {a, a}; return r; }
static iv add(iv a, iv b) { iv r = {op_add(a.lo, b.lo, RD), op_add(a.hi, b.hi, RU)}; return r; }
static iv sub(iv a, iv b) { iv r = {op_sub(a.lo, b.hi, RD), op_sub(a.hi, b.lo, RU)}; return r; }
static double mn(double a, double b) { return a < b ? a : b; }
static double mx(double a, double b) { return a > b ? a : b; }
static iv mul(iv a, iv b) {
  iv r;
  r.lo = mn(mn(op_mul(a.lo, b.lo, RD), op_mul(a.lo, b.hi, RD)),
            mn(op_mul(a.hi, b.lo, RD), op_mul(a.hi, b.hi, RD)));
  r.hi = mx(mx(op_mul(a.lo, b.lo, RU), op_mul(a.lo, b.hi, RU)),
            mx(op_mul(a.hi, b.lo, RU), op_mul(a.hi, b.hi, RU)));
  return r;
}
static iv dvd(iv a, iv b) {
  if (!(b.lo > 0 || b.hi < 0)) die("division by an interval containing 0");
  iv r;
  r.lo = mn(mn(op_div(a.lo, b.lo, RD), op_div(a.lo, b.hi, RD)),
            mn(op_div(a.hi, b.lo, RD), op_div(a.hi, b.hi, RD)));
  r.hi = mx(mx(op_div(a.lo, b.lo, RU), op_div(a.lo, b.hi, RU)),
            mx(op_div(a.hi, b.lo, RU), op_div(a.hi, b.hi, RU)));
  return r;
}
static iv rat(double a, double b) { return dvd(pt(a), pt(b)); }

/* Guaranteed outward-rounded 13-decimal formatting for 0 <= x < 450 (x * 1e13 < 2^52). */
static void fmt_dec13(char *buf, size_t n, double x, int upper) {
  const double S = 1e13;
  const uint64_t IS = 10000000000000ULL;
  double y = op_mul(x, S, upper ? RU : RD);
  int64_t m = (int64_t)y;
  if (upper) {
    while ((double)m < y) m++;
  } else {
    while ((double)m > y) m--;
  }
  if (m < 0) die("fmt_dec13 negative");
  uint64_t um = (uint64_t)m;
  snprintf(buf, n, "%llu.%013llu", (unsigned long long)(um / IS), (unsigned long long)(um % IS));
}

/* 2 atanh(s) = 2 sum s^(2n+1)/(2n+1), |s| <= 1/3; the tail after n < M is at most
 * 2 |s|^(2M+1) / ((2M+1)(1-s^2)) <= 3 |s|^(2M+1) / (2M+1). */
static iv two_atanh(iv s) {
  const int M = 20;
  iv s2 = mul(s, s);
  if (s2.lo < 0) s2.lo = 0;
  iv sum = pt(0), pw = s;
  for (int n = 0; n < M; n++) {
    sum = add(sum, dvd(pw, pt(2 * n + 1)));
    pw = mul(pw, s2);
  }
  double a = mx(pw.hi, -pw.lo);
  double t = op_div(op_mul(3.0, a, RU), 2 * M + 1, RU);
  iv r = add(sum, sum);
  r.lo = op_sub(r.lo, t, RD);
  r.hi = op_add(r.hi, t, RU);
  return r;
}
static iv ln2(void) { return two_atanh(rat(1, 3)); }
static iv ln_pt(double x) {
  if (!(x > 0)) die("log of a non-positive number");
  union { double d; uint64_t u; } c;
  c.d = x;
  int e = (int)((c.u >> 52) & 0x7FF) - 1023;
  if (e == -1023) die("log of a subnormal");
  if (e == 1024) die("log of an infinity or NaN");
  c.u = (c.u & 0xFFFFFFFFFFFFFULL) | (1023ULL << 52); /* mantissa in [1,2), exact */
  if (c.d > 1.375) { c.d *= 0.5; e++; }               /* in [0.6875,1.375], exact */
  iv m = pt(c.d);
  iv r = two_atanh(dvd(sub(m, pt(1)), add(m, pt(1))));
  return add(r, mul(pt(e), ln2()));
}
static iv ln_(iv x) { iv r = {ln_pt(x.lo).lo, ln_pt(x.hi).hi}; return r; }

/* e^x = (e^(x/64))^64, |x/64| <= 1/8, Taylor to order 14, tail <= 2 |u|^15 / 15!. */
static iv exp_pt(double x) {
  if (!(x >= -8 && x <= 8)) die("exp argument out of range"); /* also NaN */
  if (x != 0 && x < 0x1p-1016 && x > -0x1p-1016) die("exp argument too small to scale exactly");
  iv u = pt(x * 0.015625); /* exact */
  iv sum = pt(1), t = pt(1);
  for (int n = 1; n <= 14; n++) {
    t = dvd(mul(t, u), pt(n));
    sum = add(sum, t);
  }
  t = dvd(mul(t, u), pt(15));
  double a = op_mul(2.0, mx(t.hi, -t.lo), RU);
  sum.lo = op_sub(sum.lo, a, RD);
  sum.hi = op_add(sum.hi, a, RU);
  for (int i = 0; i < 6; i++) sum = mul(sum, sum);
  return sum;
}
static iv exp_(iv x) { iv r = {exp_pt(x.lo).lo, exp_pt(x.hi).hi}; return r; }

/* Bernoulli numbers B_2, B_4, ..., B_20 */
static const double BN[10] = {1, -1, 1, -1, 5, -691, 7, -3617, 43867, -174611};
static const double BD[10] = {6, 30, 42, 30, 66, 2730, 6, 510, 798, 330};

/* ln Gamma(z) - (1/2) ln(2 pi), z > 0. For real positive argument the Stirling
 * remainder lies between 0 and the first omitted term. */
static iv lgam(iv z) {
  iv shift = pt(0);
  while (z.lo < 24) { shift = add(shift, ln_(z)); z = add(z, pt(1)); }
  iv r = sub(mul(sub(z, pt(0.5)), ln_(z)), z);
  iv z2 = mul(z, z), pw = z;
  for (int n = 1; n <= 9; n++) {
    r = add(r, dvd(dvd(rat(BN[n - 1], BD[n - 1]), pt(2.0 * n * (2 * n - 1))), pw));
    pw = mul(pw, z2);
  }
  iv t = dvd(dvd(rat(BN[9], BD[9]), pt(20.0 * 19)), pw); /* B_20 < 0, so t < 0 */
  iv rem = {t.lo, 0};
  return sub(add(r, rem), shift);
}
/* psi(z), z > 0: ln z - 1/(2z) - sum B_2n/(2n z^2n), same remainder rule. */
static iv digam(iv z) {
  iv shift = pt(0);
  while (z.lo < 24) { shift = add(shift, dvd(pt(1), z)); z = add(z, pt(1)); }
  iv r = sub(ln_(z), dvd(pt(0.5), z));
  iv z2 = mul(z, z), pw = z2;
  for (int n = 1; n <= 9; n++) {
    r = sub(r, dvd(dvd(rat(BN[n - 1], BD[n - 1]), pt(2.0 * n)), pw));
    pw = mul(pw, z2);
  }
  iv t = dvd(dvd(rat(-BN[9], BD[9]), pt(20)), pw); /* positive */
  iv rem = {0, t.hi};
  return sub(add(r, rem), shift);
}

static int is_zero(iv p) { return p.lo == 0 && p.hi == 0; }

/* delta(x) = D(x+1) - D(x), x = k + d */
static iv delta(int d, int k, iv p) {
  double x = k + d;
  iv a = dvd(ln_(rat(x + 1, x + 1 - d)), pt(d));
  iv b = is_zero(p) ? rat(1, x) : dvd(ln_(add(pt(1), dvd(p, pt(x)))), p);
  return sub(a, b);
}
/* ln(N/W) at level k = d D(k+d) */
static iv lnratio(int d, int k, iv p) {
  double x = k + d;
  iv s = pt(0);
  for (int j = 0; j < d; j++) s = add(s, ln_pt(x - j));
  iv lm = is_zero(p) ? digam(pt(x)) : dvd(sub(lgam(add(pt(x), p)), lgam(pt(x))), p);
  return sub(s, mul(pt(d), lm));
}

static int fails = 0, checks = 0;
static void chk(int ok) { checks++; if (!ok) fails++; }

/* Certified bracket of p_k in (1-d, 2-d): delta < 0 at lo, delta > 0 at hi.
 * delta is strictly increasing in p (proved in the paper), so the root is inside. */
static iv root(int d, int k) {
  double lo = 1 - d, hi = 2 - d;
  for (int side = 0; side < 2; side++) {
    double w = hi - lo;
    for (int i = 0; i < 60; i++) {
      w *= 0.5;
      double m = side ? hi - w : lo + w;
      if (m <= lo || m >= hi) continue;
      iv v = delta(d, k, pt(m));
      if (!side && v.hi < 0) lo = m;
      if (side && v.lo > 0) hi = m;
    }
  }
  chk(delta(d, k, pt(lo)).hi < 0);
  chk(delta(d, k, pt(hi)).lo > 0);
  iv r = {lo, hi};
  return r;
}

static void cmd_roots(void) {
  printf("# certified brackets of the staircase roots p_k(d): delta < 0 at lo, > 0 at hi\n");
  printf("# d k p_lo p_hi\n");
  for (int d = 2; d <= 8; d++) {
    double prev = 1 - d;
    for (int k = 0; k <= 9; k++) {
      iv r = root(d, k);
      chk(r.lo > prev);  /* strictly increasing */
      chk(r.hi < 2 - d); /* below the critical exponent */
      chk(r.hi - r.lo < 1e-11);
      printf("%d %d %.17g %.17g\n", d, k, r.lo, r.hi);
      prev = r.hi;
    }
  }
}

/* Is delta(k+d) exactly zero for p = 2-d-a/b, p < 0? With P = -b p > 0 this says
 * (1+p/x)^(b d) ((x+1)/(x+1-d))^P = 1, i.e. (b x - P)^(b d) (x+1)^P =
 * (b x)^(b d) (x+1-d)^P, decided in 64-bit integers (0 if a product would overflow). */
static int exact_tie(int d, int k, int a, int b) {
  int64_t x = k + d, P = (int64_t)b * (d - 2) + a, l = 1, r = 1;
  int bad = 0;
  if (P <= 0 || b * x - P <= 0) return 0;
  for (int i = 0; i < b * d; i++) {
    bad |= __builtin_mul_overflow(l, b * x - P, &l);
    bad |= __builtin_mul_overflow(r, b * x, &r);
  }
  for (int i = 0; i < P; i++) {
    bad |= __builtin_mul_overflow(l, x + 1, &l);
    bad |= __builtin_mul_overflow(r, x + 1 - d, &r);
  }
  return !bad && l == r;
}

/* eta = 2 - d - p */
static void cmd_staircase(void) {
  int ties = 0;
  static const int E[7][2] = {{1, 20}, {1, 10}, {1, 4}, {1, 2}, {3, 4}, {1, 1}, {5, 4}};
  printf("# optimal constant K(d,p), eta = 2-d-p; the maximal level k* is certified by the\n");
  printf("# signs of delta: > 0 at k < k*, < 0 at k*; K = ratio at level k*\n");
  printf("# exact tie delta = 0 (decided in integers): d = 3, eta = 1/2, k = 0\n");
  printf("# d eta k* K_lo K_hi\n");
  for (int d = 1; d <= 6; d++)
    for (int i = 0; i < 7; i++) {
      iv p = sub(pt(2 - d), rat(E[i][0], E[i][1]));
      int k = 0;
      while (k < 200 && !(delta(d, k, p).hi < 0)) {
        if (exact_tie(d, k, E[i][0], E[i][1])) {
          chk(1);
          ties++;
        } else {
          chk(delta(d, k, p).lo > 0);
        }
        k++;
      }
      chk(k < 200);
      if (d == 3 && E[i][0] == 1 && E[i][1] == 2) chk(k == 1);
      if (d == 1 || E[i][0] >= E[i][1]) chk(k == 0); /* ground-state regime */
      iv K = exp_(lnratio(d, k, p));
      chk(K.lo > 1);
      chk(K.hi - K.lo < 1e-10);
      char blo[64], bhi[64];
      fmt_dec13(blo, sizeof(blo), K.lo, 0);
      fmt_dec13(bhi, sizeof(bhi), K.hi, 1);
      printf("%d %d/%d %d %s %s\n", d, E[i][0], E[i][1], k, blo, bhi);
    }
  chk(ties == 1); /* only d = 3, eta = 1/2, k = 0 */
}

static void polya(int d, iv p, int kmax) {
  for (int k = 0; k <= kmax; k++) {
    chk(delta(d, k, p).lo > 0);
    chk(lnratio(d, k, p).hi < 0);
  }
}
static void cmd_polya(void) {
  printf("# Polya side: delta > 0 and ln(N/W) < 0 for p = 2-d+j/4, j = 0..24, k = 0..100\n");
  printf("# (d,p) = (1,1), where N/W = 1 at every level, is excluded\n");
  for (int d = 1; d <= 8; d++) {
    int c0 = checks, f0 = fails;
    for (int j = 0; j <= 24; j++) {
      if (d == 1 && j == 0) continue;
      polya(d, pt(2 - d + 0.25 * j), 100);
    }
    printf("d=%d checks=%d fails=%d\n", d, checks - c0, fails - f0);
  }
}

/* d / ((d-1)!)^(1/(d-1)) for d >= 2; exp(-psi(1)) = exp(gamma) for d = 1 */
static iv endpoint(int d) {
  if (d == 1) return exp_(sub(pt(0), digam(pt(1))));
  iv s = pt(0);
  for (int j = 2; j < d; j++) s = add(s, ln_pt(j));
  return exp_(sub(ln_pt(d), dvd(s, pt(d - 1))));
}
static void cmd_endpoint(void) {
  iv prev = pt(1), e = exp_pt(1);
  printf("# endpoint constant K(d,1-d) = d/((d-1)!)^(1/(d-1)) (d = 1: exp(gamma)), compared\n");
  printf("# with the ratio formula at p = 1-d, k = 0; increasing in d and below e\n");
  printf("# d K_lo K_hi\n");
  for (int d = 1; d <= 12; d++) {
    iv K = endpoint(d), R = exp_(lnratio(d, 0, pt(1 - d)));
    chk(K.lo <= R.hi && R.lo <= K.hi);
    chk(K.lo > prev.hi);
    chk(K.hi < e.lo);
    char blo[64], bhi[64];
    fmt_dec13(blo, sizeof(blo), K.lo, 0);
    fmt_dec13(bhi, sizeof(bhi), K.hi, 1);
    printf("%d %s %s\n", d, blo, bhi);
    prev = K;
  }
}

int main(int c, char **v) {
  const char *m = c > 1 ? v[1] : "";
  if (!strcmp(m, "roots")) cmd_roots();
  else if (!strcmp(m, "staircase")) cmd_staircase();
  else if (!strcmp(m, "polya")) cmd_polya();
  else if (!strcmp(m, "endpoint")) cmd_endpoint();
  else if (!strcmp(m, "control-threshold")) {
    /* paired unsabotaged control for sabotage-threshold at exact same d=2..8, k=0..100 */
    for (int d = 2; d <= 8; d++) polya(d, pt(2 - d), 100);
  } else if (!strcmp(m, "control-constant")) {
    /* paired unsabotaged control for sabotage-constant at exact same d=2, k=0, p=-0.5 */
    iv K = exp_(lnratio(2, 0, pt(-0.5)));
    char blo[64], bhi[64];
    fmt_dec13(blo, sizeof(blo), K.lo, 0);
    fmt_dec13(bhi, sizeof(bhi), K.hi, 1);
    chk(K.hi <= 1.233701);
    chk(strtod(blo, NULL) <= K.lo && strtod(bhi, NULL) >= K.hi);
  } else if (!strcmp(m, "control-root")) {
    /* paired unsabotaged control for sabotage-root at exact same d=2..8, k=0 */
    for (int d = 2; d <= 8; d++) {
      iv r = root(d, 0);
      chk(delta(d, 0, pt(r.lo)).hi < 0);
    }
  } else if (!strcmp(m, "sabotage-threshold")) {
    /* pretend the threshold were 2-d-1/20: the Polya checks must fail */
    for (int d = 2; d <= 8; d++) polya(d, sub(pt(2 - d), rat(1, 20)), 100);
  } else if (!strcmp(m, "sabotage-constant")) {
    /* pretend K(2,-1/2) were 1.2337; the true value is 1.23370055... */
    chk(exp_(lnratio(2, 0, pt(-0.5))).hi <= 1.2337);
  } else if (!strcmp(m, "sabotage-root")) {
    /* shift each certified root bracket by 1e-9: the sign check must fail */
    for (int d = 2; d <= 8; d++) {
      iv r = root(d, 0);
      chk(delta(d, 0, pt(r.lo + 1e-9)).hi < 0);
    }
  } else {
    printf("unknown mode\n");
    return 2;
  }
  printf("RESULT %s checks=%d fails=%d %s\n", m, checks, fails, fails ? "FAIL" : "PASS");
  return fails ? 1 : 0;
}
