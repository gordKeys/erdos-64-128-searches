"""Erdős #128 check for circulants listed by enum_circ.py.

G is a counterexample iff min over |T| = floor(n/2) of e(T) > n^2/50 (larger T only adds edges).
For each graph:
  spec  = spectral lower bound on min e(T):  2e(T) >= d k^2/n + lam_min (k - k^2/n)
  heur  = best (smallest) e(T) found by multi-start swap local search  (an upper bound on min)
  If heur <= n^2/50 the graph is ruled out with an explicit witness T.
  Otherwise min e(T) is computed exactly by MILP (HiGHS), fixing vertex 0 in T (vertex-transitive).
Prints ratio = min e(T) / n^2 (exact when known); 1/50 = 0.02 is the threshold.
"""
import sys, random
import numpy as np


def adjacency(n, S):
    A = np.zeros((n, n), dtype=np.int64)
    for x in S:
        for i in range(n):
            A[i, (i + x) % n] = A[(i + x) % n, i] = 1
    return A


def spectral_lb(n, S, k):
    j = np.arange(n)
    lam = np.zeros(n)
    for x in S:
        lam += (1 if 2 * x == n else 2) * np.cos(2 * np.pi * j * x / n)
    d, lmin = lam[0], lam[1:].min()
    return (d * k * k / n + lmin * (k - k * k / n)) / 2


def local_search(A, k, restarts, rng):
    n = len(A)
    best, bestT = None, None
    for _ in range(restarts):
        inT = np.zeros(n, dtype=bool)
        inT[rng.sample(range(n), k)] = True
        degT = A[:, inT].sum(1)
        e = degT[inT].sum() // 2
        tabu = {}
        cur_best = e
        for it in range(int(__import__("os").environ.get("ITERS", "40")) * n):
            ins = np.flatnonzero(inT); outs = np.flatnonzero(~inT)
            # delta(u out, v in) = degT[v] - degT[u] - A[u,v]
            D = degT[outs][None, :] - degT[ins][:, None] - A[np.ix_(ins, outs)]
            for (u, v), t in list(tabu.items()):
                if t < it: del tabu[(u, v)]
            order = np.argsort(D, axis=None, kind="stable")
            moved = False
            for idx in order[:50]:
                a, b = divmod(int(idx), len(outs))
                u, v = ins[a], outs[b]
                if (u, v) in tabu and e + D[a, b] >= cur_best:
                    continue
                e += D[a, b]
                inT[u] = False; inT[v] = True
                degT -= A[:, u]; degT += A[:, v]
                tabu[(v, u)] = it + 7
                moved = True
                break
            if not moved:
                break
            if e < cur_best:
                cur_best = e
            if best is not None and cur_best < best:
                pass
            if e < (best if best is not None else 10**9):
                best, bestT = int(e), np.flatnonzero(inT).copy()
    return best, bestT


def exact_min(A, k, ub):
    from scipy.optimize import milp, LinearConstraint, Bounds
    from scipy.sparse import lil_matrix
    n = len(A)
    edges = [(u, v) for u in range(n) for v in range(u + 1, n) if A[u, v]]
    m = len(edges)
    nv = n + m
    c = np.concatenate([np.zeros(n), np.ones(m)])
    M = lil_matrix((m + 1, nv))
    lo = np.empty(m + 1); hi = np.empty(m + 1)
    for i, (u, v) in enumerate(edges):  # y_e - x_u - x_v >= -1
        M[i, n + i] = 1; M[i, u] = -1; M[i, v] = -1
        lo[i] = -1; hi[i] = np.inf
    M[m, :n] = 1; lo[m] = hi[m] = k
    # degree cuts: for v in T, y over edges at v >= ... keep simple
    lb = np.zeros(nv); ubv = np.ones(nv)
    lb[0] = 1  # vertex-transitive: some optimum contains vertex 0
    integ = np.concatenate([np.ones(n), np.zeros(m)])
    res = milp(c, constraints=LinearConstraint(M.tocsr(), lo, hi), bounds=Bounds(lb, ubv),
               integrality=integ, options={"time_limit": 3600, "disp": False})
    return res


def main():
    rng = random.Random(1)
    restarts = int(sys.argv[2]) if len(sys.argv) > 2 else 6
    for line in open(sys.argv[1]):
        if line.startswith("#") or not line.strip():
            continue
        f = list(map(int, line.split()))
        n, d, S = f[0], f[1], f[2:]
        k = n // 2
        thr = n * n / 50
        A = adjacency(n, S)
        spec = spectral_lb(n, S, k)
        heur, T = local_search(A, k, restarts, rng)
        status = "ruled_out" if heur <= thr else "NEEDS_EXACT"
        exact = None
        if heur > thr:
            res = exact_min(A, k, heur)
            if res.status == 0:
                exact = int(round(res.fun))
                status = "ruled_out_exact" if exact <= thr else "*** COUNTEREXAMPLE ***"
            else:
                status = "EXACT_FAILED:" + str(res.message)
        best = exact if exact is not None else heur
        print(f"n={n} d={d} S={S} thr={thr:.2f} spec_lb={spec:.2f} heur={heur} exact={exact} "
              f"ratio={best / n / n:.5f} {status} T={[int(t) for t in T] if status.startswith('ruled_out') and exact is None else ''}",
              flush=True)


if __name__ == "__main__":
    main()
