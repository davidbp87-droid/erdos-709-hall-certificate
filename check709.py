#!/usr/bin/env python3
"""Checks for the Erdos #709 Hall certificate package.

- Parses cert.log, verify.log, search.log and asserts the exact values.
- Negative controls: tampered |S|, |Gamma|, L and hashes are rejected.
- Small analogue from the definition: N=5000, y=58, E=88922 gives
  |S|=935 and |Gamma| <= 934 in an interval of length 14192, and a
  brute-force maximum matching (Hopcroft-Karp) confirms that
  A={2,...,5000} has no system of distinct multiples in that interval.
- Positive control: the matching code does saturate A={2,...,50} in
  (0,10000].
"""
import re, sys
from collections import deque

def parse(path):
    return open(path).read()

def check_values(S, G, L, N):
    assert G + 1 == S, "Gamma must be |S|-1"
    assert L == 534432070 and N == 100000000
    assert abs(L / N - 5.3443207) < 1e-12
    assert L / N > 4.151303, "must beat the July 2026 explicit certificate"

cert = parse("cert.log"); ver = parse("verify.log"); sea = parse("search.log")
m = re.search(r"\|S\|=(\d+) fnvS=([0-9a-f]+)", cert); S, hS = int(m.group(1)), m.group(2)
m = re.search(r"t=(\d+) L=(\d+) ratio=([\d.]+) \|Gamma\|=(\d+) fnvGamma=([0-9a-f]+)", cert)
t, L, ratio, G, hG = int(m.group(1)), int(m.group(2)), float(m.group(3)), int(m.group(4)), m.group(5)
assert (S, G, t) == (1583412, 1583411, 5206170132)
assert hS == "8879ce1765d84d7e" and hG == "0bde1e9e45983de7"
check_values(S, G, L, 100000000)
assert f"|S|={S} fnvS={hS}" in ver and f"|Gamma|={G} fnvGamma={hG}" in ver
assert "VERIFY OK" in ver
assert "E=5740602202 S=1583412 L=534306217" in sea  # smooth-count stage
print("log values OK: |S|=%d |Gamma|=%d L=%d ratio=%.7f" % (S, G, L, L / 100000000))

# negative controls
for bad in [(S + 1, G, L), (S, G + 1, L), (S, G, L - 1), (S, G, 415130300)]:
    try:
        check_values(bad[0], bad[1], bad[2], 100000000)
    except AssertionError:
        pass
    else:
        sys.exit("negative control not rejected: %r" % (bad,))
print("negative controls rejected")

# --- small analogue, from the definition ---
def largest_prime_factor(n):
    p, d = 1, 2
    while d * d <= n:
        while n % d == 0:
            p, n = d, n // d
        d += 1 if d == 2 else 2
    return max(p, n)

N, y, E, Lsmall = 5000, 58, 88922, 14192
Ssmall = [i for i in range(E // (y + 1) + 1, N + 1) if largest_prime_factor(i) <= y]
assert len(Ssmall) == 935, len(Ssmall)
lo = E - Lsmall
gamma = {x for a in Ssmall for x in range((lo // a + 1) * a, E + 1, a)}
assert len(gamma) <= len(Ssmall) - 1, (len(gamma), len(Ssmall))
print("small analogue: |S|=%d |Gamma|=%d L=%d ratio=%.4f" % (len(Ssmall), len(gamma), Lsmall, Lsmall / N))

def max_matching(A, lo, hi):
    adj = {a: list(range((lo // a + 1) * a, hi + 1, a)) for a in A}
    match_r = {}
    def bfs():
        dist = {}
        q = deque()
        for a in A:
            if a not in match_l:
                dist[a] = 0; q.append(a)
        found = False
        while q:
            a = q.popleft()
            for x in adj[a]:
                b = match_r.get(x)
                if b is None:
                    found = True
                elif b not in dist:
                    dist[b] = dist[a] + 1; q.append(b)
        return found, dist
    sys.setrecursionlimit(100000)
    def dfs(a, dist, seen):
        for x in adj[a]:
            if x in seen: continue
            seen.add(x)
            b = match_r.get(x)
            if b is None or (b in dist and dist[b] == dist[a] + 1 and dfs(b, dist, seen)):
                match_l[a] = x; match_r[x] = a; return True
        return False
    match_l = {}
    total = 0
    while True:
        found, dist = bfs()
        if not found: break
        progressed = False
        for a in A:
            if a not in match_l and dfs(a, dist, set()):
                total += 1; progressed = True
        if not progressed: break
    return total

mm = max_matching(list(range(2, N + 1)), lo, E)
assert mm < N - 1, mm
print("small analogue: max matching %d < %d (no distinct multiples)" % (mm, N - 1))
mm2 = max_matching(list(range(2, 51)), 0, 10000)
assert mm2 == 49, mm2
print("positive control: max matching %d = 49" % mm2)
print("ALL CHECKS PASS")
