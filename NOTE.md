# Structured computer searches for Erdős Problems #64 and #128

*Gordon Laar, December 2026.*

**Summary.** We report exhaustive searches over three families of symmetric graphs, and tests of high-girth cubic graphs. None of them contains a counterexample to either problem.

- **Erdős #64** (Erdős–Gyárfás): every cubic vertex-transitive graph on at most 1280 vertices contains a cycle of length 2^k for some k ≥ 2. The same holds for 345 further cubic graphs, mostly arc-transitive and mostly on 1286–2048 vertices, that are included in the census data file, and for every cubic graph with a cyclic automorphism with two vertex orbits in the ranges searched. Exactly 100 census graphs avoid lengths 4, 8 and 16, and all of them contain a 32-cycle. The smallest known cubic graphs of each girth from 5 to 20 (36 graphs) all contain a cycle of length 8, 16 or 32. Among 15,641 randomly generated cubic Cayley graphs of PSL(2,p), p ≤ 73, 17 avoid every length up to 32, and each of these contains a 64-cycle. Taking one Cayley graph Cay(PSL(2,p), {a, b, b⁻¹}) with a² = b³ = 1 for each value of ±tr(ab), for every prime p ≤ 400 (6,688 graphs on up to 31 million vertices), every graph contains a cycle of length 16, 32, 64 or 128. Exactly one, on 27,219,780 vertices, has no cycle of length 4, 8, 16, 32 or 64.
- **Erdős #128** (Erdős–Rousseau): for every maximal triangle-free circulant on n ≤ 140 vertices (4,754,993 graphs), and every maximal triangle-free bi-circulant on n ≤ 76 vertices (403,386 graphs), there is a set of ⌊n/2⌋ vertices spanning at most n²/50 edges. Every such set is recorded and was re-checked by an independent program.

These are finite, structured results. They do not resolve either problem.

---

## 1. Erdős Problem #64

**Problem.** Does every finite graph with minimum degree at least 3 contain a cycle of length 2^k for some k ≥ 2? (Prize $1000.)

**Known.** The answer is yes when the minimum degree exceeds an absolute constant (Liu–Montgomery). Reported lower bounds on counterexamples, all listed at erdosproblems.com/64:

