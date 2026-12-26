// Erdős #128, fast first pass (C port of evaluate.py's local search).
// For each circulant Cay(Z_n, S) (input "n d x1 x2 ..."), search for T, |T| = floor(n/2),
// with e(T) <= n^2/50 (50 e <= n^2). Found -> print witness in evaluate.py's format, so
// verify_witnesses.py can re-check it. Not found -> print a NEEDS_EXACT line for evaluate.py.
// Local search: tabu swaps (remove the T-vertex with most T-neighbours, add the outside
// vertex with fewest), random restarts. Usage: evaluate_fast restarts iters_per_vertex seed < in
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define MAXN 256
static int n, k, S[MAXN], ns, nbr[MAXN][MAXN], deg;
static int inT[MAXN], degT[MAXN], tabu[MAXN], best[MAXN];
static uint64_t rng_s;
static inline uint32_t rnd(void) { rng_s ^= rng_s << 13; rng_s ^= rng_s >> 7; rng_s ^= rng_s << 17; return (uint32_t)rng_s; }

static int search(int restarts, int iters, int target) {
    int bestE = 1 << 30;
    for (int r = 0; r < restarts; r++) {
        int perm[MAXN];
        for (int i = 0; i < n; i++) perm[i] = i;
        for (int i = n - 1; i > 0; i--) { int j = rnd() % (i + 1), t = perm[i]; perm[i] = perm[j]; perm[j] = t; }
        memset(inT, 0, sizeof(int) * n); memset(degT, 0, sizeof(int) * n); memset(tabu, 0, sizeof(int) * n);
        for (int i = 0; i < k; i++) inT[perm[i]] = 1;
        int e = 0;
        for (int v = 0; v < n; v++) if (inT[v]) for (int j = 0; j < deg; j++) degT[nbr[v][j]]++;
        for (int v = 0; v < n; v++) if (inT[v]) e += degT[v];
        e /= 2;
        if (e < bestE) { bestE = e; memcpy(best, inT, sizeof(int) * n); if (e <= target) return e; }
        for (int it = 1; it <= iters; it++) {
            // remove u in T with max degT (non-tabu, random tie-break)
            int u = -1, bu = -1, cnt = 0;
            for (int v = 0; v < n; v++) if (inT[v] && tabu[v] < it) {
                if (degT[v] > bu) { bu = degT[v]; u = v; cnt = 1; }
                else if (degT[v] == bu && rnd() % (++cnt) == 0) u = v;
            }
            if (u < 0) break;
            inT[u] = 0; e -= degT[u];
            for (int j = 0; j < deg; j++) degT[nbr[u][j]]--;
            // add v outside with min degT (non-tabu, v != u)
            int w = -1, bw = 1 << 30; cnt = 0;
            for (int v = 0; v < n; v++) if (!inT[v] && v != u && tabu[v] < it) {
                if (degT[v] < bw) { bw = degT[v]; w = v; cnt = 1; }
                else if (degT[v] == bw && rnd() % (++cnt) == 0) w = v;
            }
            if (w < 0) w = u;
            inT[w] = 1; e += degT[w];
            for (int j = 0; j < deg; j++) degT[nbr[w][j]]++;
            tabu[u] = it + 3 + rnd() % 8; tabu[w] = it + 1 + rnd() % 4;
            if (e < bestE) { bestE = e; memcpy(best, inT, sizeof(int) * n); if (e <= target) return e; }
        }
    }
    return bestE;
}
int main(int argc, char **argv) {
    int restarts = argc > 1 ? atoi(argv[1]) : 4, ipv = argc > 2 ? atoi(argv[2]) : 20;
    rng_s = argc > 3 ? strtoull(argv[3], 0, 10) : 88172645463325252ULL;
    char line[4096];
    long long tot = 0, ruled = 0, hard = 0;
    while (fgets(line, sizeof line, stdin)) {
        if (line[0] == '#') continue;
        char *p = line; int d;
        n = (int)strtol(p, &p, 10); d = (int)strtol(p, &p, 10); ns = 0;
        if (n <= 0 || n > MAXN) continue;
        while (1) { char *q; long x = strtol(p, &q, 10); if (q == p) break; S[ns++] = (int)x; p = q; }
        k = n / 2; deg = 0;
        int isS[MAXN] = {0};
        for (int i = 0; i < ns; i++) { isS[S[i] % n] = 1; isS[(n - S[i]) % n] = 1; }
        for (int x = 1; x < n; x++) if (isS[x]) { for (int v = 0; v < n; v++) nbr[v][deg] = (v + x) % n; deg++; }
        if (deg != d) { fprintf(stderr, "degree mismatch n=%d\n", n); return 1; }
        int target = (n * n) / 50;              // ruled out iff e <= floor(n^2/50)
        int e = search(restarts, ipv * n, target);
        tot++;
        printf("n=%d d=%d S=[", n, d); for (int i = 0; i < ns; i++) printf(i ? ", %d" : "%d", S[i]);
        if (e <= target) {
            ruled++;
            printf("] thr=%.2f heur=%d exact=None ratio=%.5f ruled_out T=[", n * n / 50.0, e, (double)e / n / n);
            int first = 1; for (int v = 0; v < n; v++) if (best[v]) { printf(first ? "%d" : ", %d", v); first = 0; }
            printf("]\n");
        } else { hard++; printf("] thr=%.2f heur=%d NEEDS_EXACT\n", n * n / 50.0, e); }
    }
    fprintf(stderr, "graphs=%lld ruled_out=%lld needs_exact=%lld\n", tot, ruled, hard);
    return 0;
}
