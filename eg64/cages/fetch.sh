#!/bin/sh
# Download the House of Graphs record cubic graphs (girth 5-20; 16 graph6 files, 5,424,435 bytes) into raw/.
# The files are not redistributed here; see https://houseofgraphs.org/meta-directory/cages
cd "$(dirname "$0")" && mkdir -p raw && cd raw
for f in cagesk3g05 cagesk3g06 cagesk3g07 cagesk3g08 cagesk3g09 cagesk3g10 cagesk3g11 cagesk3g12 k3_g13_n272 k3_g14_n372 k3_g15_n620 k3_g16_n702 k3_g17_n1792 k3_g18_n2560 k3_g19_n4324 k3_g20_n5376; do
  curl -sf --retry 3 -o $f.g6 "https://houseofgraphs.org/data/cages/$f.g6"
done
