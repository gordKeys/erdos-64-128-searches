# stdin: census main_Graph.txt. Keep girth==3 rows as: id order girth bip adj (0-based, ';'-separated).
# Rows without a Magma adjacency list are decoded from the sparse6 'data' field with networkx.
# Also writes one metadata line per row with id > 111360 (rows beyond the published census).
import sys, re, csv
import networkx as nx
csv.field_size_limit(1 << 30)
out = open(sys.argv[1], 'w'); extras = open(sys.argv[2], 'w'); log = open(sys.argv[3], 'w')
hdr = None; tot = kept = bad = 0
for f in csv.reader(sys.stdin, delimiter='|', quotechar='"'):
    if hdr is None: hdr = f; ix = {k: i for i, k in enumerate(f)}; continue
    if len(f) != len(hdr): bad += 1; log.write('BADCOLS id=%s\n' % f[0]); continue
    tot += 1
    gid = int(f[0]); n = int(f[ix['graph_order']]); g = f[ix['girth']]
    if gid > 111360:
        extras.write('\t'.join([f[0], f[ix['graph_order']], g, f[ix['name']], f[ix['cvt_index']], f[ix['is_bipartite']]]) + '\n')
    if g != '3': continue
    groups = re.findall(r'\{([^{}]*)\}', f[ix['raw_magma_code']])
    if groups:
        nb = [[int(x) - 1 for x in grp.split(',')] for grp in groups]
    else:
        G = nx.from_sparse6_bytes(f[ix['data']].encode())
        nb = [sorted(G.neighbors(v)) for v in range(G.number_of_nodes())]
        log.write(f'decoded sparse6 id={gid}\n')
    if len(nb) != n or any(len(a) != 3 for a in nb): bad += 1; log.write(f'BADADJ id={gid}\n'); continue
    out.write(f"{gid} {n} 3 {f[ix['is_bipartite']]} " + ';'.join(','.join(map(str, a)) for a in nb) + '\n'); kept += 1
log.write(f'DONE total={tot} girth3_kept={kept} bad={bad}\n')
