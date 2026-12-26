"""Independently re-check every 'ruled_out' line: T has floor(n/2) distinct vertices of Z_n,
Cay(Z_n,S) is triangle-free, and e(T) <= n^2/50. Pure Python, no shared code with evaluate.py."""
import sys, re, ast
ok = bad = other = 0
for fn in sys.argv[1:]:
    for line in open(fn):
        n = int(re.search(r'n=(\d+)', line).group(1))
        S = ast.literal_eval(re.search(r'S=(\[[^\]]*\])', line).group(1))
        Sset = {x % n for x in S} | {(-x) % n for x in S}
        tri = any(((a + b) % n) in Sset for a in Sset for b in Sset)
        m = re.search(r'T=(\[[^\]]*\])', line)
        if ' ruled_out ' not in line or not m:
            other += 1; print('NOT WITNESSED:', line.strip()[:160]); continue
        T = ast.literal_eval(m.group(1))
        e = sum(1 for i, u in enumerate(T) for v in T[i+1:] if (v - u) % n in Sset)
        good = (not tri) and len(set(T)) == len(T) == n // 2 and all(0 <= t < n for t in T) and 50 * e <= n * n
        ok += good; bad += (not good)
        if not good: print('FAIL', line.strip()[:160], 'e=', e, 'tri=', tri)
print(f'witnesses verified: {ok}, failed: {bad}, other: {other}')
