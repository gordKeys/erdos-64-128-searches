// Erdős #64: exact test for cycles of length 4, 8, 16, 32 in a cubic graph, by meet in the middle.
//
// A cycle of length L = 2h through r is exactly a pair of simple paths of length h from r that
// end at the same vertex w and have disjoint interiors. In a cubic graph there are at most
// 3*2^(h-1) such paths (98,304 for h = 16), so the test is exhaustive and fast.
//
// Input lines: id n girth bip adj   (adj: "a,b,c;a,b,c;..." 0-based), as for vt_cycles.c.
// Usage: mitm_cycles [all|root0] [L]   (L: test only that length)   — default: root vertex 0 only (valid for vertex-transitive graphs,
//                               by Lemma 1); "all": every vertex as root (any cubic graph).
// Output per graph: id n result  where result = kill=L (first L in 4,8,16,32 with an L-cycle)
//                   or NONE_LE_32, plus the root and the cycle found, for checking.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAXV 200000
#define MAXH 16
#define MAXP (3 << 15)
static int N, (*adj)[3];
static int path[MAXH + 1], onpath_[MAXV], stamp[MAXV], stampv = 0;
static int (*P)[MAXH];   // stored paths: vertices at steps 1..h
static int np, H, *idx;

static void enum_paths(int u, int d) {
    if (d == H) { memcpy(P[np++], path + 1, sizeof(int) * H); return; }
    for (int e = 0; e < 3; e++) {
        int w = adj[u][e];
        if (onpath_[w]) continue;
        onpath_[w] = 1; path[d + 1] = w; enum_paths(w, d + 1); onpath_[w] = 0;
    }
}
static int cmp_end(const void *a, const void *b) {
    int x = P[*(const int *)a][H - 1], y = P[*(const int *)b][H - 1];
    return (x > y) - (x < y);
}
// Returns 1 and fills cyc[0..2h-1] if a 2h-cycle passes through r.
static int cycle_through(int r, int h, int *cyc) {
    H = h; np = 0; onpath_[r] = 1; path[0] = r; enum_paths(r, 0); onpath_[r] = 0;
    for (int i = 0; i < np; i++) idx[i] = i;
    qsort(idx, np, sizeof(int), cmp_end);
    for (int s = 0; s < np;) {
        int t = s; while (t < np && P[idx[t]][H - 1] == P[idx[s]][H - 1]) t++;
        for (int i = s; i < t; i++) {
            stampv++;
            for (int k = 0; k < H - 1; k++) stamp[P[idx[i]][k]] = stampv;
            for (int j = i + 1; j < t; j++) {
                int ok = 1;
                for (int k = 0; k < H - 1 && ok; k++) if (stamp[P[idx[j]][k]] == stampv) ok = 0;
                if (ok) {
                    int *a = P[idx[i]], *b = P[idx[j]], m = 0;
                    cyc[m++] = r; for (int k = 0; k < H; k++) cyc[m++] = a[k];
                    for (int k = H - 2; k >= 0; k--) cyc[m++] = b[k];
                    return 1;
                }
            }
        }
        s = t;
    }
    return 0;
}
int main(int argc, char **argv) {
    int all = argc > 1 && !strcmp(argv[1], "all"), only = argc > 2 ? atoi(argv[2]) : 0;  // only: test just this L
    adj = malloc(sizeof(int[3]) * MAXV); P = malloc(sizeof(int[MAXH]) * MAXP); idx = malloc(sizeof(int) * MAXP);
    size_t cap = 1 << 24; char *line = malloc(cap);
    long long graphs = 0, kills[4] = {0}, none = 0;
    int cyc[2 * MAXH + 2];
    while (fgets(line, (int)cap, stdin)) {
        int n, off; char id[64];
        if (sscanf(line, "%63s %d %*d %*d %n", id, &n, &off) < 2 || n > MAXV) { fprintf(stderr, "skip %.60s\n", line); continue; }
        N = n; char *p = line + off;
        for (int v = 0; v < n; v++) for (int e = 0; e < 3; e++) { adj[v][e] = (int)strtol(p, &p, 10); p++; }
        graphs++;
        int found = 0, k, r = 0;
        for (k = 0; k < 4 && !found; k++) {
            int h = 2 << k;
            if (only && 2 * h != only) continue;
            if (2 * h > n) break;
            for (r = 0; r < (all ? n : 1) && !found; r++) found = cycle_through(r, h, cyc);
            if (found) break;
        }
        if (found) {
            int L = 4 << k; kills[k]++;
            printf("%s %d kill=%d root=%d cycle=", id, n, L, r - 1);
            for (int i = 0; i < L; i++) printf("%d%c", cyc[i], i + 1 < L ? ',' : '\n');
        } else { none++; printf("%s %d NONE_LE_32\n", id, n); }
        fflush(stdout);
    }
    fprintf(stderr, "graphs=%lld kills: C4=%lld C8=%lld C16=%lld C32=%lld none<=32=%lld mode=%s\n",
            graphs, kills[0], kills[1], kills[2], kills[3], none, all ? "all" : "root0");
    return 0;
}
