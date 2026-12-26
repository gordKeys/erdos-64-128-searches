"""Faster independent re-check of 'ruled_out' witness lines (numpy; shares no code with the C search).
Checks per line: Cay(Z_n,S) triangle-free, T has floor(n/2) distinct vertices in Z_n, and 50*e(T) <= n^2."""
import sys, re
import numpy as np
pat = re.compile(r'n=(\d+) d=\d+ S=\[([^\]]*)\].* ruled_out T=\[([^\]]*)\]')
ok = bad = other = 0
tf_cache = {}
for fn in sys.argv[1:]:
    for line in open(fn):
        m = pat.search(line)
        if not m:
            other += 1; print('NOT WITNESSED:', line.strip()[:160]); continue
        n = int(m.group(1)); S = tuple(int(x) for x in m.group(2).split(','))
        T = np.array([int(x) for x in m.group(3).split(',')])
        key = (n, S)
        if key not in tf_cache:
            ind = np.zeros(n, bool); ind[[x % n for x in S]] = True; ind[[(-x) % n for x in S]] = True
            els = np.flatnonzero(ind)
            sums = (els[:, None] + els[None, :]) % n
            tf_cache.clear(); tf_cache[key] = (not ind[sums].any(), els)
        trifree, els = tf_cache[key]
        mask = np.zeros(n, bool); mask[T] = True
        e = sum(int((mask & np.roll(mask, s)).sum()) for s in els) // 2
        good = trifree and len(T) == n // 2 and len(np.unique(T)) == len(T) and T.min() >= 0 and T.max() < n and 50 * e <= n * n
        ok += good; bad += not good
        if not good: print('FAIL', line.strip()[:160], 'e=', e, 'trifree=', trifree)
print(f'witnesses verified: {ok}, failed: {bad}, other: {other}')
