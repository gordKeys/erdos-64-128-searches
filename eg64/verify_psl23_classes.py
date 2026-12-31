"""Cross-check psl23.c against the independent random sample of psl_cayley.c (v1.1, p <= 73).
For every random connection set {a, b, b^-1} with b of order 3 in PSL(2,p), compute lam = +-tr(ab)
(normalised to 0..(p-1)/2) and check that the first 2^k-cycle found in the actual Cayley graph
(psl/res_p*.txt, or the bundle psl/results.txt.gz) equals the value psl23 predicts for class lam via H and Lemma 3,
and that every generating random set falls in a class psl23 reports as generating.
Usage (from eg64/): python3 verify_psl23_classes.py"""
import re, glob, gzip, os

def lines_of(pattern, bundle):
    files = glob.glob(pattern)
    if files:
        for f in files: yield from open(f)
    else:
        yield from gzip.open(bundle, "rt")
cls = {}
for f in glob.glob("h23/h_p*.txt"):
    for l in open(f):
        m = re.match(r"p=(\d+) lam=(\d+) (\S+)", l); p, lam = int(m[1]), int(m[2])
        k = re.search(r"first_in_TH=(\d+)", l)
        cls[(p, lam)] = int(k[1]) if k else m[3]
res = {}
if True:
    for l in lines_of("psl/res_p*.txt", "psl/results.txt.gz"):
        x = l.split(); res[x[0]] = int(x[2].split("=")[1]) if "kill=" in x[2] else 64  # NONE_LE_32 graphs all have C64
checked = bad = 0
if True:
    for l in lines_of("psl/gens_p*.txt", "psl/generators.txt.gz"):
        m = re.match(r"(p(\d+)_A_\d+) girth=\d+ gens=\[(\d+) (\d+);(\d+) (\d+)\],\[(\d+) (\d+);(\d+) (\d+)\]", l)
        if not m: continue
        gid, p = m[1], int(m[2]); a = list(map(int, m.group(3, 4, 5, 6))); b = list(map(int, m.group(7, 8, 9, 10)))
        if (b[0] + b[3]) % p not in (1, p - 1): continue  # b not of order 3
        ab_tr = (a[0] * b[0] + a[1] * b[2] + a[2] * b[1] + a[3] * b[3]) % p
        lam = min(ab_tr, p - ab_tr) % p
        want = cls.get((p, lam)); got = res[gid]; checked += 1
        if want != got: bad += 1; print("MISMATCH", gid, "lam", lam, "class", want, "graph", got)
print(f"random sets with b of order 3 checked: {checked}, mismatches: {bad}")
