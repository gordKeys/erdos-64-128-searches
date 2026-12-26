// Erdős #64 (Erdős–Gyárfás): look for cubic graphs with no cycle of length 2^k (k>=2)
// among graphs with a cyclic automorphism Z_m with two vertex orbits {a_i}, {b_i}:
//   family I : I-graphs I(m,j,k)      a_i~a_{i±j}, b_i~b_{i±k}, a_i~b_i  (includes generalized Petersen GP(m,k) = I(m,1,k))
//   family H : cyclic Haar graphs      a_i~b_i, b_{i+s}, b_{i+t}          (bipartite)
// Every cycle can be rotated to pass through a_0 or b_0, so a cycle of length L exists
// iff one passes through a_0 or b_0. A graph survives a length L if neither has one.
// Usage: cyclic_lifts I|H mmin mmax
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAXV 8192
static int N, adj[MAXV][3], dist_[MAXV], onpath[MAXV];
static long long budget;

static void bfs(int s) {
    static int q[MAXV];
    for (int i = 0; i < N; i++) dist_[i] = -1;
    int h = 0, t = 0; q[t++] = s; dist_[s] = 0;
    while (h < t) { int u = q[h++]; for (int e = 0; e < 3; e++) { int w = adj[u][e]; if (dist_[w] < 0) { dist_[w] = dist_[u] + 1; q[t++] = w; } } }
}
// simple path from start, currently at u having used d edges; want a cycle of total length L
static int dfs(int start, int u, int d, int L) {
    if (--budget < 0) return -1;
    for (int e = 0; e < 3; e++) {
        int w = adj[u][e];
        if (w == start && d + 1 == L) return 1;
        if (onpath[w]) continue;
        if (dist_[w] < 0 || dist_[w] > L - d - 1) continue;   // must still be able to return
        onpath[w] = 1;
        int r = dfs(start, w, d + 1, L);
        onpath[w] = 0;
        if (r) return r;
    }
    return 0;
}
// 1 = has cycle of length L through s, 0 = none, -1 = budget exhausted (unknown)
static int cycle_through(int s, int L, long long bud) {
    bfs(s); memset(onpath, 0, sizeof(int) * N); onpath[s] = 1; budget = bud;
    int r = dfs(s, s, 0, L); onpath[s] = 0; return r;
}
static int has_cycle(int L, long long bud, int m) {
    int r1 = cycle_through(0, L, bud); if (r1 == 1) return 1;
    int r2 = cycle_through(m, L, bud); if (r2 == 1) return 1;
    return (r1 < 0 || r2 < 0) ? -1 : 0;
}
static int simple_cubic(void) {
    for (int v = 0; v < N; v++) for (int a = 0; a < 3; a++) {
        if (adj[v][a] == v) return 0;
        for (int b = a + 1; b < 3; b++) if (adj[v][a] == adj[v][b]) return 0;
    }
    return 1;
}
int main(int argc, char **argv) {
    if (argc < 4) { fprintf(stderr, "usage: %s I|H mmin mmax\n", argv[0]); return 1; }
    char fam = argv[1][0]; int mmin = atoi(argv[2]), mmax = atoi(argv[3]);
    long long tested = 0, surv[8] = {0};
    for (int m = mmin; m <= mmax; m++) {
        N = 2 * m; if (N > MAXV) break;
        int p1max = (fam == 'I') ? (m - 1) / 2 : m - 1;
        for (int p = 1; p <= p1max; p++) for (int q = (fam == 'I' ? p : p + 1); q <= p1max; q++) {
            for (int i = 0; i < m; i++) {
                if (fam == 'I') {
                    adj[i][0] = (i + p) % m; adj[i][1] = (i - p + m) % m; adj[i][2] = m + i;
                    adj[m + i][0] = m + (i + q) % m; adj[m + i][1] = m + (i - q + m) % m; adj[m + i][2] = i;
                } else {
                    adj[i][0] = m + i; adj[i][1] = m + (i + p) % m; adj[i][2] = m + (i + q) % m;
                    adj[m + i][0] = i; adj[m + i][1] = (i - p + m) % m; adj[m + i][2] = (i - q + m) % m;
                }
            }
            if (!simple_cubic()) continue;
            tested++;
            int L, k, dead = 0;
            for (k = 0, L = 4; L <= N; L *= 2, k++) {
                long long bud = (L <= 16) ? (1LL << 40) : 2000000000LL;   // exhaustive up to 16
                int r = has_cycle(L, bud, m);
                if (r == 1) { dead = 1; break; }
                surv[k]++;
                if (r < 0) { printf("UNKNOWN %c m=%d p=%d q=%d L=%d (budget)\n", fam, m, p, q, L); fflush(stdout); dead = 1; break; }
            }
            if (getenv("VERBOSE")) printf("G %c %d %d %d kill=%d\n", fam, m, p, q, dead ? L : 0);
            if (!dead) { printf("*** COUNTEREXAMPLE CANDIDATE %c m=%d p=%d q=%d n=%d\n", fam, m, p, q, N); fflush(stdout); }
        }
        if (m % 50 == 0) { fprintf(stderr, "%c m=%d tested=%lld free-of C4:%lld C4,8:%lld C4..16:%lld C4..32:%lld\n", fam, m, tested, surv[0], surv[1], surv[2], surv[3]); }
    }
    printf("DONE %c m=%d..%d graphs=%lld  survive C4:%lld  C4,C8:%lld  C4..C16:%lld  C4..C32:%lld  C4..C64:%lld\n",
           fam, mmin, mmax, tested, surv[0], surv[1], surv[2], surv[3], surv[4]);
    return 0;
}
