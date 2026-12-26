# Erdős prize problems: what a finite computation can still do (Dec 2026)

Status checked against erdosproblems.com, its forum threads and OEIS on 2026-12-25.

| # | Prize | State of the art found | Worth computing here? |
|---|---|---|---|
| 647 | £25 | No solution in (24, 10^22] (Veljjanoski, GPU, uncertified, Sep 2026; OEIS A087280). Exact sieve to 10^12 (Idén); Lean kernel-checked to 10^13. | No. Reaching 10^22 took about 20 h on an RTX 3090; this Mac has no CUDA GPU. |
| 64 | $1000 | Cubic counterexample needs ≥ 30 vertices (Markström); cubic bipartite ≥ 64 (forum, Aug 2026); general cubic searched to 34; true for min degree ≥ some constant (Liu–Montgomery). Three partial or full proof claims on the forum. | Done here: cyclic lifts and the full cubic vertex-transitive census to 1280 vertices, plus 345 graphs to 2048 (below). |
| 128 | $250 | Razborov: true with 27/1024; claim of 0.0262 (Aug 2026); simulated annealing found nothing for n ≤ 26; true if e ≤ n²/12 or e ≥ (1/5−c)n². | Done here: all 4,754,993 maximal triangle-free circulants with n ≤ 140, and all 403,386 maximal bi-circulants with n ≤ 76 (below). |
| 114 | $250 | Tao proved it for all large n; arXiv:2611.12830 claims all n. | No. |
| 1052 | $10 + 10¢ | Five known. A 6th not divisible by 3 must exceed 10^440 (Frei). | No (hard and huge). |
| 470 | $10 | No odd weird number below 10^21 (Fang); needs ≥ 6 prime factors. | No. |

## #64: cubic graphs with a cyclic symmetry (`eg64/`)

`cyclic_lifts.c` enumerates every simple cubic graph with a Z_m automorphism that has two vertex orbits. It covers:

- I-graphs I(m,j,k), which include all generalized Petersen graphs.
- Cyclic Haar graphs H(m; 0,s,t).

Every cycle can be rotated through a_0 or b_0. So the program tests cycles of length 4, 8 and 16 exhaustively from those two vertices, and lengths 32, 64, … with a step budget. It agrees with networkx `simple_cycles` on all 330 graphs with m ≤ 14.

| family | range | graphs | no C4 | no C4, C8 | no C4, C8, C16 |
|---|---|---|---|---|---|
| I-graphs | m ≤ 570 | 7,716,278 | 7,615,318 | **0** | 0 |
| cyclic Haar | m ≤ 380 | 9,073,260 | 8,912,202 | 8,319,516 | **0** |

There is no counterexample, and none was expected. Commuting rotations force short "commutator" cycles. In I(m,j,k), a₀ a_j b_j b_{j+k} a_{j+k} a_k b_k b₀ is always an 8-cycle. Any counterexample with this kind of abelian symmetry would need many orbits, so non-abelian structure is the better place to look.

### #64: census of all cubic vertex-transitive graphs on ≤ 1280 vertices (`eg64/census/`)

