import sys, networkx as nx
graphs={l.split()[0]:l.split() for l in open(sys.argv[1])}
bad=n_ok=0
for l in open(sys.argv[2]):
    f=l.split(); gid=f[0]; n=int(f[1]); res=f[4]
    adj=graphs[gid][4]
    G=nx.Graph([(v,int(w)) for v,a in enumerate(adj.split(';')) for w in a.split(',')])
    assert G.number_of_nodes()==n and all(d==3 for _,d in G.degree())
    girth=min(len(c) for c in nx.minimum_cycle_basis(G))
    lens={len(c) for c in nx.simple_cycles(G,length_bound=16)}
    truth=next((L for L in (4,8,16) if L in lens),None)
    mine=int(res.split('=')[1]) if res.startswith('kill=') else None
    if truth is not None and truth!=mine or (truth is None and mine is not None and mine<=16) or girth!=int(f[2]):
        bad+=1; print('MISMATCH',l.strip(),'truth',truth,'girth',girth)
    else: n_ok+=1
print('agree',n_ok,'mismatch',bad)
