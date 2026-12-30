"""Decode the House of Graphs record cubic graphs (raw/*.g6) into the "id n girth bip adj" lines read by
mitm_cycles.c, checking each graph is simple, cubic and connected and has the girth its file names.
Girth is computed exactly by BFS from every vertex. Usage: python3 -I decode_cages.py > cages_graphs.txt"""
import glob, re, sys
from collections import deque
import networkx as nx

def girth(G):
    best = 10**9
    for r in G:
        dist, par, q = {r: 0}, {r: None}, deque([r])
        while q:
            u = q.popleft()
            if 2 * dist[u] + 1 >= best: break
            for w in G[u]:
                if w not in dist: dist[w] = dist[u] + 1; par[w] = u; q.append(w)
                elif w != par[u]: best = min(best, dist[u] + dist[w] + 1)
    return best

for path in sorted(glob.glob("raw/*.g6"), key=lambda s: int(re.search(r"g(\d+)", s).group(1))):
    want = int(re.search(r"g(\d+)", path).group(1))
    for i, s in enumerate(open(path, "rb").read().split(b"\n")):
        s = s.strip()
        if not s: continue
        if s.startswith(b">>graph6<<"): s = s[10:]
        G = nx.from_graph6_bytes(s)
        n = G.number_of_nodes(); g = girth(G)
        ok = all(d == 3 for _, d in G.degree()) and nx.is_connected(G) and g == want
        gid = f"cage_g{want}_n{n}_{i}"
        print(f"{gid} n={n} girth={g} bipartite={nx.is_bipartite(G)} {'ok' if ok else 'PROBLEM'}", file=sys.stderr, flush=True)
        if ok:
            print(f"{gid} {n} {g} {int(nx.is_bipartite(G))} " + ";".join(",".join(map(str, sorted(G[v]))) for v in range(n)))
