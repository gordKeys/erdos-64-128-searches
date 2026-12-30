// Erdős #64: girth-3 vertex-transitive cubic graphs G = T(H) (truncations), via Lemma 3.
//
// Contracts the triangles of G to get H (checking that the triangles partition V(G) and that H is a
// simple cubic graph), then finds exactly which cycle lengths t = 3..32 pass through vertex 0 of H,
// by meet in the middle: a t-cycle through r is a pair of simple paths from r of lengths ceil(t/2)
// and floor(t/2) with the same end and disjoint interiors. H is vertex-transitive when G is a Cayley
// graph Cay(Γ, {a, b, b^-1}) with b^3 = 1, since Γ permutes the triangles g<b> transitively.
// By Lemma 3, G has a 2^k-cycle iff H has a t-cycle with 2t <= 2^k <= 3t. For 2^k = 64 that is
// t in 22..32; when such a t-cycle exists, its lift to a 64-cycle of G is built and checked edge by edge.
//
// Input: lines "id n girth bip adj" as for mitm_cycles.c. Output: one summary line per graph.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAXV 200000
#define MAXH 16
#define MAXP (3 << 15)
static int n, (*g)[3], *tri, nh, (*h)[3], (*hedge)[3][2];   // hedge[x][e] = (u,w): G-edge realising H-edge e of x
static int path[MAXH + 1], *onp, *stamp, sv;
static int (*PA)[MAXH], (*PB)[MAXH], na, nb, LA, LB;

