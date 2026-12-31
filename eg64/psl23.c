// Erdős #64: truncations of the (2,3)-coset graphs of PSL(2,p), built directly from H.
//
// For a in PSL(2,p) of order 2 and b of order 3 generating PSL(2,p), let G = Cay(PSL(2,p), {a, b, b^-1})
// (right multiplication). Its triangles are the cosets g<b>, and contracting them gives the cubic graph
// H with vertices g<b> and edges g<b> -- g b^i a <b> (i = 0, 1, 2). G = T(H), and H is
// vertex-transitive (PSL(2,p) acts on the cosets). By Lemma 3, T(H) has a 2^k-cycle iff H has a
// t-cycle with 2t <= 2^k <= 3t:  4: none;  8: t in 3..4;  16: 6..8;  32: 11..16;  64: 22..32;  128: 43..64.
//
// Pairs: a = [0 1; -1 0], b = [x y; z 1-x] (trace 1, so order 3 in PSL), with tr(ab) = z - y = lam.
// One pair is built for each lam in 0..(p-1)/2 (tr(ab) is defined up to sign in PSL). Generation is
// checked by counting the cosets reached (= |<a,b>| / 3).
//
// For each H: exact cycle lengths t = 3..32 through one vertex (meet in the middle); then the first
// 2^k with a cycle in T(H) by Lemma 3. If no t in 3..32 gives one (no kill up to 64), a DFS with a step
// budget looks for t in 43..64 (kill at 128).
// Usage: psl23 p   Output: one line per lam; cycles are given as coset representatives (matrix entries a.b.c.d).
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

typedef struct { int a, b, c, d; } M;
static int p, inv_[1 << 12];
static M canon(M x) {
    M y = { (p - x.a) % p, (p - x.b) % p, (p - x.c) % p, (p - x.d) % p };
    int s = x.a != y.a ? x.a < y.a : x.b != y.b ? x.b < y.b : x.c != y.c ? x.c < y.c : x.d <= y.d;
    return s ? x : y;
}
static uint64_t code(M x) { return (((uint64_t)x.a * p + x.b) * p + x.c) * p + x.d; }
static M mul(M x, M y) {
    M z = { (int)(((long)x.a * y.a + (long)x.b * y.c) % p), (int)(((long)x.a * y.b + (long)x.b * y.d) % p),
            (int)(((long)x.c * y.a + (long)x.d * y.c) % p), (int)(((long)x.c * y.b + (long)x.d * y.d) % p) };
    return canon(z);
}
static M A, B;
// coset key of x<b>: smallest code among x, xb, xb^2; *rep gets that element
static uint64_t ckey(M x, M *rep) {
    M x1 = mul(x, B), x2 = mul(x1, B); uint64_t k0 = code(x), k1 = code(x1), k2 = code(x2);
    if (k0 <= k1 && k0 <= k2) { *rep = x; return k0; }
    if (k1 <= k2) { *rep = x1; return k1; }
    *rep = x2; return k2;
}
// hash: key -> id
static uint64_t *hk; static int *hv; static size_t hcap;
static int hget(uint64_t k) { size_t i = (k * 0x9E3779B97F4A7C15ULL) & (hcap - 1); while (hv[i] >= 0) { if (hk[i] == k) return hv[i]; i = (i + 1) & (hcap - 1); } return -1; }
static void hput(uint64_t k, int v) { size_t i = (k * 0x9E3779B97F4A7C15ULL) & (hcap - 1); while (hv[i] >= 0) i = (i + 1) & (hcap - 1); hk[i] = k; hv[i] = v; }

