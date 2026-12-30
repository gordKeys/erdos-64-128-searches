// Erdős #64: random cubic Cayley graphs of PSL(2,p), kept when their girth is high.
//
// Connection sets: type A = {a, b, b^-1} with a an involution and b of order >= 3;
//                  type B = {a, b, c}, three distinct involutions.
// A set is used only if it generates all of PSL(2,p) (checked by BFS reaching p(p^2-1)/2 vertices).
// Cayley graphs are vertex-transitive, so the girth is the shortest cycle through the identity:
// min over non-tree edges uw of the BFS tree of d(u) + d(w) + 1.
//
// Usage: psl_cayley p tries seed mingirth
// stdout: graphs with girth >= mingirth, in the format "id n girth 0 adj" read by mitm_cycles.c,
//         where id = p<p>_<A|B>_<try>; the generators are printed on stderr.
// stderr: girth histogram over all generating sets tried.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct { int a, b, c, d; } M;
static int p, inv_[256], *code2idx, n;
static M *elt;
static unsigned long long rs;
static unsigned rnd(void) { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return (unsigned)(rs >> 11); }

static M canon(M x) {  // representative of {x, -x}: lexicographically smaller tuple
    M y = { (p - x.a) % p, (p - x.b) % p, (p - x.c) % p, (p - x.d) % p };
    int s = x.a != y.a ? x.a < y.a : x.b != y.b ? x.b < y.b : x.c != y.c ? x.c < y.c : x.d <= y.d;
    return s ? x : y;
}
static int code(M x) { return ((x.a * p + x.b) * p + x.c) * p + x.d; }
static M mul(M x, M y) {
    M z = { (x.a * y.a + x.b * y.c) % p, (x.a * y.b + x.b * y.d) % p, (x.c * y.a + x.d * y.c) % p, (x.c * y.b + x.d * y.d) % p };
    return canon(z);
}
static M inverse(M x) { M y = { x.d, (p - x.b) % p, (p - x.c) % p, x.a }; return canon(y); }
static int is_id(M x) { return x.b == 0 && x.c == 0 && x.a == x.d && (x.a == 1 || x.a == p - 1); }
static M rand_sl(int trace0) {  // random element of SL(2,p), with trace 0 if trace0
    for (;;) {
        M x; x.a = rnd() % p; x.b = rnd() % p; x.c = rnd() % p;
        x.d = trace0 ? (p - x.a) % p : (int)(rnd() % p);
        if (trace0) {  // need -a^2 - bc = 1
            if (x.b == 0) continue;
            x.c = (int)((long)(p - 1 + p - (x.a * x.a) % p) % p * inv_[x.b] % p);
        } else {
            if (x.a == 0) continue;  // solve ad - bc = 1 for d
            x.d = (int)((1 + (long)x.b * x.c) % p * inv_[x.a] % p);
            if ((x.a + x.d) % p == 0) continue;  // trace 0 would be an involution
        }
        if ((x.a * x.d - x.b * x.c) % p != 1 % p && ((x.a * x.d - x.b * x.c) % p + p) % p != 1) continue;
        M y = canon(x);
        if (is_id(y)) continue;
        return y;
    }
}
int main(int argc, char **argv) {
    if (argc < 5) { fprintf(stderr, "usage: psl_cayley p tries seed mingirth\n"); return 1; }
    p = atoi(argv[1]); long tries = atol(argv[2]); rs = 0x9E3779B97F4A7C15ULL ^ (unsigned long long)atoll(argv[3]) * 2654435761ULL; int ming = atoi(argv[4]);
    for (int x = 1; x < p; x++) for (int y = 1; y < p; y++) if (x * y % p == 1) inv_[x] = y;
    n = p * (p * p - 1) / 2;
    code2idx = malloc(sizeof(int) * p * p * p * p); memset(code2idx, -1, sizeof(int) * p * p * p * p);
    elt = malloc(sizeof(M) * n); int m = 0;
    for (int a = 0; a < p; a++) for (int b = 0; b < p; b++) for (int c = 0; c < p; c++) for (int d = 0; d < p; d++)
        if (((a * d - b * c) % p + p) % p == 1) { M x = { a, b, c, d }; M y = canon(x); if (code2idx[code(y)] < 0) { code2idx[code(y)] = m; elt[m++] = y; } }
    if (m != n) { fprintf(stderr, "count mismatch %d %d\n", m, n); return 1; }
    int (*adj)[3] = malloc(sizeof(int[3]) * n), *dist = malloc(sizeof(int) * n), *q = malloc(sizeof(int) * n), *par = malloc(sizeof(int) * n);
    long hist[64] = {0}, gen = 0;
    M id = canon((M){ 1, 0, 0, 1 });
    for (long t = 0; t < tries; t++) {
        int type = t & 1; M S[3];
        S[0] = rand_sl(1);
        if (type == 0) { S[1] = rand_sl(0); S[2] = inverse(S[1]); }
        else { S[1] = rand_sl(1); S[2] = rand_sl(1); }
        if (code(S[0]) == code(S[1]) || code(S[0]) == code(S[2]) || code(S[1]) == code(S[2])) continue;
        for (int i = 0; i < n; i++) dist[i] = -1;
        int h = 0, tl = 0, r = code2idx[code(id)]; q[tl++] = r; dist[r] = 0; par[r] = -1;
        int girth = 1 << 30;
        while (h < tl) {
            int u = q[h++];
            for (int e = 0; e < 3; e++) {
                int w = code2idx[code(mul(elt[u], S[e]))]; adj[u][e] = w;
                if (dist[w] < 0) { dist[w] = dist[u] + 1; par[w] = u; q[tl++] = w; }
                else if (w != par[u] && dist[u] + dist[w] + 1 < girth) girth = dist[u] + dist[w] + 1;
            }
        }
        if (tl != n) continue;  // does not generate PSL(2,p)
        gen++; hist[girth < 63 ? girth : 63]++;
        if (girth >= ming) {
            printf("p%d_%c_%ld %d %d 0 ", p, type ? 'B' : 'A', t, n, girth);
            for (int v = 0; v < n; v++) printf("%d,%d,%d%c", adj[v][0], adj[v][1], adj[v][2], v + 1 < n ? ';' : '\n');
            fprintf(stderr, "p%d_%c_%ld girth=%d gens=", p, type ? 'B' : 'A', t, girth);
            for (int e = 0; e < 3; e++) fprintf(stderr, "[%d %d;%d %d]%s", S[e].a, S[e].b, S[e].c, S[e].d, e < 2 ? "," : "\n");
        }
    }
    fprintf(stderr, "p=%d n=%d tries=%ld generating=%ld girth histogram:", p, n, tries, gen);
    for (int g = 0; g < 64; g++) if (hist[g]) fprintf(stderr, " %d:%ld", g, hist[g]);
    fprintf(stderr, "\n");
    return 0;
}
