// Erdős #128: enumerate maximal symmetric sum-free S ⊂ Z_n (i.e. maximal triangle-free circulants
// Cay(Z_n,S)), one per multiplier class {uS : gcd(u,n)=1}.  C port of enum_circ.py.
// A leaf is printed only if its sorted representative list is the lexicographically smallest
// in its multiplier class (orderly generation: no hash set needed).
// Output lines: n d x1 x2 ...   (representatives x <= n/2), same as enum_circ.py.
// Usage: enum_circ nmin nmax
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#define W 4                      // 256-bit sets, n <= 256
typedef struct { uint64_t w[W]; } bs;
static int n, half, nunits, units[256];
static long long leaves, printed;
static int splitD = 0, job = 0;   // job j handles the subtree whose first splitD include/skip decisions equal the bits of j

static inline int  get(const bs *a, int i) { return (a->w[i >> 6] >> (i & 63)) & 1; }
static inline void set1(bs *a, int i) { a->w[i >> 6] |= 1ULL << (i & 63); }

static bs FULL;
static inline void shl(const bs *a, int k, bs *r) {           // r = a << k (k < 64*W), truncated to W words
    int ws = k >> 6, bsft = k & 63;
    for (int i = W - 1; i >= 0; i--) {
        uint64_t v = 0;
        if (i - ws >= 0) { v = a->w[i - ws] << bsft; if (bsft && i - ws - 1 >= 0) v |= a->w[i - ws - 1] >> (64 - bsft); }
        r->w[i] = v;
    }
}
static inline void shr(const bs *a, int k, bs *r) {           // r = a >> k
    int ws = k >> 6, bsft = k & 63;
    for (int i = 0; i < W; i++) {
        uint64_t v = 0;
        if (i + ws < W) { v = a->w[i + ws] >> bsft; if (bsft && i + ws + 1 < W) v |= a->w[i + ws + 1] << (64 - bsft); }
        r->w[i] = v;
    }
}
// does S (symmetric, sum-free) stay sum-free after adding {x,-x}?  i.e. (T+x) ∩ T empty, T = S ∪ {±x}
static int ok_add(const bs *S, int x) {
    bs T = *S; set1(&T, x); set1(&T, (n - x) % n);
    bs A, B; shl(&T, x, &A); shr(&T, n - x, &B);   // rotation of T by +x within n bits
    uint64_t acc = 0;
    for (int i = 0; i < W; i++) acc |= (A.w[i] | B.w[i]) & FULL.w[i] & T.w[i];
    return acc == 0;
}
static int reps[130], nreps, chosen[130], nch;

static int is_canonical(void) {
    // chosen[] is increasing; compare with sorted reps of u*S for each unit u
    int t[130];
    for (int ui = 1; ui < nunits; ui++) {           // units[0] == 1
        int u = units[ui];
        for (int i = 0; i < nch; i++) { int y = (u * chosen[i]) % n; t[i] = y <= n - y ? y : n - y; }
        // insertion sort (nch small)
        for (int i = 1; i < nch; i++) { int v = t[i], j = i - 1; while (j >= 0 && t[j] > v) { t[j + 1] = t[j]; j--; } t[j + 1] = v; }
        for (int i = 0; i < nch; i++) { if (t[i] < chosen[i]) return 0; if (t[i] > chosen[i]) break; }
    }
    return 1;
}
static void rec(int i, bs *S) {
    if (i == nreps) {
        for (int j = 0; j < nreps; j++) if (!get(S, reps[j]) && ok_add(S, reps[j])) return;   // not maximal
        leaves++;
        if (!is_canonical()) return;
        int d = 0; for (int j = 0; j < nch; j++) d += (2 * chosen[j] == n) ? 1 : 2;
        printf("%d %d", n, d); for (int j = 0; j < nch; j++) printf(" %d", chosen[j]); printf("\n");
        printed++;
        return;
    }
    int x = reps[i];
    if (i < splitD) {
        int want = (job >> i) & 1;
        if (want) {
            if (!ok_add(S, x)) return;
            bs T = *S; set1(&T, x); set1(&T, (n - x) % n);
            chosen[nch++] = x; rec(i + 1, &T); nch--;
        } else rec(i + 1, S);
        return;
    }
    if (ok_add(S, x)) {
        bs T = *S; set1(&T, x); set1(&T, (n - x) % n);
        chosen[nch++] = x; rec(i + 1, &T); nch--;
    }
    rec(i + 1, S);
}
static int gcd(int a, int b) { while (b) { int t = a % b; a = b; b = t; } return a; }
int main(int argc, char **argv) {
    int lo = atoi(argv[1]), hi = atoi(argv[2]);
    if (argc > 4) { splitD = atoi(argv[3]); job = atoi(argv[4]); }
    for (n = lo; n <= hi; n++) {
        if (n > 256) break;
        half = n / 2; nreps = 0; for (int x = 1; x <= half; x++) reps[nreps++] = x;
        nunits = 0; for (int u = 1; u < n; u++) if (gcd(u, n) == 1) units[nunits++] = u;
        leaves = printed = 0; nch = 0;
        memset(&FULL, 0, sizeof FULL); for (int i = 0; i < n; i++) set1(&FULL, i);
        bs S; memset(&S, 0, sizeof S);
        rec(0, &S);
        fflush(stdout);
        fprintf(stderr, "# n=%d maximal=%lld leaves=%lld\n", n, printed, leaves);
    }
    return 0;
}
