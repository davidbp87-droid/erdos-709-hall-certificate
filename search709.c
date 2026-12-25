/* search709.c -- parameter search for a smooth-number Hall obstruction
 * for Erdos Problem #709.
 *
 * For A = {2,...,N} (so |A| = N-1, max A = N), an integer y, and an
 * endpoint E, let
 *   S = { i : E/(y+1) < i <= N, P^+(i) <= y }
 * where P^+(i) is the largest prime factor of i.  Every multiple x = i q
 * of i in S with x <= E has q <= y, hence x is y-smooth.  So the
 * neighbourhood of S in an interval I = (E-L, E] is contained in the
 * y-smooth numbers in I.  If that smooth count is < |S|, Hall's theorem
 * says I contains no distinct multiples of all elements of A, so
 * f(N-1) > L/N.
 *
 * This program generates all yhi-smooth numbers <= Emax together with
 * their largest prime factor (recursive generation over primes), sorts
 * them, and for each y = p-1 (p prime) in [ylo,yhi] and each E on a
 * geometric grid in [Elo,Ehi] computes |S| and the largest L such that
 * (E-L,E] contains at most |S|-1 y-smooth numbers.  It prints every
 * improvement of the ratio L/N.
 *
 * Usage: search709 N Emax ylo yhi Elo Ehi factor
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef unsigned long long ull;
typedef struct { ull v; int p; } Pair;
static Pair *buf; static size_t cap, len;
static int primes[100000], np;
static ull Emax;
static void push(ull v, int p) {
  if (len == cap) { cap = cap ? cap * 2 : (1 << 20); buf = realloc(buf, cap * sizeof(Pair)); }
  buf[len].v = v; buf[len].p = p; len++;
}
static void gen(int idx, ull val, int curmax) {
  push(val, curmax);
  for (int i = idx; i < np; i++) {
    __uint128_t nv = (__uint128_t)val * (ull)primes[i];
    if (nv > Emax) break;
    gen(i, (ull)nv, primes[i]);
  }
}
static int cmp(const void *a, const void *b) {
  ull x = ((const Pair *)a)->v, y = ((const Pair *)b)->v;
  return x < y ? -1 : x > y;
}
static ull *vals; static size_t vlen;
static size_t ub(ull x) { /* #{vals <= x} */
  size_t lo = 0, hi = vlen;
  while (lo < hi) { size_t mid = (lo + hi) / 2; if (vals[mid] <= x) lo = mid + 1; else hi = mid; }
  return lo;
}
int main(int argc, char **argv) {
  if (argc != 8) { fprintf(stderr, "usage: search709 N Emax ylo yhi Elo Ehi factor\n"); return 2; }
  ull N = strtoull(argv[1], 0, 10); Emax = strtoull(argv[2], 0, 10);
  int ylo = atoi(argv[3]), yhi = atoi(argv[4]);
  double Elo = atof(argv[5]), Ehi = atof(argv[6]), factor = atof(argv[7]);
  char *comp = calloc(yhi + 2, 1);
  for (int i = 2; i <= yhi; i++) if (!comp[i]) {
    primes[np++] = i;
    if ((long long)i * i <= yhi) for (int j = i * i; j <= yhi; j += i) comp[j] = 1;
  }
  gen(0, 1, 1);
  qsort(buf, len, sizeof(Pair), cmp);
  printf("generated %zu smooth<=%llu with primes<=%d\n", len, Emax, yhi);
  vals = malloc(len * sizeof(ull));
  double best = 0;
  for (int y = ylo; y <= yhi; y++) {
    if (y + 1 <= yhi && comp[y + 1]) continue; /* only y = p-1, p prime */
    vlen = 0;
    for (size_t i = 0; i < len; i++) if (buf[i].p <= y) vals[vlen++] = buf[i].v;
    size_t psiN = ub(N);
    for (double Ed = Elo; Ed <= Ehi; Ed *= factor) {
      ull E = (ull)Ed;
      size_t S = psiN - ub(E / (y + 1));
      size_t k = ub(E);
      if (S == 0 || k < S) continue;
      ull t = vals[k - S]; /* (t,E] contains exactly S-1 y-smooth numbers */
      double ratio = (double)(E - t) / (double)N;
      if (ratio > best) {
        best = ratio;
        printf("N=%llu y=%d E=%llu S=%zu L=%llu ratio=%.9f\n", N, y, E, S, E - t, ratio);
        fflush(stdout);
      }
    }
  }
  printf("BEST %.9f\n", best);
  return 0;
}
