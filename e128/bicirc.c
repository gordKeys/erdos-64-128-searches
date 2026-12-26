// Erdős #128 on bi-circulants.  Vertices a_i = i, b_i = m+i (i in Z_m), n = 2m.
// Edges: a_i~a_{i+r} (r in R), b_i~b_{i+t} (t in T), a_i~b_{i+s} (s in S); R, T symmetric.
// Triangle-free  <=>  R, T sum-free  and  (S-S)\{0} disjoint from R ∪ T.
// A counterexample stays one when edges are added, so only triples that are maximal
// (no symmetric pair addable to R or T, no element addable to S) need checking.
// Symmetries used to cut work (completeness only needs one representative per class):
//   S -> uS + c (u unit, with R,T -> uR,uT), and (R,T,S) ≅ (T,R,S) via a_i <-> b_{-i}.
// So S runs over canonical representatives under shift+multiplier, and R <= T.
// For each maximal triple: tabu local search for W, |W| = m, with 50 e(W) <= n^2.
// Output (one line per graph): m R T S e W   (masks in hex; W is a 2m-bit mask as two hex words
//   a-part, b-part) and "ok" if ruled out, "HARD" otherwise.
// Usage: bicirc m restarts iters_per_vertex [modulus residue]  (optional: only S-classes with idx%modulus==residue)
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

typedef uint64_t u64;
static int m, n, nunits, units[64];
static u64 FULLM;
static inline u64 rot(u64 x, int k) { k %= m; if (!k) return x; return ((x << k) | (x >> (m - k))) & FULLM; }
static inline u64 mulset(u64 x, int u) { u64 r = 0; while (x) { int i = __builtin_ctzll(x); x &= x - 1; r |= 1ULL << ((i * u) % m); } return r; }
static inline u64 negset(u64 x) { return mulset(x, m - 1); }
static int gcd(int a, int b) { while (b) { int t = a % b; a = b; b = t; } return a; }

