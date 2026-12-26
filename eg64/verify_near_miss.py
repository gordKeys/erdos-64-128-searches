"""Independent check of graphs reported to avoid C4, C8, C16 but contain C32.
(1) networkx simple_cycles(length_bound=16) over the WHOLE graph (all start vertices): no cycle of length 4, 8 or 16.
(2) find a 32-cycle by randomized DFS (own code) and verify it edge by edge."""
import sys, random, networkx as nx
sys.setrecursionlimit(10000)
rng = random.Random(0)
def find_cycle(adj, L, tries=200, budget=2_000_000):
    n = len(adj)
    dist = [-1]*n; dist[0] = 0; q=[0]
    for u in q:
        for w in adj[u]:
            if dist[w] < 0: dist[w] = dist[u]+1; q.append(w)
    for _ in range(tries):
        path=[0]; on={0}; steps=[0]
        def dfs(u,d):
            steps[0]+=1
            if steps[0]>budget: return False
            nb=adj[u][:]; rng.shuffle(nb)
            for w in nb:
                if w==0 and d+1==L: return True
                if w in on or dist[w] > L-d-1: continue
                on.add(w); path.append(w)
                if dfs(w,d+1): return True
                on.discard(w); path.pop()
            return False
        if dfs(0,0): return path
    return None
ok=bad=0
for line in open(sys.argv[1]):
    f=line.split(); gid,n=f[0],int(f[1])
    adj=[[int(x) for x in a.split(',')] for a in f[4].split(';')]
    G=nx.Graph([(v,w) for v in range(n) for w in adj[v]])
    short={len(c) for c in nx.simple_cycles(G,length_bound=16)}
    c=find_cycle(adj,32)
    cyc_ok = c is not None and len(c)==32 and len(set(c))==32 and all(G.has_edge(c[i],c[(i+1)%32]) for i in range(32))
    good = not ({4,8,16} & short) and cyc_ok
    ok+=good; bad+=not good
    print(gid, n, 'short_cycle_lengths<=16:', sorted(short), 'C32_witness_ok:', cyc_ok, 'PASS' if good else 'FAIL', flush=True)
print('pass',ok,'fail',bad)