The source is the Potočnik–Spiga–Verret census: `main_Graph.txt` from [Zenodo record 6576526](https://zenodo.org/record/6576526), 111,360 graphs. It was streamed through a filter on 2026-12-26 that kept only girth ≥ 5. That left 105,446 graphs.

- **Girth 3 (checked later the same day):** the first filter dropped girth 3, but a triangle is not a 2^k-cycle, so those graphs needed checking too. The file was downloaded again (resumable, after the first re-stream broke at row 69,946). All 160 girth-3 census graphs have a 2^k-cycle: 2 at length 4, 3 at 8, 102 at 16, 53 at 32 (`eg64/census3/`). The 53 were re-checked over all vertices with networkx. They also passed a structural check: each is the truncation of a cubic graph H whose cycle lengths explain the result (Lemma 3 in `writeup/NOTE.md`). Girth-4 graphs contain a C4. **So every one of the 111,360 census graphs has a 2^k-cycle.**
- The 345 extra rows (ids above 111,360, 329 flagged arc-transitive, mostly 1286–2048 vertices) were decoded from sparse6 and checked as well. All have a 2^k-cycle (27 at 4, 20 at 8, 281 at 16, 17 at 32), and the 17 were re-checked over all vertices.
- `vt_cycles.c` searches for a cycle of each length 2^k ≤ n through vertex 0, which is enough for vertex-transitive graphs. Lengths ≤ 16 are exhaustive; longer lengths use a step budget, and none ran out of budget.
- On all 52 graphs with n ≤ 40 it agrees with networkx (cycles through every vertex, plus the census girth values).

| first cycle length 2^k found | graphs |
|---|---|
| 8 | 16,621 |
| 16 | 88,778 |
| 32 | **47** |
| none (counterexample) | **0** |

The 47 graphs with no C4, C8 or C16 (`census/near_miss_*.txt`) were re-checked by `verify_near_miss.py`:

- networkx `simple_cycles(length_bound=16)` over the whole graph confirms there is no 4-, 8- or 16-cycle.
- An explicit 32-cycle, found by separate code, is verified edge by edge.

All 47 pass. Orders run from 504 to 1260; the smallest are ids 16196 and 16221 (n = 504).

One structure stands out. Graph id 78790 (n = 1080) is a 5-regular girth-7 graph on 216 vertices with every vertex replaced by a pentagon. Its only cycles of length ≤ 16 are its 216 disjoint pentagons, yet it still has a 32-cycle. "Replace vertices of a large-girth regular graph by short cycles" is the natural direction to push if one wanted to hunt further. The difficulty is that cycles through t pentagons can have any length from about 2t to 5t, so lengths 2^k are hard to avoid.

## #128: maximal triangle-free circulants (`e128/`)

If G is a triangle-free counterexample, so is any triangle-free supergraph on the same vertices. So among circulants Cay(Z_n, S), only S that are maximal symmetric sum-free sets need checking.

- `enum_circ.py` lists them up to multiplier equivalence.
- `evaluate.py` looks for a set T of ⌊n/2⌋ vertices with e(T) ≤ n²/50. It uses a spectral bound, a tabu swap local search, and an exact HiGHS MILP as fallback.
- `verify_witnesses.py` re-checks every witness independently in pure Python: triangle-free, |T| = ⌊n/2⌋, and e(T) ≤ n²/50.

**Result:** all **103,636** maximal triangle-free circulants with 5 ≤ n ≤ 100 are ruled out, each by an explicit, independently verified witness T. Twelve needed the MILP and then a stronger search to find a witness (`eval_hard12.txt`). No graph exceeded 1/50.

The best witnesses found reach exactly 1/50, and only at n ≡ 0 (mod 10). Those graphs are C5 blow-ups ({±1, ±4, …}) plus a few other representations at n = 60, 80, 100. The best below that was 0.01988 (n = 90). These ratios are upper bounds from the witnesses, not exact minima.

### Extension to n ≤ 140 (2026-12-26)

The Python steps were ported to C so the search could go past n = 100:

- `enum_circ.c` replaces the enumerator, using a bitset rotation for the sum-free test and orderly generation (keep S only if it is the smallest set in its multiplier class).
  - Its output is identical to `enum_circ.py` for every n ≤ 100.
  - With the optional tree split (`enum_circ_split nmin nmax D job`), the 2^D sub-jobs together reproduce the unsplit output; checked at n = 60 and 98.
- `evaluate_fast.c` replaces the first pass. It is a tabu swap search that stops at the first T with 50·e(T) ≤ n².
  - It rules out all 103,636 graphs with n ≤ 100 (including the twelve that needed the MILP before) in 1.4 s.
- `verify_witnesses_np.py` is an independent numpy re-check of every witness. It agrees with `verify_witnesses.py` on n ≤ 100 and rejects deliberately broken witnesses (missing vertex, dense T, S with a triangle).

| n | maximal triangle-free circulants | ruled out by verified witness | needed MILP |
|---|---|---|---|
| 5–100 | 103,636 | 103,636 | 0 (12 with the old search) |
| 101–128 | 1,384,834 | 1,384,834 | 0 |
| 129–140 | 3,266,523 | 3,266,523 | 0 |
| **total** | **4,754,993** | **4,754,993** | |

**No maximal triangle-free circulant on n ≤ 140 vertices is a counterexample to #128.** The fast search stops at the threshold, so its ratios for n > 100 are upper bounds that mostly sit at ⌊n²/50⌋/n². They say nothing about how close any graph came.

### Bi-circulants, n = 2m ≤ 76 (2026-12-26)

A bi-circulant has vertices a_i and b_i for i in Z_m. Its edges are:

- a_i ~ a_{i+r} for r ∈ R,
- b_i ~ b_{i+t} for t ∈ T,
- a_i ~ b_{i+s} for s ∈ S,

with R and T symmetric. It is triangle-free exactly when R and T are sum-free and (S−S)∖{0} avoids R ∪ T. As before, only maximal triples need checking: no symmetric pair can be added to R or T, and no element to S.

- `bicirc.c` enumerates S up to S → uS + c, uses (R,T,S) ≅ (T,R,S) to restrict to R ≤ T, and runs the same tabu search on each graph.
  - `brute_bicirc.py` tries every (R, T, S) for m = 3–10 and tests triangles and maximality on the actual graphs.
  - It compares isomorphism classes with networkx, not with the symmetry shortcuts above. Every maximal graph is matched by a `bicirc.c` output, and there are no extras: 1, 3, 3, 2, 3, 7, 4 and 17 classes for m = 3–10.
- `verify_bicirc.py` independently re-checks each witness: triangle-free graph, |W| = m, and 50·e(W) ≤ n². It rejects a deliberately broken witness.

**Result:** all **403,386** maximal triangle-free bi-circulants with 6 ≤ n ≤ 76 are ruled out by verified witnesses, and none needed the MILP. The largest counts are 133,036 graphs at n = 76 and 95,590 at n = 72. Witnesses are in `e128/big/bicirc_witnesses_m3_38.txt.gz`.

Bi-circulants contain every even-order circulant (Z_m has index 2 in Z_2m). They also include graphs with two vertex orbits, which the circulant search cannot reach, but only for even n. The run took 47 minutes on 10 cores. Time grows about 2.3× per step in m, so n = 80 would take about 5 more hours here.

Enumeration time grows about 19% per step in n: n = 129–140 took 28 minutes on 9 cores, using 64 sub-jobs per n. Going to n = 150 would take roughly 5–6 more hours here. Outputs are gzipped in `e128/big/`: all_*.txt.gz holds the graphs and fast_*.txt.gz the witnesses.

## Reproduce

```
cd eg64 && clang -O3 -o cyclic_lifts cyclic_lifts.c && ./cyclic_lifts H 3 380 && ./cyclic_lifts I 5 570
cd e128 && python3 enum_circ.py 41 100 > circ_41_100.txt && ITERS=4 ./run_parallel.sh circ_41_100.txt 41_100 1 && python3 verify_witnesses.py eval_41_100.txt
cd e128 && clang -O3 -o enum_circ enum_circ.c && clang -O3 -o evaluate_fast evaluate_fast.c
./enum_circ 101 128 > all_101_128.txt && ./evaluate_fast 4 20 1 < all_101_128.txt > fast_101_128.txt && python3 verify_witnesses_np.py fast_101_128.txt
for j in $(seq 0 63); do ./enum_circ 140 140 6 $j; done > all_140.txt   # one n split into 64 sub-jobs (run them in parallel)
```

Sources: [erdosproblems.com](https://www.erdosproblems.com), [teorth/erdosproblems](https://github.com/teorth/erdosproblems), [veljjanoski/erdos647](https://github.com/veljjanoski/erdos647), [OEIS A087280](https://oeis.org/A087280), [OEIS A002827](https://oeis.org/A002827), [arXiv:2608.17880](https://arxiv.org/abs/2608.17880).
