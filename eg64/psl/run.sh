#!/bin/zsh
# One job per prime: random generating sets of PSL(2,p), every Cayley graph through the exact test.
# Usage: psl/run.sh   (from eg64/). Outputs psl/res_p<p>.txt (per-graph result), psl/gens_p<p>.txt (generators, girth).
cd "${0:A:h}/.."
job() { p=$1; t=$2; ./psl_cayley $p $t $p 0 2> psl/gens_p$p.txt | ./mitm_cycles > psl/res_p$p.txt 2> psl/sum_p$p.txt; }
typeset -fx job 2>/dev/null
for pt in 5:2000 7:2000 11:2000 13:2000 17:2000 19:2000 23:2000 29:1000 31:1000 37:600 41:600 43:600 47:400 53:400 59:300 61:300 67:200 71:200 73:200; do
  echo ${pt%%:*} ${pt##*:}
done | xargs -P 8 -n 2 zsh -c './psl_cayley $0 $1 $0 0 2> psl/gens_p$0.txt | ./mitm_cycles > psl/res_p$0.txt 2> psl/sum_p$0.txt'
