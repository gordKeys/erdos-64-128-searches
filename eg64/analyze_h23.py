"""Summarise h23/h_p*.txt (psl23.c): per prime, the classes of (2,3)-generating pairs of PSL(2,p) and the
first power of 2 with a cycle in T(H); and, for the truncations that first fail at 64, how many of the
11 lengths 22..32 H actually has (T(H) would get past 64 only if H had none of them).
Usage (from eg64/): python3 analyze_h23.py"""
import glob, re
from collections import Counter
rows = []
for f in glob.glob("h23/h_p*.txt"):
    for l in open(f):
        m = re.match(r"p=(\d+) lam=(\d+) (.*)", l)
        p, lam, rest = int(m[1]), int(m[2]), m[3]
        k = re.search(r"first_in_TH=(\d+)", rest); g = re.search(r"girth_H=(\d+)", rest); L = re.search(r"lens_le32=(\S+)", rest)
        lens = [int(x) for x in L[1].split(",") if x.isdigit()] if L else []
        rows.append((p, lam, int(k[1]) if k else rest.split()[0], int(g[1]) if g else None, lens, int(re.search(r"H_vertices=(\d+)", rest)[1]) if k else None))
gen = [r for r in rows if isinstance(r[2], int)]
other = Counter(r[2] if isinstance(r[2], str) else "gen" for r in rows)
print("primes:", len({r[0] for r in rows}), "| classes:", len(rows), "| outcome counts:", dict(other))
print("first power of 2 in T(H):", dict(sorted(Counter(r[2] for r in gen).items())))
print("girth of H:", dict(sorted(Counter(r[3] for r in gen).items())))
print("largest H:", max(r[5] for r in gen), "vertices")
k64 = [r for r in gen if r[2] == 64]
hits = Counter(sum(1 for t in r[4] if 22 <= t <= 32) for r in k64)
print("first fail at 64:", len(k64), "| number of lengths 22..32 present in H:", dict(sorted(hits.items())))
lo = min(hits) if hits else None
print("fewest:", lo, "->", [(r[0], r[1], r[3], [t for t in r[4] if 22 <= t <= 32]) for r in k64 if sum(1 for t in r[4] if 22 <= t <= 32) == lo][:10])
gap = {5, 9, 10} | set(range(17, 22))
print("H with every cycle length <= 21 inside the gaps {5, 9, 10, 17..21}:", sum(1 for r in gen if all(t in gap for t in r[4] if t <= 21)))
print("deepest girth reached per prime (p, max girth_H):", sorted({r[0]: max(x[3] for x in gen if x[0] == r[0]) for r in gen}.items())[-8:])