// ---------- canonical S under x -> u x + c ----------
static int canonical_S(u64 S) {
    // S contains 0 (caller guarantees). Compare with every image that also contains 0.
    for (int ui = 0; ui < nunits; ui++) {
        u64 US = mulset(S, units[ui]);
        u64 t = US;
        while (t) { int i = __builtin_ctzll(t); t &= t - 1; u64 img = rot(US, (m - i) % m); if (img < S) return 0; }
    }
    return 1;
}
// ---------- maximal symmetric sum-free subsets of allowed set A ----------
static u64 Lst[1 << 20]; static int nL;
static int reps[40], nreps;
static int sumfree_add_ok(u64 R, int x) {
    u64 Tn = R | (1ULL << x) | (1ULL << ((m - x) % m));
    return (rot(Tn, x) & Tn) == 0;   // symmetric, so +x suffices
}
static void recR(int i, u64 R, u64 A) {
    if (i == nreps) {
        for (int j = 0; j < nreps; j++) { int x = reps[j]; if (!((R >> x) & 1) && ((A >> x) & 1) && sumfree_add_ok(R, x)) return; }
        if (nL < (1 << 20)) Lst[nL++] = R; else { fprintf(stderr, "list overflow\n"); exit(1); }
        return;
    }
    int x = reps[i];
    if (((A >> x) & 1) && sumfree_add_ok(R, x)) recR(i + 1, R | (1ULL << x) | (1ULL << ((m - x) % m)), A);
    recR(i + 1, R, A);
}
// ---------- local search on the 2m-vertex graph ----------
#define MAXN 128
static int N, k, adjn[MAXN][MAXN], dg[MAXN];
static int inW[MAXN], degW[MAXN], tabu[MAXN], best[MAXN];
static u64 rs = 88172645463325252ULL;
static inline uint32_t rnd(void) { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return (uint32_t)rs; }
static int search(int restarts, int iters, int target) {
    int bestE = 1 << 30;
    for (int r = 0; r < restarts; r++) {
        int perm[MAXN]; for (int i = 0; i < N; i++) perm[i] = i;
        for (int i = N - 1; i > 0; i--) { int j = rnd() % (i + 1), t = perm[i]; perm[i] = perm[j]; perm[j] = t; }
        memset(inW, 0, sizeof(int) * N); memset(degW, 0, sizeof(int) * N); memset(tabu, 0, sizeof(int) * N);
        for (int i = 0; i < k; i++) inW[perm[i]] = 1;
        int e = 0;
        for (int v = 0; v < N; v++) if (inW[v]) for (int j = 0; j < dg[v]; j++) degW[adjn[v][j]]++;
        for (int v = 0; v < N; v++) if (inW[v]) e += degW[v];
        e /= 2;
        if (e < bestE) { bestE = e; memcpy(best, inW, sizeof(int) * N); if (e <= target) return e; }
        for (int it = 1; it <= iters; it++) {
            int u = -1, bu = -1, cnt = 0;
            for (int v = 0; v < N; v++) if (inW[v] && tabu[v] < it) {
                if (degW[v] > bu) { bu = degW[v]; u = v; cnt = 1; } else if (degW[v] == bu && rnd() % (++cnt) == 0) u = v; }
            if (u < 0) break;
            inW[u] = 0; e -= degW[u]; for (int j = 0; j < dg[u]; j++) degW[adjn[u][j]]--;
            int w = -1, bw = 1 << 30; cnt = 0;
            for (int v = 0; v < N; v++) if (!inW[v] && v != u && tabu[v] < it) {
                if (degW[v] < bw) { bw = degW[v]; w = v; cnt = 1; } else if (degW[v] == bw && rnd() % (++cnt) == 0) w = v; }
            if (w < 0) w = u;
            inW[w] = 1; e += degW[w]; for (int j = 0; j < dg[w]; j++) degW[adjn[w][j]]++;
            tabu[u] = it + 3 + rnd() % 8; tabu[w] = it + 1 + rnd() % 4;
            if (e < bestE) { bestE = e; memcpy(best, inW, sizeof(int) * N); if (e <= target) return e; }
        }
    }
    return bestE;
}
static void build(u64 R, u64 T, u64 S) {
    N = 2 * m; k = N / 2;
    for (int v = 0; v < N; v++) dg[v] = 0;
    for (int i = 0; i < m; i++) {
        for (int x = 1; x < m; x++) {
            if ((R >> x) & 1) adjn[i][dg[i]++] = (i + x) % m;
            if ((T >> x) & 1) adjn[m + i][dg[m + i]++] = m + (i + x) % m;
        }
        for (int s = 0; s < m; s++) if ((S >> s) & 1) {
            int j = m + (i + s) % m;
            adjn[i][dg[i]++] = j; adjn[j][dg[j]++] = i;
        }
    }
}
int main(int argc, char **argv) {
    m = atoi(argv[1]); int restarts = atoi(argv[2]), ipv = atoi(argv[3]);
    int modulus = argc > 5 ? atoi(argv[4]) : 1, residue = argc > 5 ? atoi(argv[5]) : 0;
    if (m < 2 || m > 60) { fprintf(stderr, "m out of range\n"); return 1; }
    n = 2 * m; FULLM = (m == 64) ? ~0ULL : ((1ULL << m) - 1);
    nunits = 0; for (int u = 1; u < m; u++) if (gcd(u, m) == 1) units[nunits++] = u;
    if (m == 1) { units[0] = 0; nunits = 1; }
    nreps = 0; for (int x = 1; x <= m / 2; x++) reps[nreps++] = x;
    int target = (n * n) / 50;
    long long Sclasses = 0, graphs = 0, hard = 0;
    long long idx = -1;
    for (u64 rest = 0; rest < (1ULL << (m - 1)); rest++) {
        if ((long long)(rest % modulus) != residue) continue;   // split the S range across jobs
        u64 S = 1 | (rest << 1);                    // 0 in S
        if (!canonical_S(S)) continue;
        idx++;
        Sclasses++;
        // D = (S - S) \ {0}
        u64 D = 0, t = S;
        u64 negS = negset(S);
        while (t) { int i = __builtin_ctzll(t); t &= t - 1; D |= rot(negS, i); }
        D &= ~1ULL;
        u64 A = FULLM & ~D & ~1ULL;
        nL = 0; recR(0, 0, A);
        for (int a = 0; a < nL; a++) for (int b = a; b < nL; b++) {
            u64 R = Lst[a], T = Lst[b], U = R | T;
            // S maximal: every s' not in S creates a difference in R ∪ T
            int maximal = 1;
            for (int sp = 0; sp < m && maximal; sp++) if (!((S >> sp) & 1)) {
                if ((rot(negS, sp) & U) == 0) maximal = 0;       // differences s' - S miss R ∪ T
            }
            if (!maximal) continue;
            graphs++;
            build(R, T, S);
            int e = search(restarts, ipv * N, target);
            u64 wa = 0, wb = 0;
            for (int i = 0; i < m; i++) { if (best[i]) wa |= 1ULL << i; if (best[m + i]) wb |= 1ULL << i; }
            int ok = e <= target;
            if (!ok) hard++;
            printf("%d %llx %llx %llx %d %llx %llx %s\n", m, (unsigned long long)R, (unsigned long long)T, (unsigned long long)S, e,
                   (unsigned long long)wa, (unsigned long long)wb, ok ? "ok" : "HARD");
        }
    }
    fprintf(stderr, "m=%d n=%d Sclasses=%lld graphs=%lld hard=%lld\n", m, n, Sclasses, graphs, hard);
    return 0;
}
