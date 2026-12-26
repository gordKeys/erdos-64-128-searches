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
| SHA256SUMS | checksums of every file |

Check witnesses: `python3 e128/verify_witnesses_np.py <unzipped file>`, `python3 e128/verify_bicirc.py e128/data/bicirculant_witnesses_n6_76.txt.gz`.
Build: `clang -O3 -o X X.c` for each .c file.
