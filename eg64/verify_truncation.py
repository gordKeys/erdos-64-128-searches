"""Second, structural check for girth-3 near misses.
If a cubic graph has no 4-cycle, its triangles are vertex-disjoint (two triangles sharing an edge make a 4-cycle).
If they cover all vertices, contracting them gives a cubic multigraph H, and a cycle of G passes through each
triangle at most once (a second visit would need 4 of its 3 outside edges). So the cycles of G other than the
triangles come exactly from cycles of H: a cycle of length t in H yields cycles of every length in [2t, 3t].
Hence G has a 2^k-cycle iff H has a cycle of length t with 2t <= 2^k <= 3t.
Checks with networkx on H: no cycle of length 2 (multi-edge) or 3..4 (C8 in G) or 6..8 (C16 in G); some cycle in 11..16 (C32)."""
import sys, networkx as nx
ok = bad = 0
for line in open(sys.argv[1]):
    f = line.split(); gid, n = f[0], int(f[1])
    G = nx.Graph([(v, int(w)) for v, a in enumerate(f[4].split(';')) for w in a.split(',')])
    tris = [c for c in nx.simple_cycles(G, length_bound=3)]
    cover = {v for c in tris for v in c}
    if len(cover) != n or len(tris) * 3 != n:
        print(gid, n, 'triangles do not partition V: not a truncation'); bad += 1; continue
    comp = {v: i for i, c in enumerate(tris) for v in c}
    H = nx.MultiGraph([(comp[u], comp[v]) for u, v in G.edges() if comp[u] != comp[v]])
    multi = any(H.number_of_edges(u, v) > 1 for u, v in H.edges())
    lens = {len(c) for c in nx.simple_cycles(nx.Graph(H), length_bound=16)}
    good = (not multi) and not (lens & {3, 4, 6, 7, 8}) and bool(lens & set(range(11, 17)))
    ok += good; bad += not good
    print(gid, n, 'H vertices', H.number_of_nodes(), 'H cycle lengths <=16:', sorted(lens), 'PASS' if good else 'FAIL', flush=True)
print('pass', ok, 'fail', bad)
