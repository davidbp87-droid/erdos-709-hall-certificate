/* verify709.c -- independent verification of the #709 certificate.
 *
 * Shares no code with cert709.c/search709.c:
 *  - y-smoothness up to N is decided by a marking sieve: i > 1 is
 *    non-smooth iff it has a prime factor p > y, so mark every multiple
 *    of every prime p in (y, N] (primes from a plain Eratosthenes sieve);
 *    no recursive generation is used;
 *  - |S| and its hash are counted from that sieve;
 *  - |Gamma(S) in (t,E]| and its hash are recounted by a quotient-outer
 *    marking: x = a q with a in S and q <= y (forced since
 *    a > E/(y+1) and x <= E), iterating q first, then a.
 *
 * Usage: verify709 N y E t expectedS expectedGamma
 * Exits nonzero on any mismatch.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef unsigned long long ull;
int main(int argc, char **argv) {
  if (argc != 7) { fprintf(stderr, "usage: verify709 N y E t expectedS expectedGamma\n"); return 2; }
  ull N = strtoull(argv[1], 0, 10); int Y = atoi(argv[2]);
  ull E = strtoull(argv[3], 0, 10), t = strtoull(argv[4], 0, 10);
  ull expS = strtoull(argv[5], 0, 10), expG = strtoull(argv[6], 0, 10);
  /* Eratosthenes up to N */
  unsigned char *comp = calloc(N + 1, 1);
  for (ull p = 2; p * p <= N; p++) if (!comp[p])
    for (ull m = p * p; m <= N; m += p) comp[m] = 1;
  /* smooth[i] = 1 iff i has no prime factor > Y (i=1 counts as smooth) */
  unsigned char *smooth = malloc(N + 1);
  memset(smooth, 1, N + 1);
  smooth[0] = 0;
  for (ull p = Y + 1; p <= N; p++) if (!comp[p])
    for (ull m = p; m <= N; m += p) smooth[m] = 0;
  free(comp);
  ull threshold = E / (Y + 1);
  ull Scount = 0, hS = 1469598103934665603ULL;
  for (ull i = threshold + 1; i <= N; i++) if (smooth[i]) {
    Scount++; hS ^= i + 0x9e3779b97f4a7c15ULL; hS *= 1099511628211ULL;
  }
  printf("|S|=%llu fnvS=%016llx\n", Scount, hS); fflush(stdout);
  /* Gamma by quotient-outer marking */
  ull L = E - t;
  unsigned char *mark = calloc(L, 1); /* index x-t-1 */
  for (ull q = 1; q <= (ull)Y; q++) {
    ull alo = t / q + 1; if (alo < threshold + 1) alo = threshold + 1;
    ull ahi = E / q; if (ahi > N) ahi = N;
    for (ull a = alo; a <= ahi; a++) if (smooth[a]) mark[a * q - t - 1] = 1;
  }
  ull Gcount = 0, hG = 1469598103934665603ULL;
  for (ull i = 0; i < L; i++) if (mark[i]) {
    Gcount++; hG ^= (t + 1 + i) + 0x9e3779b97f4a7c15ULL; hG *= 1099511628211ULL;
  }
  printf("|Gamma|=%llu fnvGamma=%016llx\n", Gcount, hG);
  printf("L=%llu ratio=%.9f\n", L, (double)L / (double)N);
  int ok = (Scount == expS) && (Gcount == expG) && (Gcount + 1 == Scount);
  printf(ok ? "VERIFY OK\n" : "VERIFY FAIL\n");
  return ok ? 0 : 1;
}
