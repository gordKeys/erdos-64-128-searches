#!/bin/zsh
# usage: run_parallel.sh input.txt tag restarts  -> splits graphs round-robin over 10 workers
in=$1; tag=$2; r=${3:-4}
mkdir -p par_$tag; grep -v '^#' $in | awk -v d=par_$tag '{print > (d "/part" (NR%10) ".txt")}'
for i in {0..9}; do nohup python3 -I evaluate.py par_$tag/part$i.txt $r > par_$tag/eval$i.txt 2> par_$tag/err$i.txt & done
wait
cat par_$tag/eval*.txt > eval_$tag.txt
