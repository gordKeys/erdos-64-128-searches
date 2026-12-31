"""Independent check (pure Python + networkx, no code shared with psl23.c) of every class line in h23/h_p*.txt
that reports a first power of 2 K in T(H) (16, 32, 64 or 128).

H is rebuilt locally from the printed generators: its vertices are the cosets x<b> of PSL(2,p) (as sets of
sign-normalised matrices) and x<b> is adjacent to x b^i a <b>. For each line the script checks:
  1. a^2 = +-I and b^3 = +-I with b != +-I, so G = Cay(PSL(2,p), {a, b, b^-1}) = T(H);
  2. the printed cycle (coset representatives) is a cycle of H of the stated length t: consecutive cosets
     adjacent, all cosets distinct; and 2t <= K <= 3t, so by Lemma 3 T(H) has a K-cycle;
  3. H has no cycle through the identity coset of any length t' with 2t' <= L <= 3t' for a power of 2
     L < K. All such t' are <= K/4 <= 32, and every cycle of length <= 2r through a vertex lies in the
     radius-r ball around it. Lengths <= 16 are enumerated with networkx in the radius-8 ball; lengths
     17..32 (only when K = 128) by matching simple paths of length <= 16 in the radius-16 ball. H is vertex-transitive
     (PSL(2,p) permutes the cosets), so one vertex suffices.
Usage (from eg64/): python3 verify_psl23.py [jobs]"""
import glob, re, sys
from multiprocessing import Pool
import networkx as nx

def run(line):
    m = re.match(r"p=(\d+) lam=(\d+) .*?first_in_TH=(\d+) via_t=(\d+) cycle_reps=(\S+) gens=a\[(\d+) (\d+);(\d+) (\d+)\],b\[(\d+) (\d+);(\d+) (\d+)\]", line)
    if not m: return None
    p, lam, K, t = int(m[1]), int(m[2]), int(m[3]), int(m[4])
    A = tuple(int(x) for x in m.group(6, 7, 8, 9)); B = tuple(int(x) for x in m.group(10, 11, 12, 13))
    reps = [tuple(map(int, r.split("."))) for r in m[5].split(",")]
    def norm(x):
        y = tuple((-v) % p for v in x)
        return min(x, y)
    def mul(x, y):
        return norm(((x[0]*y[0] + x[1]*y[2]) % p, (x[0]*y[1] + x[1]*y[3]) % p, (x[2]*y[0] + x[3]*y[2]) % p, (x[2]*y[1] + x[3]*y[3]) % p))
    I = norm((1, 0, 0, 1)); A, B = norm(A), norm(B)
    ok1 = mul(A, A) == I and mul(mul(B, B), B) == I and B != I and A != I
    def coset(x):
        x1 = mul(x, B); return frozenset((x, x1, mul(x1, B)))
    def nbrs(C):
        return [coset(mul(x, A)) for x in sorted(C)]
    cyc = [coset(r) for r in reps]
    ok2 = len(cyc) == t and len(set(cyc)) == t and all(cyc[(i + 1) % t] in nbrs(cyc[i]) for i in range(t)) and 2 * t <= K <= 3 * t
    forbidden = {s for L in (4, 8, 16, 32, 64) if L < K for s in range(3, 33) if 2 * s <= L <= 3 * s}
    tmax = max(forbidden) if forbidden else 0
    ok3 = True; lens = []
    if tmax:
        root = coset(I); seen = {root: 0}; frontier = [root]; G = nx.Graph()
        for d in range(tmax // 2):
            nxt = []
            for C in frontier:
                ns = nbrs(C)
                if len(set(ns)) != 3 or C in ns: ok3 = False
                for D in ns:
                    G.add_edge(C, D)
                    if D not in seen: seen[D] = d + 1; nxt.append(D)
            frontier = nxt
        short = min(tmax, 16)
        ball8 = G.subgraph([C for C, d in seen.items() if d <= short // 2])
        lens = sorted({len(c) for c in nx.simple_cycles(ball8, length_bound=short) if root in c})
        if tmax > 16:
            # lengths 17..32 (needed only when K = 128): list every simple path of length <= 16 from the
            # root inside the ball, and look for two with the same end and disjoint interiors.
            adj = {C: [D for D in G[C]] for C in G}
            ends = {L: {} for L in range(8, 17)}
            stack = [(root, (root,))]
            while stack:
                u, path = stack.pop()
                L = len(path) - 1
                if L >= 8: ends[L].setdefault(u, []).append(frozenset(path[1:-1]))
                if L == 16: continue
                for w in adj[u]:
                    if w not in path: stack.append((w, path + (w,)))
            for tt in range(17, tmax + 1):
                la, lb = (tt + 1) // 2, tt // 2
                found = False
                for w, pa in ends[la].items():
                    pb = ends[lb].get(w, [])
                    for x in pa:
                        for y in pb:
                            if not (x & y) and (la != lb or x != y):
                                found = True; break
                        if found: break
                    if found: break
                if found: lens.append(tt)
        ok3 = ok3 and not (set(lens) & forbidden)
    return (p, lam, K, t, ok1, ok2, ok3, lens)

if __name__ == "__main__":
    lines = [l for f in glob.glob("h23/h_p*.txt") for l in open(f) if "first_in_TH=" in l]
    jobs = int(sys.argv[1]) if len(sys.argv) > 1 else 8
    bad = n = 0; byK = {}
    with Pool(jobs) as pool:
        for r in pool.imap_unordered(run, lines, chunksize=4):
            if r is None: bad += 1; print("UNPARSED"); continue
            n += 1; byK[r[2]] = byK.get(r[2], 0) + 1
            if not (r[4] and r[5] and r[6]): bad += 1; print("PROBLEM", r)
    print(f"checked {n} classes, by first power of 2 in T(H): {dict(sorted(byK.items()))}; problems: {bad}")
