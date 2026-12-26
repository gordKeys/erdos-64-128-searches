# Decode every row with id > 111360 from sparse6 into: id n girth bip adj ; report the arc-transitive flag.
import sys, csv
import networkx as nx
csv.field_size_limit(1 << 30)
r = csv.reader(open(sys.argv[1]), delimiter='|', quotechar='"'); hdr = next(r); ix = {k: i for i, k in enumerate(hdr)}
out = open(sys.argv[2], 'w'); flags = {}; n_ok = 0
for f in r:
    if int(f[0]) <= 111360: continue
    G = nx.from_sparse6_bytes(f[ix['data']].encode())
    n = G.number_of_nodes(); assert n == int(f[ix['graph_order']]) and all(d == 3 for _, d in G.degree()), f[0]
    flags[f[ix['is_arc_transitive']]] = flags.get(f[ix['is_arc_transitive']], 0) + 1
    out.write(f"{f[0]} {n} {f[ix['girth']]} {f[ix['is_bipartite']]} " + ';'.join(','.join(map(str, sorted(G.neighbors(v)))) for v in range(n)) + '\n'); n_ok += 1
print('extras decoded', n_ok, 'arc_transitive flag counts', flags)
