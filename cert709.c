/* cert709.c -- exact Hall certificate for Erdos Problem #709.
 *
 * Given N, y, E and a window W, builds
 *   S = { i : E/(y+1) < i <= N, P^+(i) <= y }
 * by recursive generation of y-smooth numbers, marks every multiple of
 * an element of S in the window (E-W, E], and finds the largest L <= W
 * such that the actual neighbourhood Gamma(S) in (E-L, E] has size
 * |S|-1.  Then A = {2,...,N} and I = (E-L, E] violate Hall's condition,
 * so f(N-1) > L/N.
 *
 * Usage: cert709 N y E W
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef unsigned long long ull;
static int primes[1000], np;
static ull *S; static size_t slen, scap;
static ull N, E; static int Y;
static void gen(int idx, ull val) {
  if (val > E / (Y + 1) && val <= N && val >= 2) {
    if (slen == scap) { scap = scap ? scap * 2 : (1 << 20); S = realloc(S, scap * sizeof(ull)); }
    S[slen++] = val;
  }
  for (int i = idx; i < np; i++) {
    __uint128_t nv = (__uint128_t)val * (ull)primes[i];
    if (nv > N) break;
    gen(i, (ull)nv);
  }
}
static int cmp(const void *a, const void *b) {
  ull x = *(const ull *)a, y = *(const ull *)b;
  return x < y ? -1 : x > y;
}
static ull fnv(const ull *a, size_t n) {
  ull h = 1469598103934665603ULL;
  for (size_t i = 0; i < n; i++) { h ^= a[i] + 0x9e3779b97f4a7c15ULL; h *= 1099511628211ULL; }
  return h;
}
int main(int argc, char **argv) {
  if (argc != 5) { fprintf(stderr, "usage: cert709 N y E W\n"); return 2; }
  N = strtoull(argv[1], 0, 10); Y = atoi(argv[2]);
  E = strtoull(argv[3], 0, 10); ull W = strtoull(argv[4], 0, 10);
  char *comp = calloc(Y + 1, 1);
  for (int i = 2; i <= Y; i++) if (!comp[i]) {
    primes[np++] = i;
    if ((long long)i * i <= Y) for (int j = i * i; j <= Y; j += i) comp[j] = 1;
  }
  gen(0, 1);
  qsort(S, slen, sizeof(ull), cmp);
  printf("N=%llu y=%d E=%llu threshold=%llu |S|=%zu fnvS=%016llx\n",
         N, Y, E, E / (Y + 1), slen, fnv(S, slen));
  ull lo = E - W;
  unsigned char *mark = calloc(W, 1);
  for (size_t i = 0; i < slen; i++) {
    ull a = S[i];
    for (ull q = lo / a + 1; q <= E / a; q++) mark[a * q - lo - 1] = 1;
  }
  size_t cnt = 0; ull t = 0;
  for (ull x = E; x > lo; x--) if (mark[x - lo - 1]) { cnt++; if (cnt == slen) { t = x; break; } }
  if (!t) { printf("window too small: only %zu marked\n", cnt); return 1; }
  /* Gamma list in (t,E], ascending, for the hash */
  ull *G = malloc(slen * sizeof(ull)); size_t glen = 0;
  for (ull x = t + 1; x <= E; x++) if (mark[x - lo - 1]) G[glen++] = x;
  printf("t=%llu L=%llu ratio=%.9f |Gamma|=%zu fnvGamma=%016llx\n",
         t, E - t, (double)(E - t) / (double)N, glen, fnv(G, glen));
  printf("certificate: A={2..%llu} n=%llu interval=(%llu,%llu] length=%llu |S|=%zu |Gamma|=%zu\n",
         N, N - 1, t, E, E - t, slen, glen);
  return glen + 1 == slen ? 0 : 1;
}
