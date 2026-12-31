# Files

| path | contents |
|---|---|
| NOTE.md, NOTE.pdf | the write-up (PDF built from NOTE.md by writeup/build_pdf.sh in the project folder) |
| README.md | overview, how to check, license |
| WORKING_NOTES.md | working notes from the original project folder (its paths refer to that folder, not this one) |
| LICENSE, LICENSE-CC-BY-4.0.md, CITATION.cff, .zenodo.json | MIT for code; CC BY 4.0 for write-up and data; how to cite; Zenodo record metadata |
| counts_circulants.csv, counts_bicirculants.csv | number of maximal triangle-free graphs per n (all ruled out) |
| eg64/cyclic_lifts.c, eg64/vt_cycles.c | #64 searches (cyclic two-orbit lifts; census, one start vertex) |
| eg64/validate.py, eg64/validate_vt.py | networkx cross-checks on small graphs |
| eg64/cyclic_lifts_summary.txt | per-range totals of the cyclic-lift search |
| eg64/census/census_results.txt.gz | per census graph (girth ≥ 5): id n girth bipartite first-2^k-cycle-length |
| eg64/census/near_miss_*.txt, eg64/verify_near_miss.py | the 47 girth ≥ 5 census graphs with no C4, C8, C16: adjacency lists, ids, independent re-check |
| eg64/census3/girth3_* | the 160 girth-3 census graphs: adjacency lists, results, the 53 near misses, all-vertex and truncation (Lemma 3) re-checks |
| eg64/census3/extras_* | the 345 rows beyond the census: graphs (decoded from sparse6), results, the 17 near misses and their re-check |
| eg64/census3/filter3.py, eg64/census3/extras.py, eg64/verify_truncation.py | the extraction scripts and the truncation check |
| e128/enum_circ.py, e128/enum_circ.c | maximal triangle-free circulant enumerators (Python reference, C) |
| e128/evaluate.py, e128/evaluate_fast.c, e128/run_parallel.sh | witness search (Python with MILP fallback; C) |
| e128/bicirc.c, e128/brute_bicirc.py | bi-circulant enumerator with witness search; brute-force completeness check |
| e128/verify_witnesses.py, e128/verify_witnesses_np.py, e128/verify_bicirc.py | independent witness checkers |
| e128/data/circulants_*.txt.gz | graph lists, one per line: n d s1 s2 ... (S = ±{s_i}) |
| e128/data/circulant_witnesses_*.txt.gz | n=.. d=.. S=[..] ... ruled_out T=[..] |
| e128/data/circulant_witnesses_n129_140.txt.gz.part_* | one file split for GitHub: `cat ...part_* > circulant_witnesses_n129_140.txt.gz` |
| e128/data/bicirculant_witnesses_n6_76.txt.gz | m R T S e(W) W_a W_b status (hex bitmasks) |
| eg64/mitm_cycles.c, eg64/verify_mitm.py | exact meet-in-the-middle test for 4-, 8-, 16-, 32-cycles (one vertex or every vertex); brute-force cross-check |
| eg64/psl_cayley.c, eg64/psl/run.sh | random cubic Cayley graphs of PSL(2,p), piped into the exact test |
| eg64/psl/results.txt.gz, generators.txt.gz, summary.txt | per graph: first 2^k-cycle length and the cycle; the connection set and girth; totals per p |
| eg64/psl/survivors_* | the 17 graphs with no cycle of length ≤ 32: ids, adjacency lists, Lemma 3 analysis with the 64-cycles (eg64/trunc_cycles.c), independent re-check (eg64/verify_psl_survivors.py) |
| eg64/cages/fetch.sh, decode_cages.py, verify_cages.py, cages_results.txt, raw_SHA256SUMS | House of Graphs record cubic graphs (girth 5–20, not redistributed): download, decode and check, results with cycles, checksums of the files used |
| eg64/psl23.c, eg64/h23/run.sh | v1.2: H built directly from PSL(2,p), one generating pair (a, b) with a² = b³ = 1 per value of ±tr(ab), every prime p ≤ 400 |
| eg64/h23/h_p*.txt, eg64/h23/summary.txt | per class: H's order and girth, its cycle lengths ≤ 32, the first power of 2 in T(H), a certifying cycle of H (coset representatives), generators; totals (eg64/analyze_h23.py) |
| eg64/verify_psl23.py, eg64/h23/verify_all.txt | independent re-check of all 6,688 generating classes, and its output |
| eg64/verify_psl23_classes.py | agreement with the v1.1 random sample (782 graphs with b of order 3) |
| SHA256SUMS | checksums of every file |

Check witnesses: `python3 e128/verify_witnesses_np.py <unzipped file>`, `python3 e128/verify_bicirc.py e128/data/bicirculant_witnesses_n6_76.txt.gz`.
Build: `clang -O3 -o X X.c` for each .c file.
