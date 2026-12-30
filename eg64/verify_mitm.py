"""Independent check of mitm_cycles.c: brute-force DFS on random cubic graphs and on
'necklace' graphs (rings of K4-minus-an-edge gadgets, whose long cycles have lengths 3k..4k),
and an edge-by-edge check of every cycle mitm_cycles prints. Usage: python3 verify_mitm.py"""
import random, subprocess, sys
import networkx as nx
sys.setrecursionlimit(10000)

def line(name, G):
    G = nx.convert_node_labels_to_integers(G)
    return f"{name} {G.number_of_nodes()} 0 0 " + ";".join(",".join(map(str, sorted(G[v]))) for v in range(G.number_of_nodes())), G

def necklace(k):
    G = nx.Graph()
    for i in range(k):
        u, a, b, v = 4*i, 4*i+1, 4*i+2, 4*i+3
        G.add_edges_from([(u,a),(u,b),(a,b),(a,v),(b,v),(v, 4*((i+1)%k))])
    return G

def has_cycle(G, L):  # exhaustive DFS, every root, distance pruning
    for r in G:
        dist = nx.single_source_shortest_path_length(G, r)
        on = {r}
        def dfs(u, d):
            for w in G[u]:
                if w == r and d + 1 == L and L > 2: return True
                if w in on or dist[w] > L - d - 1: continue
                on.add(w)
                if dfs(w, d + 1): return True
                on.discard(w)
            return False
        if dfs(r, 0): return True
    return False

random.seed(1)
cases = [line(f"rand{n}_{s}", nx.random_regular_graph(3, n, seed=s)) for n in (20, 24, 30, 36, 40) for s in range(4)]
cases += [line(f"neck{k}", necklace(k)) for k in range(5, 13)]
bad = checked = 0
for L in (4, 8, 16, 32):
    inp = "\n".join(l for l, _ in cases) + "\n"
    out = subprocess.run(["./mitm_cycles", "all", str(L)], input=inp, capture_output=True, text=True).stdout.split("\n")
    for (l, G), o in zip(cases, out):
        name = l.split()[0]; n = G.number_of_nodes()
        if 2 * (L // 2) > n: continue
        mine = "kill=" in o; truth = has_cycle(G, L); checked += 1
        if mine != truth: bad += 1; print("MISMATCH", name, L, mine, truth)
        if mine:
            cyc = list(map(int, o.split("cycle=")[1].split(",")))
            ok = len(cyc) == L and len(set(cyc)) == L and all(G.has_edge(cyc[i], cyc[(i+1) % L]) for i in range(L))
            if not ok: bad += 1; print("BAD CYCLE", name, L)
print(f"checked {checked} (graph, L) pairs, {bad} problems")
neg = [l.split()[0] for l, G in cases if l.startswith("neck") and not has_cycle(G, 32)]
print("necklaces with no 32-cycle (negative cases):", neg)
