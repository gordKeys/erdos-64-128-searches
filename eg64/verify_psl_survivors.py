"""Independent check (networkx, no shared code) of the PSL(2,p) graphs with no 4-, 8-, 16- or 32-cycle.
For each graph G = T(H) in psl/survivors_graphs.txt.gz:
  1. G is simple, cubic and connected; every vertex lies in exactly one triangle; contracting the
     triangles gives a simple cubic graph H.
  2. The cycles of H through vertex 0 of length <= 16 are enumerated with networkx inside the
     radius-8 ball around 0 (every such cycle lies there). H is vertex-transitive (G is a Cayley graph
     and its triangles are the cosets g<b>), so these are all cycle lengths <= 16 of H.
     By Lemma 3, G has a 2^k-cycle iff H has a t-cycle with 2t <= 2^k <= 3t, so G has no 4-, 8-, 16-
     or 32-cycle iff H has no cycle of length 3, 4, 6, 7, 8 or 11..16.
  3. The 64-cycle printed in psl/survivors_trunc.txt is a simple cycle of G, checked edge by edge.
Usage (from eg64/): python3 verify_psl_survivors.py"""
import gzip
import networkx as nx

trunc = {l.split()[0]: l for l in open("psl/survivors_trunc.txt")}
allok = True
for line in gzip.open("psl/survivors_graphs.txt.gz", "rt"):
    f = line.split(); gid, n = f[0], int(f[1])
    A = [tuple(map(int, x.split(","))) for x in f[4].split(";")]
    G = nx.Graph(); G.add_edges_from((v, w) for v in range(n) for w in A[v])
    ok1 = G.number_of_nodes() == n and G.number_of_edges() == 3 * n // 2 and all(d == 3 for _, d in G.degree()) and nx.is_connected(G)
    tris = {}
    for v in G:
        t = [frozenset((v, x, y)) for x in G[v] for y in G[v] if x < y and G.has_edge(x, y)]
        if len(t) != 1: ok1 = False; break
        tris[v] = t[0]
    H = nx.MultiGraph()
    for u, w in G.edges():
        if tris[u] != tris[w]: H.add_edge(tris[u], tris[w])
    ok1 = ok1 and all(H.degree(x) == 3 for x in H) and not any(H.number_of_edges(a, b) > 1 for a, b in H.edges()) and not nx.number_of_selfloops(H)
    H = nx.Graph(H); r = tris[0]
    ball = H.subgraph(nx.single_source_shortest_path_length(H, r, cutoff=8))
    lens = sorted({len(c) for c in nx.simple_cycles(ball, length_bound=16) if r in c})
    forbidden = {3, 4, 6, 7, 8} | set(range(11, 17))
    ok2 = not (set(lens) & forbidden)
    cyc = list(map(int, trunc[gid].split("cycle=")[1].split()[0].split(",")))
    ok3 = len(cyc) == 64 and len(set(cyc)) == 64 and all(G.has_edge(cyc[i], cyc[(i + 1) % 64]) for i in range(64))
    allok &= ok1 and ok2 and ok3
    print(f"{gid} n={n} |H|={H.number_of_nodes()} structure={'ok' if ok1 else 'FAIL'} "
          f"H_cycle_lengths_le16={lens or 'none'} no_4_8_16_32={'ok' if ok2 else 'FAIL'} C64={'ok' if ok3 else 'FAIL'}", flush=True)
print("ALL OK" if allok else "PROBLEMS FOUND")
