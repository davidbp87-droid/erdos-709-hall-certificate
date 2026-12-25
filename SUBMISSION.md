# Submission — Erdős Problem #709 (finite partial result)

- **Title:** Explicit Hall certificate f(99,999,999) > 5.3443207
  for distinct multiples in intervals
- **Author:** David Balsa <davidbp87@gmail.com>
- **Date:** 2026-12-25
- **Publish consent:** yes
- **Outcome class:** PARTIAL — finite explicit lower-bound
  certificate only. This does not solve Erdős Problem #709, does
  not determine the order of magnitude of f(n), and claims no
  prize eligibility.

## Result

With f(n) as in Erdős Problem #709, A = {2, …, 100,000,000},
S = { i : 5,740,602,202/223 < i ≤ 100,000,000, P⁺(i) ≤ 222 }, and
I = (5,206,170,132, 5,740,602,202] (534,432,070 consecutive
integers), exact computation gives |S| = 1,583,412 and
|Γ_I(S)| = 1,583,411. Hall's condition fails, so I has no distinct
multiples of all elements of A and f(99,999,999) > 5.3443207.
This exceeds the explicit certificate f(999,999) > 4.151303 in the
Erdős Problem a Day report of 2026-07-27; the asymptotic lower
bound (1/e − o(1)) log n is prior work (Kominers, arXiv:2607.10431,
transferred in that report) and is not claimed here. Searches on
2026-12-25 (web, Zenodo/DataCite, Erdős Problem a Day, OEIS) found
no earlier explicit certificate above 4.151303; this is a dated
search result, not a priority proof.

Method (smooth-index Hall obstruction, parameter search, exact
neighbourhood marking), code, logs, an independent second
implementation (marking sieve + quotient-outer recount, identical
counts and hashes), negative controls, a small-analogue brute-force
matching check and reproduction commands are in `README.md` and
the accompanying files.

## Disclosure

This work was produced with Muse (Meta) Spark 1.3 under David Balsa's
authorisation. David Balsa did not personally check the mathematics.
It has not been peer reviewed.

— David Balsa <davidbp87@gmail.com>
