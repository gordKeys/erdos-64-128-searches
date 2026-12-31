#!/bin/zsh
# Erdős #64, NOTE §1.5: one Cayley graph Cay(PSL(2,p), {a, b, b^-1}) per class ±tr(ab), every prime 5 <= p <= 400.
# Usage (from eg64/): zsh h23/run.sh   — writes h23/h_p<p>.txt (about 33 min on 9 cores).
cd "${0:A:h}/.."
python3 -c "
ps=[p for p in range(5,401) if all(p%d for d in range(2,int(p**.5)+1))]
print('\n'.join(map(str,sorted(ps,reverse=True))))" > h23/primes.txt
xargs -P 9 -I{} sh -c './psl23 {} > h23/h_p{}.txt' < h23/primes.txt
