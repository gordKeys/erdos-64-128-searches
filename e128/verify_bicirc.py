"""Independent re-check of bicirc.c witness lines:  m R T S e wa wb status  (hex masks).
For each 'ok' line: builds the 2m-vertex graph from R, T, S with numpy, checks it is triangle-free,
that W (a-part wa, b-part wb) has exactly m vertices, and that 50*e(W) <= (2m)^2 with e(W) recounted.
Reads plain or .gz files."""
import sys, gzip
import numpy as np

cache = {}


def adj(m, R, T, S):
    key = (m, R, T, S)
    if key in cache: return cache[key]
    n = 2 * m; A = np.zeros((n, n), dtype=np.int64)
    i = np.arange(m)
    for x in range(m):
        if R >> x & 1: A[i, (i + x) % m] = 1
        if T >> x & 1: A[m + i, m + (i + x) % m] = 1
        if S >> x & 1: A[i, m + (i + x) % m] = 1; A[m + (i + x) % m, i] = 1
    sym = (A == A.T).all()
    tri = ((A @ A) * A).any()
    if len(cache) > 1000: cache.clear()
    cache[key] = (A, sym and not tri)
    return cache[key]


ok = bad = hard = 0
for fn in sys.argv[1:]:
    fh = gzip.open(fn, 'rt') if fn.endswith('.gz') else open(fn)
    for line in fh:
        f = line.split()
        m = int(f[0]); R, T, S = (int(f[j], 16) for j in (1, 2, 3)); wa, wb = int(f[5], 16), int(f[6], 16)
        if f[7] != 'ok': hard += 1; print('HARD', line.strip()); continue
        A, good_graph = adj(m, R, T, S)
        w = np.array([(wa >> j) & 1 for j in range(m)] + [(wb >> j) & 1 for j in range(m)], dtype=bool)
        e = int(A[np.ix_(w, w)].sum()) // 2
        n = 2 * m
        good = good_graph and w.sum() == m and 50 * e <= n * n
        ok += good; bad += not good
        if not good: print('FAIL', line.strip(), 'e=', e)
print(f'witnesses verified: {ok}, failed: {bad}, hard (no witness): {hard}')