- every graph on at most 40 vertices, every bipartite graph on at most 66 and every cubic graph on at most 48 satisfies the conjecture (Ducoffe–Dumitru, arXiv:2609.28594, Sep 2026, improving on Markström's bound of 30 for cubic graphs);
- a cubic bipartite counterexample needs at least 64 vertices (forum, Aug 2026, extending arXiv:2608.02675).

A minimal counterexample has more than 2/3 of its vertices of degree 3 (Ducoffe–Dumitru). Cubic graphs are therefore the natural place to look.

### 1.1 Method

**Lemma 1.** Let Γ ≤ Aut(G), and let O₁, …, O_r be its vertex orbits with representatives v₁, …, v_r. Then G has a cycle of length L if and only if some cycle of length L passes through some v_i.

*Proof.* Any cycle contains a vertex of some orbit O_i, and a suitable element of Γ maps that vertex to v_i, carrying the cycle to one through v_i. ∎

For each L in {4, 8, 16, …} up to |V(G)|, we run a depth-first search for a simple path of length L−1 from each v_i that returns to v_i. Branches are pruned by breadth-first distance to v_i. The search is exhaustive for L ≤ 16 and uses a step budget for L ≥ 32. A graph is reported only when the first L found is known exactly: no search ran out of budget before finding a cycle.

For §1.4 we also use an exact test for L ≤ 32 that needs no budget. A cycle of length L = 2h through r is exactly a pair of simple paths of length h from r with the same end and disjoint interiors. A cubic graph has at most 3·2^(h−1) such paths (98,304 for h = 16), so all of them can be listed and matched. The same idea with path lengths ⌈t/2⌉ and ⌊t/2⌋ finds every cycle length t through r. This test reproduces every result of §1.3 for the 100 census near misses and the 345 further graphs, and agrees with a brute-force search on 97 test cases, including graphs built to have no 32-cycle.

**Validation.** On all 330 cyclic-lift graphs with m ≤ 14 (at most 28 vertices) and all 52 census graphs of girth at least 5 with at most 40 vertices, the result agrees with an enumeration of all cycles of length at most the relevant bound using networkx `simple_cycles`. That enumeration covers cycles through every vertex, which also checks Lemma 1 in practice. For census graphs it also reproduces the girth recorded in the census.

### 1.2 Cubic graphs with a cyclic automorphism with two orbits

Write the vertices as a_i, b_i for i ∈ Z_m. There are two families.

- **I-graphs I(m, j, k):** a_i ~ a_{i±j}, b_i ~ b_{i±k}, a_i ~ b_i, with 1 ≤ j ≤ k < m/2. These include all generalized Petersen graphs GP(m, k) = I(m, 1, k).
- **Cyclic Haar graphs H(m; 0, s, t):** a_i ~ b_i, b_{i+s}, b_{i+t}, with 0 < s < t < m. These are bipartite.

Only simple cubic graphs were kept.

| family | range | graphs | no C₄ | no C₄, C₈ | no C₄, C₈, C₁₆ |
|---|---|---|---|---|---|
| I-graphs | 5 ≤ m ≤ 570 | 7,716,278 | 7,615,318 | 0 | 0 |
| cyclic Haar | 3 ≤ m ≤ 380 | 9,073,260 | 8,912,202 | 8,319,516 | 0 |

This is not surprising. The two rotations commute, which produces short closed walks. In I(m, j, k), for example, a₀ a_j b_j b_{j+k} a_{j+k} a_k b_k b₀ is an 8-cycle whenever these eight vertices are distinct. The computation covers the remaining cases.

### 1.3 The census of cubic vertex-transitive graphs

The census of Potočnik, Spiga and Verret lists all 111,360 cubic vertex-transitive graphs on at most 1280 vertices. We used the version on Zenodo (record 6576526, file `main_Graph.txt`, 2,384,949,111 bytes), taking adjacency lists from its Magma field.

By Lemma 1 with Γ = Aut(G), one representative vertex suffices. Graphs of girth 4 contain a 4-cycle by the census's girth field; all others were run through the search.

| girth | graphs | first 2^k-cycle at 4 | at 8 | at 16 | at 32 | none |
|---|---|---|---|---|---|---|
| 3 | 160 | 2 | 3 | 102 | 53 | 0 |
| 4 | 5,754 | 5,754 | – | – | – | 0 |
| ≥ 5 | 105,446 | – | 16,621 | 88,778 | 47 | 0 |
| **all** | **111,360** | **5,756** | **16,624** | **88,880** | **100** | **0** |

**Theorem 1.** Every cubic vertex-transitive graph on at most 1280 vertices contains a cycle of length 4, 8, 16 or 32.

The census girth values were re-derived independently for the 52 graphs of girth at least 5 with at most 40 vertices (§1.1). The girth-4 entries rely on the census field.

**Further graphs in the data file.** The file also contains 345 rows with ids above 111,360. They are not part of the published census and have no Magma field; we decoded them from their sparse6 field. Of these, 329 are flagged arc-transitive, and nearly all have 1286 to 2048 vertices (a few have 8 to 30). Each contains a 2^k-cycle: 27 at length 4, 20 at 8, 281 at 16 and 17 at 32. Here a cycle found from vertex 0 is proof that the graph has one, whatever its symmetry. The absence claims for the 17 that first fail at 32 were re-checked over all vertices, as below.

**The near misses.** 100 census graphs (47 of girth at least 5, 53 of girth 3) and 17 of the further graphs have no cycle of length 4, 8 or 16. For each of these 117 graphs, a separate script re-checked two things:

- networkx finds no cycle of length 4, 8 or 16 through any vertex;
- an explicit 32-cycle, found by independent code, is verified edge by edge.

All 117 pass. The girth ≥ 5 near misses have orders 504 (2 graphs), 576, 630, 648, 720 (3), 882, 912, 960, 1008 (6), 1050, 1080 (3), 1092 (4), 1134 (5), 1140, 1152 (7), 1200, 1224 (3), 1248, 1260 (4). The girth-3 near misses start much smaller: the smallest is census id 2027 on 180 vertices. Graph data and ids are in `eg64/census/` and `eg64/census3/`.

**Girth-3 graphs are truncations.** In a cubic graph, two triangles sharing an edge form a 4-cycle. So in a girth-3 graph with no 4-cycle, the triangles are vertex-disjoint; in the vertex-transitive case they cover every vertex. Contracting them gives a cubic graph H, and G is its truncation.

**Lemma 3.** Let G be the truncation of a cubic graph H. The cycles of G other than its triangles are obtained from the cycles of H: a cycle of length t in H gives cycles of every length from 2t to 3t, and no others arise. Hence G has a cycle of length 2^k if and only if H has a cycle of some length t with 2t ≤ 2^k ≤ 3t.

*Proof.* A cycle of G enters and leaves each triangle it meets through two of the triangle's three outside edges, so it meets each triangle at most once. Contracting the triangles therefore maps it to a cycle of H of some length t, using t outside edges. Inside each triangle it uses either 1 or 2 edges, chosen independently, so the lengths obtained are exactly 2t, …, 3t. ∎

As a second, structural check, every girth-3 census near miss was contracted and the cycle lengths of H up to 16 were enumerated with networkx. In all 53 cases H is simple with no cycle of length 3, 4 or 6–8, which explains the missing 8- and 16-cycles, and has a cycle of length 11–16, which gives the 32-cycle. For id 2027, H has 60 vertices and girth 9.

Lemma 3 turns the search for a counterexample among truncations into a question about H. H must be simple (a double edge gives a 4-cycle in G) and have no cycle of any length in [3,4], [6,8], [11,16], [22,32], [43,64], …. The only lengths left are 5, 9, 10, 17–21, 33–42, …. It seems very unlikely that a cubic graph can have all its cycle lengths in those gaps.

Among the girth ≥ 5 near misses, census id 78790 (1080 vertices) shows a structure worth noting. Its 5-cycles are 216 pairwise disjoint pentagons covering all vertices. Contracting each pentagon gives a 5-regular graph of girth 7 on 216 vertices. So G is obtained from that graph by replacing each vertex with a pentagon, and its only cycles of length at most 16 are those pentagons.

In general, replacing each vertex of a d-regular graph of large girth g by a d-cycle gives a cubic graph whose only short cycles are the d-cycles. But a cycle through t of the gadgets uses t edges between gadgets and a path of length between 1 and d−1 inside each one, so its length lies between 2t and dt. This flexibility is what makes powers of 2 hard to avoid.

### 1.4 High-girth cubic graphs

A cubic graph of girth g has no cycle shorter than g, so for g ≥ 9 it has no 4- or 8-cycle, and for g ≥ 17 no 16-cycle either. High-girth graphs are therefore the natural place for the first power-of-2 cycle to be long. We tested two sources of them with the exact test of §1.1.

**Record graphs.** House of Graphs lists the smallest known cubic graph of each girth g ≤ 20: the cages for g ≤ 12 (18 graphs for g = 9, 3 for g = 10, 2 listed for g = 18) and the record graphs for 13 ≤ g ≤ 20, with up to 5376 vertices. We decoded all 36, checked that each is cubic and connected with the stated girth, and ran the test from every vertex, since not all are vertex-transitive.

| girth | 5–8 | 9–16 | 17–20 |
|---|---|---|---|
| graphs | 4 | 27 | 5 |
| first 2^k-cycle | 8 | 16 | 32 |

**Theorem 4.** Each of the 36 smallest known cubic graphs of girth 5 to 20 listed by House of Graphs contains a cycle of length 8, 16 or 32.

Each first length follows from the girth together with an explicit cycle, and every cycle was re-checked edge by edge against the graph decoded from the original file by a separate script.

**Cayley graphs of PSL(2,p).** Many known cubic graphs of large girth are Cayley or coset graphs of groups such as PSL(2,p). For every prime 5 ≤ p ≤ 73 we drew random connection sets of two kinds, {a, b, b⁻¹} with a an involution and b of order at least 3, and three distinct involutions {a, b, c}. We kept the 15,641 sets that generate PSL(2,p). The graphs have 60 to 194,472 vertices and girths up to 23; 7,004 have girth at least 9 and 772 have girth at least 17. This is a random sample, not an enumeration, and isomorphic graphs may repeat. Cayley graphs are vertex-transitive, so by Lemma 1 one vertex suffices.

| first 2^k-cycle | 4 | 8 | 16 | 32 | 64 | none |
|---|---|---|---|---|---|---|
| graphs | 1,400 | 2,691 | 8,114 | 3,419 | 17 | 0 |

All 772 graphs of girth at least 17 contain a 32-cycle. The 17 graphs that first fail at 64, on 14,880 to 194,472 vertices, are the deepest near misses we found. All have girth 3: in each, b has order 3, so the graph is the truncation T(H) of a cubic graph H on a third as many vertices, and H is vertex-transitive. By Lemma 3, T(H) has no cycle of length 4, 8, 16 or 32 exactly when H has no cycle of length 3, 4, 6–8 or 11–16. Here H has girth 17 to 20 in 15 cases. In the other two it has girth 10 and no cycle of length 11–17. Each H has cycles of length between 22 and 32, which by Lemma 3 give a 64-cycle in T(H). We built each 64-cycle explicitly and checked it edge by edge.

A separate networkx script re-checked the 17 graphs. It confirmed the triangle structure and that H is simple and cubic, and it enumerated every cycle of H through one vertex of length at most 16 within the radius-8 ball around that vertex, which contains every such cycle. It also verified the 64-cycles. All 17 pass.

**Theorem 5.** In this sample every graph contains a cycle of length 4, 8, 16, 32 or 64. The 17 graphs with no cycle of length up to 32 are truncations of cubic graphs of girth at least 10, and each contains a 64-cycle.

The pattern matches §1.3. The girth-3 graphs get furthest because Lemma 3 lets a truncation skip whole ranges of cycle lengths, but in every case we found, H has some cycle length outside the gaps (5, 9–10, 17–21, 33–42, …).

### 1.5 Truncations from PSL(2,p): one graph per generating pair

The graphs of §1.4 that got furthest were Cayley graphs G = Cay(Γ, {a, b, b⁻¹}) with a² = b³ = 1, Γ = PSL(2,p). Such a G is the truncation T(H) of the cubic graph H whose vertices are the cosets g⟨b⟩, with g⟨b⟩ adjacent to g bⁱ a ⟨b⟩ for i = 0, 1, 2. Γ permutes the cosets transitively, so H is vertex-transitive, and Lemma 3 reduces G to H, which has a third as many vertices.

**Which graphs.** In PSL(2,p) a generating pair (a, b) with a² = b³ = 1 is determined up to an automorphism of the group by ±tr(ab) (a classical fact; see Macbeath 1969). So for each prime p we took a = [0 1; −1 0] and, for each λ ∈ {0, …, (p−1)/2}, one b of trace 1 with tr(ab) = λ, and kept the pairs that generate PSL(2,p). This covers all such Cayley graphs up to isomorphism, assuming that classification. Independently of it, the results agree with the random sample of §1.4: each of its 782 graphs with b of order 3 has exactly the first power-of-2 cycle that its class predicts.

**Method.** For each H, the exact test of §1.1 finds every cycle length t ≤ 32 through one vertex. By Lemma 3 this gives the first power of 2 with a cycle in T(H), if that power is at most 64. Otherwise a depth-first search looks for a cycle of H with length t in 43..64, which gives a 128-cycle in T(H).

We ran every prime 5 ≤ p ≤ 400: 6,979 classes, of which 6,688 generate PSL(2,p). H has up to 10,428,396 vertices and girth up to 32.

| first 2^k-cycle in T(H) | 16 | 32 | 64 | 128 | none found |
|---|---|---|---|---|---|
| graphs | 140 | 1,267 | 5,280 | 1 | 0 |

**The graph that reaches 128.** For p = 379 and λ = 116, H has 9,073,260 vertices and girth 21, and 21 is its only cycle length up to 32. By Lemma 3, T(H), on 27,219,780 vertices, has no cycle of length 4, 8, 16, 32 or 64. H has a 43-cycle, so T(H) has a 128-cycle.

Here ab has order 21, so H is the skeleton of a regular map whose faces are 21-gons. The other short cycles come from neighbouring faces. A chain of m faces, each sharing an edge with the next and otherwise disjoint, is bounded by a cycle of length m(k − 2) + 2, where k is the face length. For k = 21 this gives 21, 40 and 59. The first two lie in gaps of Lemma 3 (17–21 and 33–42), but 59 lies in 43–64, so such a 59-cycle would by itself give a 128-cycle. (The certificate we checked is a 43-cycle.) These lengths form an arithmetic progression with difference k − 2. The excluded intervals [2ʲ/3, 2ʲ/2] grow, so such a progression must eventually land in one. This suggests that this mechanism alone cannot produce a counterexample.

**Girth 10.** 53 further classes reach 64 even though H has girth 10: every H among them has cycles of length 10 and 18 and none of length 11–16. In 27 of them ab has order 10, giving 10-gon faces and length 18 = 2 · 10 − 2 from two neighbouring faces. In the other 26 the 10-cycles come from a different relation, which we have not identified.

**Independent check.** A separate Python program shares no code with the search. It rebuilds the cosets of H from the printed generators and checks every one of the 6,688 classes:

- a² = 1 and b³ = 1 in PSL(2,p), and the printed cycle of H, given as coset representatives, is a cycle of the stated length t with 2t ≤ K ≤ 3t, where K is the reported first power of 2;
- H has no cycle through the identity coset of a length that would give a smaller power of 2 by Lemma 3.

The second check uses networkx inside the radius-8 ball for lengths up to 16. For the graph that reaches 128 it also needs lengths 17–32, which it finds by matching simple paths of length up to 16 in the radius-16 ball. That path-matching code reproduces the search's full list of cycle lengths 3–32 on 15 test classes. All 6,688 classes pass.

**Theorem 6.** For every prime p ≤ 400, every Cayley graph Cay(PSL(2,p), {a, b, b⁻¹}) with a² = b³ = 1 among the 6,688 classes above contains a cycle of length 16, 32, 64 or 128. Exactly one, for p = 379 and ±tr(ab) = 116, has no cycle of length at most 64 that is a power of 2.

---

## 2. Erdős Problem #128

**Problem.** Let G be a graph on n vertices in which every induced subgraph on at least ⌊n/2⌋ vertices has more than n²/50 edges. Must G contain a triangle? (Prize $250.)

**Known.** The constant 1/50 would be best possible, as blow-ups of C₅ and of the Petersen graph show. Partial results, as listed at erdosproblems.com/128:

- the statement holds with 1/16 in place of 1/50 (Erdős–Faudree–Rousseau–Schelp);
- it holds with 27/1024 (Razborov);
- it holds if G has at most n²/12 edges, or at least n²/5 (Keevash–Sudakov);
- it holds if G has at least (1/5 − c)n² edges (Norin–Yepremyan).

On the computational side, a simulated-annealing search over all triangle-free graphs with n ≤ 26 found no counterexample, and the triangle-free strongly regular graphs were checked (forum, Jul 2026).

### 2.1 Reduction to maximal graphs

Adding vertices to a set never decreases its edge count, so G is a counterexample if and only if every set of exactly k = ⌊n/2⌋ vertices spans more than n²/50 edges, i.e. 50·e(W) > n² for all |W| = k.

**Lemma 2.** If G is a triangle-free counterexample on vertex set V, then so is every triangle-free graph H ⊇ G on V.

*Proof.* e_H(W) ≥ e_G(W) for every W. ∎

So within any family of graphs closed under adding edge orbits, it suffices to check the members that are maximal triangle-free within the family. To rule out a graph, it suffices to exhibit a witness: a set W of k vertices with 50·e(W) ≤ n².

### 2.2 Circulants

Cay(Z_n, S), with S = −S ⊆ Z_n∖{0}, is triangle-free if and only if S is sum-free: no s₁ + s₂ = s₃ with all three in S. We enumerated the symmetric sum-free sets S that are maximal (no pair {x, −x} can be added), one per class under S ↦ uS with u a unit; multiplying by a unit is an isomorphism.

For each graph, a tabu local search over k-sets swaps out the vertex with the most neighbours in W and swaps in the outside vertex with the fewest. It stops at the first W with 50·e(W) ≤ n². For n ≤ 100, a mixed-integer program (HiGHS) was used as a fallback; it was needed for 12 graphs under the first, weaker search and for none under the final one.

| n | maximal triangle-free circulants (up to multipliers) | ruled out by witness |
|---|---|---|
| 5–100 | 103,636 | 103,636 |
| 101–128 | 1,384,834 | 1,384,834 |
| 129–140 | 3,266,523 | 3,266,523 |
| total | 4,754,993 | 4,754,993 |

Per-n counts are in `counts_circulants.csv`; the largest single value is 717,505 at n = 140.

**Theorem 2.** No triangle-free circulant on at most 140 vertices is a counterexample to #128.

For n ≤ 100 the witnesses from the stronger search reach exactly n²/50 only when 10 | n. These include the C₅ blow-ups (S = {±1, ±4, ±6, ±9, …}) and a few other sets at n = 60, 80 and 100. Otherwise the best witness found is 0.01988·n² (n = 90). These are upper bounds on min e(W), not exact minima. For n > 100 the search stops at the threshold, so its values carry no information about how close any graph came.

### 2.3 Bi-circulants

A bi-circulant on n = 2m vertices has vertices a_i, b_i (i ∈ Z_m) and edges

- a_i ~ a_{i+r} for r ∈ R,
- b_i ~ b_{i+t} for t ∈ T,
- a_i ~ b_{i+s} for s ∈ S,

with R = −R and T = −T. It is triangle-free if and only if R and T are sum-free and (S − S)∖{0} is disjoint from R ∪ T.

We enumerated the triples that are maximal: no pair can be added to R or T, and no element to S. Two symmetries reduce the work:

- S ↦ uS + c, together with (R, T) ↦ (uR, uT), for u a unit;
- (R, T, S) ≅ (T, R, S), via a_i ↦ b_{−i}, b_i ↦ a_{−i}.

So S ranges over one representative per class (we take the representative containing 0 with the smallest bitmask), and R ≤ T in a fixed order.

**Validation of completeness.** For m = 3, …, 10, a separate brute-force program does the following:

1. enumerates every (R, T, S);
2. tests for triangles in the actual graph, and tests maximality by trying every possible added orbit;
3. compares isomorphism classes with networkx, independently of the symmetries above.

The maximal graphs found agree exactly with the program's output: 1, 3, 3, 2, 3, 7, 4 and 17 isomorphism classes for m = 3, …, 10, none missing and none extra.

**Theorem 3.** No triangle-free bi-circulant on at most 76 vertices is a counterexample to #128.

All 403,386 maximal triangle-free bi-circulants with 3 ≤ m ≤ 38 are ruled out by witnesses; per-m counts are in `counts_bicirculants.csv`. Bi-circulants contain all circulants of even order, since Z_m has index 2 in Z_2m. They also contain graphs with two vertex orbits that no circulant search reaches.

### 2.4 Independent checking

Every witness in §2.2 and §2.3 was re-checked by a Python program that shares no code with the search. It rebuilds the graph from (S) or (R, T, S), confirms it is triangle-free, confirms |W| = ⌊n/2⌋, and recounts e(W). All 4,754,993 + 403,386 witnesses pass. The checker rejects deliberately corrupted witnesses: a missing vertex, a dense W, and an S containing a triangle.

The checker establishes that each listed graph is ruled out. That the lists are complete rests on the enumerators, validated as described:

- the C circulant enumerator reproduces an independent Python enumerator's output exactly for every n ≤ 100;
- the parallel split reproduces the unsplit output (checked at n = 60 and 98);
- the bi-circulant enumerator matches brute force for m ≤ 10.

---

## 3. Reproducing

All code, input lists and witnesses are in the accompanying repository; `MANIFEST.md` lists every file and how to re-check the witnesses. Running times on an Apple M4 (10 cores):

| step | time |
|---|---|
| #64 cyclic lifts | under a minute |
| #64 census check (after a 2.4 GB download) | about 20 s |
| #64 record graphs (5.4 MB download), all vertices | under a second |
| #64 PSL(2,p) sample, p ≤ 73 | about 30 s |
| #64 PSL(2,p) truncations, one per class, p ≤ 400 | about 33 min |
| independent check of those 6,688 classes | about 20 s |
| #128 circulants, n ≤ 128 | about 15 min |
| #128 circulants, 129 ≤ n ≤ 140 | about 30 min |
| #128 bi-circulants | about 50 min |

Extending further is possible but costly here:

- circulant enumeration time grows about 19% per step in n (n = 150 would take a further 5–6 hours);
- bi-circulant time grows about 2.3× per step in m (n = 80 would take about 5 hours).

## AI disclosure

The search programs, validation scripts and this draft were written with Claude (Anthropic) under the author's direction. All numbers above come from the runs and were re-derived from their logs.

## References

- Erdős Problems #64 and #128, T. F. Bloom, https://www.erdosproblems.com/64 and https://www.erdosproblems.com/128, with forum threads (accessed 25–31 Dec 2026). The prior results cited above are as listed there.
- P. Potočnik, P. Spiga, G. Verret, *Cubic vertex-transitive graphs on up to 1280 vertices*, J. Symbolic Comput. 50 (2013) 465–477; data: Zenodo record 6576526.
- R. Liu, R. Montgomery ([LiMo20]), as cited at erdosproblems.com/64.
- G. Ducoffe, B. Dumitru, *Towards a more structured search for Erdős–Gyárfás counter-examples*, arXiv:2609.28594 (2026).
- A. M. Macbeath, *Generators of the linear fractional groups*, in Number Theory (Proc. Sympos. Pure Math. XII), Amer. Math. Soc., 1969, 14–32.
- House of Graphs, *Cages*, https://houseofgraphs.org/meta-directory/cages (record cubic graphs of girth 5–20, accessed 30 Dec 2026).
- A. Razborov, as cited at erdosproblems.com/128 ([Ra22]).
