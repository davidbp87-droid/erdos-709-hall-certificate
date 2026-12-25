# Erdős Problem #709 — explicit Hall certificate f(99,999,999) > 5.3443207

**Outcome class: PARTIAL (finite explicit lower-bound certificate only).**
This package does not solve Erdős Problem #709, does not determine the
order of magnitude of f(n), and claims no prize eligibility (no prize
is known for #709).

## Problem

Let f(n) be minimal such that, for any set A of n integers ≥ 2, every
interval of f(n)·max(A) consecutive integers contains distinct
multiples of all elements of A. Erdős Problem #709 asks for good
bounds for f(n), or an asymptotic formula. It remains open.

Known context (not claimed here): the Erdős Problem a Day working
report (2026-07-27) records (1/e − o(1))·log n ≤ f(n) ≤ 7⌈n^(3/7)⌉,
the lower bound transferred from Kominers (arXiv:2607.10431), and an
explicit Hall certificate f(999,999) > 4.151303. December 2026 work
includes conditional/restricted upper bounds (Yi Yu, Zenodo
2026-12-01), a Lean-claimed f(n) ≤ n^(1/3+o(1)) upper bound
(La5u/erdos-709, created 2026-12-07; not assessed here), and exact
small values f(n) = 3 for 6 ≤ n ≤ 14 (submission reviewed
2026-12-22, verdict PARTIAL). None of these is an explicit
large-n lower-bound certificate of the kind below. Note the
asymptotic lower bound already implies f(n) exceeds any fixed
constant for large n; what is new here is an explicit, checkable
certificate at a specific n with ratio above the previously
published explicit 4.151303.

## Result (exact, by computer)

Take N = 100,000,000, A = {2, 3, …, N} (so n = |A| = 99,999,999 and
max A = N), y = 222, E = 5,740,602,202, and

  S = { i : E/223 < i ≤ N, P⁺(i) ≤ 222 }   (P⁺ = largest prime factor).

Exact computation gives

  |S| = 1,583,412,
  Γ_I(S) = { x ∈ I : some i ∈ S divides x },  |Γ_I(S)| = 1,583,411,

for the interval I = (5,206,170,132, 5,740,602,202], which has
L = 534,432,070 consecutive integers. Since |Γ_I(S)| = |S| − 1 < |S|,
Hall's condition fails: I contains no system of distinct multiples
of the elements of A. Hence

  **f(99,999,999) > L/N = 534,432,070 / 100,000,000 = 5.3443207.**

FNV-1a hashes (see `cert.log`): S list `8879ce1765d84d7e`,
Γ_I(S) list `0bde1e9e45983de7`, both in increasing order with the
mixing step in the source.

## Novelty check (2026-12-25)

- Erdős Problem a Day report on #709 (2026-07-27): explicit
  certificate f(999,999) > 4.151303 via the same smooth-index
  obstruction family at N = 10^6; asymptotic sandwich as above.
- Erdős Problem a Day submission reviewed 2026-12-22 (PARTIAL):
  f(n) = 3 for 6 ≤ n ≤ 14; its context note lists Yi Yu Zenodo
  preprints of 2026-11-30/12-01 with different (upper-bound) results.
- Searches on 2026-12-25 (web, Zenodo/DataCite, Erdős Problem a Day;
  terms including "Erdos 709 Hall certificate", "4.151303",
  "distinct multiples December 2026", OEIS) found no explicit
  certificate with ratio above 4.151303 and no OEIS sequence for
  f(n). This is a dated search result, not a proof of priority.
  The obstruction family itself is classical (Erdős–Pomerance;
  Kominers 2026); only the explicit parameters/counts are new here.

## Method

For parameters (N, y, E) and S as above, every multiple x = iq ≤ E of
i ∈ S has q ≤ y, so x is y-smooth; thus Γ_I(S) is contained in the
y-smooth numbers in I. `search709.c` generates all y-smooth numbers
up to a bound with their largest prime factors, and scans y = p−1
(p prime) and a geometric grid of endpoints E, maximising the
interval length whose y-smooth count is at most |S|−1. A coarse scan
(N = 10^8, y ∈ [120,280], E up to 7·10^9) located y = 222; the
refinement in `search.log` reached E = 5,740,602,202 with
smooth-count length 534,306,217 (ratio 5.343062170). `cert709.c`
then marks the actual neighbourhood Γ(S) in a window and extends
the interval to the largest L with |Γ| = |S|−1, giving
L = 534,432,070.

## Verification

- `verify709.c` shares no code with the search/certificate programs:
  y-smoothness up to N by a marking sieve (mark multiples of primes
  > y), |S| and its hash recounted from the sieve, and |Γ_I(S)| and
  its hash recounted by quotient-outer marking (x = aq, q ≤ y).
  Output in `verify.log`: identical counts and hashes, VERIFY OK.
- `check709.py` asserts the exact values from the logs, rejects
  tampered |S|/|Γ|/L (negative controls), and checks a small
  analogue from the definition (N = 5000, y = 58, E = 88922:
  |S| = 935, |Γ| = 934) including a brute-force maximum matching
  (4944 < 4999) and a positive control. Output in `check.log`:
  ALL CHECKS PASS.

## Reproduction

    gcc -O2 -o search709 search709.c
    gcc -O2 -o cert709 cert709.c
    gcc -O2 -o verify709 verify709.c
    nice -n 10 ./search709 100000000 6000000000 222 222 5600000000 6000000000 1.0002
    nice -n 10 ./cert709 100000000 222 5740602202 560000000
    nice -n 10 ./verify709 100000000 222 5740602202 5206170132 1583412 1583411
    python3 check709.py

The search step takes about half a minute and a few hundred MB;
the certificate and verification steps take seconds.

## Limitations

Finite certificate only: no asymptotic improvement, no upper bound,
no statement for other n (in particular no monotonicity claim), and
no assessment of the December 2026 upper-bound claims. Novelty is
search-based as of 2026-12-25.