static int nh, (*h)[3]; static M *reps;
#define MAXH 16
#define MAXP (3 << 15)
static int path[70], *onp, *stamp, sv, (*PA)[MAXH], (*PB)[MAXH], na, nb, *headA, *nextA;
static void enum_paths(int u, int d, int L, int (*P)[MAXH], int *np) {
    if (d == L) { memcpy(P[(*np)++], path + 1, sizeof(int) * L); return; }
    for (int e = 0; e < 3; e++) { int w = h[u][e]; if (onp[w]) continue; onp[w] = 1; path[d + 1] = w; enum_paths(w, d + 1, L, P, np); onp[w] = 0; }
}
static int cyc_t(int r, int t, int *cyc) {
    int LA = (t + 1) / 2, LB = t / 2; na = nb = 0;
    onp[r] = 1; path[0] = r; enum_paths(r, 0, LA, PA, &na); enum_paths(r, 0, LB, PB, &nb); onp[r] = 0;
    for (int i = 0; i < na; i++) { int w = PA[i][LA - 1]; nextA[i] = headA[w]; headA[w] = i; }
    int found = 0;
    for (int j = 0; j < nb && !found; j++) {
        int w = PB[j][LB - 1];
        sv++; for (int k = 0; k < LB - 1; k++) stamp[PB[j][k]] = sv;
        for (int i = headA[w]; i >= 0; i = nextA[i]) {
            int ok = 1;
            for (int k = 0; k < LA - 1 && ok; k++) if (stamp[PA[i][k]] == sv) ok = 0;
            if (ok && LA == LB && PA[i][0] == PB[j][0]) ok = 0;
            if (ok) { int m = 0; cyc[m++] = r; for (int k = 0; k < LA; k++) cyc[m++] = PA[i][k]; for (int k = LB - 2; k >= 0; k--) cyc[m++] = PB[j][k]; found = 1; break; }
        }
    }
    for (int i = 0; i < na; i++) headA[PA[i][LA - 1]] = -1;
    return found;
}
// DFS for a t-cycle through r (t > 32), pruned by BFS distance, with a step budget
static int *dist; static long long budget;
static int dfs(int r, int u, int d, int t) {
    if (--budget < 0) return -1;
    for (int e = 0; e < 3; e++) {
        int w = h[u][e];
        if (w == r && d + 1 == t) return 1;
        if (onp[w] || dist[w] > t - d - 1) continue;
        onp[w] = 1; path[d + 1] = w; int x = dfs(r, w, d + 1, t); onp[w] = 0;
        if (x) return x;
    }
    return 0;
}
int main(int argc, char **argv) {
    p = atoi(argv[1]);
    for (int x = 1; x < p; x++) for (int y = 1; y < p; y++) if (x * y % p == 1) inv_[x] = y;
    long n = (long)p * ((long)p * p - 1) / 2, ncos = n / 3;
    hcap = 1; while (hcap < 2 * (size_t)ncos) hcap <<= 1;
    hk = malloc(8 * hcap); hv = malloc(4 * hcap); h = malloc(sizeof(int[3]) * ncos); reps = malloc(sizeof(M) * ncos);
    onp = calloc(ncos, 4); stamp = calloc(ncos, 4); headA = malloc(4 * ncos); dist = malloc(4 * ncos);
    PA = malloc(sizeof(int[MAXH]) * MAXP); PB = malloc(sizeof(int[MAXH]) * MAXP); nextA = malloc(4 * MAXP);
    for (long i = 0; i < ncos; i++) headA[i] = -1;
    A = canon((M){ 0, 1, p - 1, 0 });
    for (int lam = 0; lam <= (p - 1) / 2; lam++) {
        // find x, y with y^2 + lam*y - (x - x^2 - 1) = 0, z = y + lam
        int found = 0; M b0 = { 0, 0, 0, 0 };
        for (int x = 0; x < p && !found; x++) for (int y = 0; y < p && !found; y++) {
            long z = (y + lam) % p;
            if ((((long)x * (1 - x + p) - (long)y * z) % p + p) % p == 1 % p) { b0 = (M){ x, y, (int)z, (1 - x + p) % p }; found = 1; }
        }
        if (!found) { printf("p=%d lam=%d NO_PAIR\n", p, lam); continue; }
        B = canon(b0);
        // BFS over cosets
        memset(hv, -1, 4 * hcap); nh = 0;
        M r0; uint64_t k0 = ckey(canon((M){ 1, 0, 0, 1 }), &r0); hput(k0, nh); reps[nh++] = r0;
        int bad = 0;
        for (long q = 0; q < nh && !bad; q++) {
            M g = reps[q], gb = g;
            for (int i = 0; i < 3; i++) {
                M nb_; uint64_t k = ckey(mul(gb, A), &nb_);
                int id = hget(k);
                if (id < 0) { if (nh >= ncos) { bad = 1; break; } id = nh; hput(k, nh); reps[nh++] = nb_; }
                h[q][i] = id; gb = mul(gb, B);
            }
        }
        if (bad) { printf("p=%d lam=%d OVERFLOW\n", p, lam); continue; }
        if (nh != ncos) { printf("p=%d lam=%d not_generating cosets=%d\n", p, lam, nh); fflush(stdout); continue; }
        int simple = 1;
        for (int v = 0; v < nh && simple; v++) { if (h[v][0] == v || h[v][1] == v || h[v][2] == v || h[v][0] == h[v][1] || h[v][0] == h[v][2] || h[v][1] == h[v][2]) simple = 0; }
        if (!simple) { printf("p=%d lam=%d H_not_simple\n", p, lam); fflush(stdout); continue; }
        int have[33] = {0}, girth = 0, cyc[40], kc[40], kt = 0; char lens[256] = ""; int lp = 0;
        for (int t = 3; t <= 32; t++) if (cyc_t(0, t, cyc)) { have[t] = 1; if (!girth) girth = t; lp += snprintf(lens + lp, sizeof lens - lp, "%d,", t); }
        int kill = 0;
        for (int L = 4; L <= 64 && !kill; L *= 2) for (int t = 3; t <= 32; t++) if (have[t] && 2 * t <= L && L <= 3 * t) { kill = L; kt = t; break; }
        printf("p=%d lam=%d H_vertices=%d girth_H=%d lens_le32=%s first_in_TH=", p, lam, nh, girth, lp ? lens : "none,");
        if (kill) {
            cyc_t(0, kt, kc);
            printf("%d via_t=%d cycle_reps=", kill, kt);
            for (int i = 0; i < kt; i++) printf("%d.%d.%d.%d%c", reps[kc[i]].a, reps[kc[i]].b, reps[kc[i]].c, reps[kc[i]].d, i + 1 < kt ? ',' : ' ');
        } else {
            // look for t in 43..64 (kill at 128)
            for (long i = 0; i < nh; i++) dist[i] = -1;
            int *qq = malloc(4 * nh), hh = 0, tt = 0; qq[tt++] = 0; dist[0] = 0;
            while (hh < tt) { int u = qq[hh++]; for (int e = 0; e < 3; e++) { int w = h[u][e]; if (dist[w] < 0) { dist[w] = dist[u] + 1; qq[tt++] = w; } } }
            free(qq);
            int got = 0;
            for (int t = 43; t <= 64 && !got; t++) {
                budget = 2000000000LL; memset(onp, 0, 4 * nh); onp[0] = 1; path[0] = 0;
                int x = dfs(0, 0, 0, t);
                if (x == 1) { got = t; printf("128 via_t=%d cycle_reps=", t); for (int i = 0; i < t; i++) printf("%d.%d.%d.%d%c", reps[path[i]].a, reps[path[i]].b, reps[path[i]].c, reps[path[i]].d, i + 1 < t ? ',' : ' '); }
                else if (x < 0) printf("[budget_out_t=%d] ", t);
            }
            if (!got) printf("BEYOND_128_OR_UNKNOWN ");
        }
        printf("gens=a[%d %d;%d %d],b[%d %d;%d %d]\n", A.a, A.b, A.c, A.d, B.a, B.b, B.c, B.d);
        fflush(stdout);
    }
    return 0;
}
