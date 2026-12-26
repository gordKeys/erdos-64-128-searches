# Structured computer searches for Erdős Problems #64 and #128

[![DOI](https://zenodo.org/badge/DOI/10.5281/zenodo.25667931.svg)](https://doi.org/10.5281/zenodo.25667931)

Gordon Laar, December 2026. The write-up is [NOTE.pdf](NOTE.pdf) ([NOTE.md](NOTE.md) is the same text).

Exhaustive searches over families of symmetric graphs found **no counterexample** to either problem. These are finite results; neither problem is resolved.

## Erdős Problem #64 (Erdős–Gyárfás, $1000)

*Does every graph with minimum degree ≥ 3 contain a cycle of length 2^k for some k ≥ 2?*

- **The census:** every one of the 111,360 cubic vertex-transitive graphs on ≤ 1280 vertices (Potočnik–Spiga–Verret census) contains a cycle of length 4, 8, 16 or 32.
- **Beyond the census:** so do 345 further cubic graphs, mostly arc-transitive, on up to 2048 vertices, which are included in the census data file.
- **Cyclic lifts:** so does every cubic I-graph (m ≤ 570) and cyclic Haar graph (m ≤ 380): 16.8 million graphs in all.
- **Near misses:** 100 census graphs avoid lengths 4, 8 and 16 but contain a 32-cycle. The girth-3 ones are explained by a short lemma on truncations (NOTE, Lemma 3).

## Erdős Problem #128 (Erdős–Rousseau, $250)

*If every induced subgraph on ≥ ⌊n/2⌋ vertices has more than n²/50 edges, must the graph contain a triangle?*

- **Circulants:** each of the 4,754,993 maximal triangle-free circulants with n ≤ 140 has a set of ⌊n/2⌋ vertices spanning ≤ n²/50 edges.
- **Bi-circulants:** the same holds for all 403,386 maximal triangle-free bi-circulants with n ≤ 76.
- **Witnesses:** every one of these sets is included and was re-checked by an independent program.

## Contents and checking

[MANIFEST.md](MANIFEST.md) lists every file. Code is in `eg64/` and `e128/`, data is in `e128/data/` and `eg64/census*/`, and `SHA256SUMS` covers everything.

Re-check the #128 witnesses (Python 3 with numpy):

```
python3 e128/verify_bicirc.py e128/data/bicirculant_witnesses_n6_76.txt.gz
gunzip -k e128/data/circulant_witnesses_n5_100.txt.gz && python3 e128/verify_witnesses_np.py e128/data/circulant_witnesses_n5_100.txt
cat e128/data/circulant_witnesses_n129_140.txt.gz.part_* > circulant_witnesses_n129_140.txt.gz   # rejoin the split file
```

Compile any search program with `clang -O3 -o X X.c`.

`WORKING_NOTES.md` is the original lab notebook. Its file paths refer to the working folder, not this repository.

## License

- Code (`*.c`, `*.py`, `*.sh`): MIT, see [LICENSE](LICENSE).
- Write-up, data and documentation (`NOTE.*`, `*.csv`, `*.txt`, `*.gz`, the other `*.md` files): CC BY 4.0, see [LICENSE-CC-BY-4.0.md](LICENSE-CC-BY-4.0.md).

## Citation

Gordon Laar, *Structured computer searches for Erdős Problems #64 and #128* (2026), Zenodo, https://doi.org/10.5281/zenodo.25667931. The concept DOI always points to the newest version; v1.0 is 10.5281/zenodo.25667932. See also [CITATION.cff](CITATION.cff).
