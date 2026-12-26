"""Brute-force check of bicirc.c for small m, sharing none of its shortcuts.
Enumerates every (R, T, S): R, T symmetric subsets of Z_m \\ {0}, S any subset of Z_m.
Keeps those whose graph has no triangle (matrix test) and to which no edge orbit
(a symmetric pair in R or T, or one element of S) can be added without a triangle.
Then checks, using networkx isomorphism (not the symmetry group bicirc.c relies on), that:
  every brute-force maximal graph is isomorphic to some bicirc.c output, and
  every bicirc.c output is one of the brute-force maximal graphs (up to isomorphism)."""
import sys, itertools
import numpy as np, networkx as nx


def graph(m, R, T, S):
    n = 2 * m; A = np.zeros((n, n), dtype=np.int64)
    for i in range(m):
        for r in R: A[i, (i + r) % m] = 1
        for t in T: A[m + i, m + (i + t) % m] = 1
        for s in S: A[i, m + (i + s) % m] = A[m + (i + s) % m, i] = 1
    return A


def trifree(A):
    return not ((A @ A) * A).any()


def sym_orbits(m):
    return [frozenset({x, (m - x) % m}) for x in range(1, m // 2 + 1)]


def brute(m):
    orbs = sym_orbits(m)
    sym_sets = [frozenset().union(*c) if c else frozenset() for r in range(len(orbs) + 1) for c in itertools.combinations(orbs, r)]
    res = []
    for R in sym_sets:
        if not trifree(graph(m, R, (), ())): continue
        for T in sym_sets:
            if not trifree(graph(m, (), T, ())): continue
            for smask in range(1 << m):
                S = [s for s in range(m) if smask >> s & 1]
                A = graph(m, R, T, S)
                if not trifree(A): continue
                maximal = True
                for o in orbs:
                    if not o <= R and trifree(graph(m, R | o, T, S)): maximal = False; break
                    if not o <= T and trifree(graph(m, R, T | o, S)): maximal = False; break
                if maximal:
                    for s in range(m):
                        if s not in S and trifree(graph(m, R, T, S + [s])): maximal = False; break
                if maximal: res.append(A)
    return res


def from_mask(x, m):
    return [i for i in range(m) if x >> i & 1]


def main():
    m = int(sys.argv[1]); fn = sys.argv[2]
    mine = []
    for line in open(fn):
        f = line.split()
        R, T, S = (from_mask(int(f[i], 16), m) for i in (1, 2, 3))
        mine.append(graph(m, R, T, S))
    bf = brute(m)
    to_g = lambda A: nx.from_numpy_array(A)
    def bucket(As):
        d = {}
        for A in As:
            G = to_g(A); h = nx.weisfeiler_lehman_graph_hash(G, iterations=4)
            d.setdefault(h, []).append(G)
        return d
    bm, bb = bucket(mine), bucket(bf)
    missing = sum(1 for h, Gs in bb.items() for G in Gs if not any(nx.is_isomorphic(G, H) for H in bm.get(h, [])))
    extra = sum(1 for h, Gs in bm.items() for G in Gs if not any(nx.is_isomorphic(G, H) for H in bb.get(h, [])))
    # distinct iso classes in each
    def classes(d):
        c = 0
        for Gs in d.values():
            reps = []
            for G in Gs:
                if not any(nx.is_isomorphic(G, H) for H in reps): reps.append(G)
            c += len(reps)
        return c
    print(f"m={m}: brute-force maximal triples={len(bf)} iso classes={classes(bb)} | bicirc outputs={len(mine)} iso classes={classes(bm)} | missing={missing} extra={extra}")


if __name__ == "__main__":
    main()
