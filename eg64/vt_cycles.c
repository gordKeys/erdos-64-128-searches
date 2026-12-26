// Erdős #64 on the census of cubic vertex-transitive graphs.
// Input lines: id n girth bip adj   (adj: "a,b,c;a,b,c;..." 0-based)
// In a vertex-transitive graph a cycle of length L exists iff one passes through vertex 0.
// For each L = 4, 8, 16, ..., <= n: DFS for a simple path of length L returning to 0,
// pruned by BFS distance to 0. L <= 16 is exhaustive; longer L use a step budget.
// Output per graph: id n girth bip result   where result = kill length, or SURVIVOR/UNKNOWN details.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAXV 2100
static int N, adj[MAXV][3], dist_[MAXV], onpath[MAXV];
static long long budget;

static void bfs(int s) {
    static int q[MAXV];
    for (int i = 0; i < N; i++) dist_[i] = -1;
    int h = 0, t = 0; q[t++] = s; dist_[s] = 0;
    while (h < t) { int u = q[h++]; for (int e = 0; e < 3; e++) { int w = adj[u][e]; if (dist_[w] < 0) { dist_[w] = dist_[u] + 1; q[t++] = w; } } }
}
static int dfs(int u, int d, int L) {
    if (--budget < 0) return -1;
    for (int e = 0; e < 3; e++) {
        int w = adj[u][e];
        if (w == 0 && d + 1 == L) return 1;
        if (onpath[w] || dist_[w] < 0 || dist_[w] > L - d - 1) continue;
        onpath[w] = 1; int r = dfs(w, d + 1, L); onpath[w] = 0;
        if (r) return r;
    }
    return 0;
}
static int cycle0(int L, long long bud) {
    memset(onpath, 0, sizeof(int) * N); onpath[0] = 1; budget = bud;
    return dfs(0, 0, L);
}
int main(int argc, char **argv) {
    long long bud = argc > 1 ? atoll(argv[1]) : 200000000LL;
    static char line[1 << 16];
    long long graphs = 0, kills[16] = {0}, unknown = 0, surv = 0;
    while (fgets(line, sizeof line, stdin)) {
        int id, n, g, bip, off;
        if (sscanf(line, "%d %d %d %d %n", &id, &n, &g, &bip, &off) < 4 || n > MAXV) { fprintf(stderr, "skip %s", line); continue; }
        N = n; char *p = line + off;
        for (int v = 0; v < n; v++) for (int e = 0; e < 3; e++) { adj[v][e] = (int)strtol(p, &p, 10); p++; }
        bfs(0);
        graphs++;
        int res = 0, k = 0, L;
        for (L = 4, k = 0; L <= n; L *= 2, k++) {
            int r = cycle0(L, L <= 16 ? (1LL << 40) : bud);
            if (r == 1) { res = L; kills[k]++; break; }
            if (r < 0) { res = -L; break; }
        }
        if (res > 0) printf("%d %d %d %d kill=%d\n", id, n, g, bip, res);
        else if (res < 0) { unknown++; printf("%d %d %d %d UNKNOWN_at=%d\n", id, n, g, bip, -res); }
        else { surv++; printf("%d %d %d %d *** SURVIVOR (no cycle of length 2^k <= n)\n", id, n, g, bip); }
        fflush(stdout);
    }
    fprintf(stderr, "graphs=%lld kills: C4=%lld C8=%lld C16=%lld C32=%lld C64=%lld C128=%lld C256=%lld C512=%lld C1024=%lld unknown=%lld survivors=%lld\n",
            graphs, kills[0], kills[1], kills[2], kills[3], kills[4], kills[5], kills[6], kills[7], kills[8], unknown, surv);
    return 0;
}