static int adjacent(int u, int w) { for (int e = 0; e < 3; e++) if (g[u][e] == w) return 1; return 0; }
static void enum_paths(int u, int d, int L, int (*P)[MAXH], int *np) {
    if (d == L) { memcpy(P[(*np)++], path + 1, sizeof(int) * L); return; }
    for (int e = 0; e < 3; e++) { int w = h[u][e]; if (onp[w]) continue; onp[w] = 1; path[d + 1] = w; enum_paths(w, d + 1, L, P, np); onp[w] = 0; }
}
static int *endA, *headA, *nextA;
// Exact: is there a t-cycle through r in H? If so, cyc[0..t-1] gets it.
static int cyc_t(int r, int t, int *cyc) {
    LA = (t + 1) / 2; LB = t / 2; na = nb = 0;
    onp[r] = 1; path[0] = r; enum_paths(r, 0, LA, PA, &na); enum_paths(r, 0, LB, PB, &nb); onp[r] = 0;
    for (int i = 0; i < nh; i++) headA[i] = -1;
    for (int i = 0; i < na; i++) { int w = PA[i][LA - 1]; nextA[i] = headA[w]; headA[w] = i; }
    for (int j = 0; j < nb; j++) {
        int w = PB[j][LB - 1];
        sv++; for (int k = 0; k < LB - 1; k++) stamp[PB[j][k]] = sv;
        for (int i = headA[w]; i >= 0; i = nextA[i]) {
            int ok = 1;
            for (int k = 0; k < LA - 1 && ok; k++) if (stamp[PA[i][k]] == sv) ok = 0;
            if (ok && LA == LB && PA[i][0] == PB[j][0]) ok = 0;  // same path (only possible if LA == LB)
            if (ok) { int m = 0; cyc[m++] = r; for (int k = 0; k < LA; k++) cyc[m++] = PA[i][k]; for (int k = LB - 2; k >= 0; k--) cyc[m++] = PB[j][k]; return 1; }
        }
    }
    return 0;
}
// Walk inside a triangle from G-vertex x to G-vertex y (same triangle), using 1 or 2 edges.
static int tri_walk(int x, int y, int longway, int *out) {
    if (x == y) return 0;
    if (!longway) { out[0] = y; return 1; }
    for (int e = 0; e < 3; e++) { int z = g[x][e]; if (z != y && tri[z] == tri[x]) { out[0] = z; out[1] = y; return 2; } }
    return -1;
}
int main(void) {
    g = malloc(sizeof(int[3]) * MAXV); tri = malloc(sizeof(int) * MAXV); h = malloc(sizeof(int[3]) * MAXV); hedge = malloc(sizeof(int[3][2]) * MAXV);
    onp = calloc(MAXV, sizeof(int)); stamp = calloc(MAXV, sizeof(int)); PA = malloc(sizeof(int[MAXH]) * MAXP); PB = malloc(sizeof(int[MAXH]) * MAXP);
    headA = malloc(sizeof(int) * MAXV); nextA = malloc(sizeof(int) * MAXP);
    size_t cap = 1 << 24; char *line = malloc(cap);
    while (fgets(line, (int)cap, stdin)) {
        char id[64]; int off;
        if (sscanf(line, "%63s %d %*d %*d %n", id, &n, &off) < 2 || n > MAXV) continue;
        char *p = line + off;
        for (int v = 0; v < n; v++) for (int e = 0; e < 3; e++) { g[v][e] = (int)strtol(p, &p, 10); p++; }
        // triangles: each vertex must lie in exactly one
        int bad = 0; nh = 0;
        for (int v = 0; v < n; v++) tri[v] = -1;
        for (int v = 0; v < n && !bad; v++) {
            int cnt = 0, x = -1, y = -1;
            for (int i = 0; i < 3; i++) for (int j = i + 1; j < 3; j++) if (adjacent(g[v][i], g[v][j])) { cnt++; x = g[v][i]; y = g[v][j]; }
            if (cnt != 1) { bad = 1; break; }
            if (tri[v] < 0) { if (tri[x] >= 0 || tri[y] >= 0) { bad = 2; break; } tri[v] = tri[x] = tri[y] = nh++; }
            else if (tri[x] != tri[v] || tri[y] != tri[v]) { bad = 2; break; }
        }
        if (bad || 3 * nh != n) { printf("%s %d NOT_A_TRUNCATION code=%d\n", id, n, bad); fflush(stdout); continue; }
        int *deg = calloc(nh, sizeof(int));
        for (int v = 0; v < n && !bad; v++) for (int e = 0; e < 3; e++) {
            int w = g[v][e]; if (tri[w] == tri[v] || v > w) continue;
            int a = tri[v], b = tri[w];
            for (int k = 0; k < deg[a]; k++) if (h[a][k] == b) bad = 3;
            if (deg[a] >= 3 || deg[b] >= 3) bad = 4;
            if (bad) break;
            hedge[a][deg[a]][0] = v; hedge[a][deg[a]][1] = w; h[a][deg[a]++] = b;
            hedge[b][deg[b]][0] = w; hedge[b][deg[b]][1] = v; h[b][deg[b]++] = a;
        }
        for (int x = 0; x < nh && !bad; x++) if (deg[x] != 3) bad = 5;
        free(deg);
        if (bad) { printf("%s %d H_NOT_SIMPLE_CUBIC code=%d\n", id, n, bad); fflush(stdout); continue; }
        int cyc[40], have[33] = {0}, girthH = 0; char lens[200] = ""; int lp = 0;
        int best[40], bt = 0;
        for (int t = 3; t <= 32; t++) {
            int c[40];
            if (cyc_t(0, t, c)) { have[t] = 1; if (!girthH) girthH = t; lp += snprintf(lens + lp, sizeof lens - lp, "%d,", t);
                if (t >= 22 && !bt) { bt = t; memcpy(best, c, sizeof(int) * t); } }
        }
        int kill = 0;  // smallest 2^k <= 64 that Lemma 3 gives
        for (int L = 4; L <= 64 && !kill; L *= 2) for (int t = 3; t <= 32; t++) if (have[t] && 2 * t <= L && L <= 3 * t) { kill = L; break; }
        printf("%s %d H_vertices=%d girth_H=%d H_cycle_lengths_le32=%s lemma3_first=%d", id, n, nh, girthH, lp ? lens : "none,", kill);
        if (kill == 64 && bt) {
            // lift the bt-cycle of H to a 64-cycle of G: take the long way round 64 - 2*bt triangles
            int G64[80], m = 0, longs = 64 - 2 * bt, okc = 1;
            for (int i = 0; i < bt && okc; i++) {
                int x = best[i], y = best[(i + 1) % bt], z = best[(i + bt - 1) % bt];
                int in = -1, outv = -1, outw = -1;
                for (int e = 0; e < 3; e++) { if (h[x][e] == z) in = hedge[x][e][0]; if (h[x][e] == y) { outv = hedge[x][e][0]; outw = hedge[x][e][1]; } }
                if (in < 0 || outv < 0 || in == outv) { okc = 0; break; }
                if (m == 0) G64[m++] = in;
                int tmp[2], k = tri_walk(in, outv, longs > 0, tmp); if (longs > 0) longs--;
                if (k < 0) { okc = 0; break; }
                for (int j = 0; j < k; j++) G64[m++] = tmp[j];
                if (i + 1 < bt) G64[m++] = outw;
            }
            // edge-by-edge check in G
            int seen = 1;
            if (okc && m == 64) {
                for (int i = 0; i < 64 && okc; i++) if (!adjacent(G64[i], G64[(i + 1) % 64])) okc = 0;
                for (int i = 0; i < 64 && seen; i++) for (int j = i + 1; j < 64; j++) if (G64[i] == G64[j]) { seen = 0; break; }
            } else okc = 0;
            printf(" C64_in_G=%s cycle=", okc && seen ? "VERIFIED" : "FAILED");
            for (int i = 0; i < m; i++) printf("%d%c", G64[i], i + 1 < m ? ',' : ' ');
        }
        printf("\n"); fflush(stdout);
    }
    return 0;
}
