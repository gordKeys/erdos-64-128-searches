import sys, networkx as nx
bad=0; cnt=0
for fn in sys.argv[1:]:
  for line in open(fn):
    if not line.startswith('G '): continue
    _,f,m,p,q,k=line.split(); m,p,q=int(m),int(p),int(q); kill=int(k.split('=')[1])
    G=nx.Graph()
    for i in range(m):
      if f=='I': G.add_edges_from([(i,(i+p)%m),(m+i,m+(i+q)%m),(i,m+i)])
      else: G.add_edges_from([(i,m+i),(i,m+(i+p)%m),(i,m+(i+q)%m)])
    lens={len(c) for c in nx.simple_cycles(G,length_bound=2*m)}
    L=4; truth=0
    while L<=2*m:
      if L in lens: truth=L;break
      L*=2
    cnt+=1
    if truth!=kill: bad+=1; print('MISMATCH',line.strip(),'truth',truth)
print('checked',cnt,'mismatches',bad)
