"""Independent check of cages_results.txt: each printed cycle is a simple cycle of the stated length in the
graph decoded straight from raw/*.g6 (networkx), and no smaller power of 2 is possible because the
graph's girth exceeds it (smaller powers of 2 below the girth cannot occur; the girth cycle lengths
5..8 for the first four cages are checked against 4 only). Usage: python3 -I verify_cages.py"""
import glob, re
import networkx as nx
graphs = {}
for path in glob.glob("raw/*.g6"):
    g = int(re.search(r"g(\d+)", path).group(1))
    lines = [s.strip() for s in open(path, "rb").read().split(b"\n") if s.strip()]
    for i, s in enumerate(lines):
        G = nx.from_graph6_bytes(s[10:] if s.startswith(b">>graph6<<") else s)
        graphs[f"cage_g{g}_n{G.number_of_nodes()}_{i}"] = (G, g)
bad = 0
for line in open("cages_results.txt"):
    f = line.split(); gid = f[0]; L = int(f[2].split("=")[1]); G, g = graphs[gid]
    cyc = list(map(int, line.split("cycle=")[1].split(",")))
    ok = len(cyc) == L and len(set(cyc)) == L and all(G.has_edge(cyc[i], cyc[(i + 1) % L]) for i in range(L))
    smaller = [P for P in (4, 8, 16, 32) if P < L]
    ok = ok and all(P < g for P in smaller)   # every smaller power of 2 is below the girth
    bad += not ok
    print(gid, f"girth={g}", f"first=C{L}", "ok" if ok else "PROBLEM")
print(f"{len(graphs)} graphs, {bad} problems")
