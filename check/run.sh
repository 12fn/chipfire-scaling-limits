#!/bin/sh
# Rerun every check, one process at a time, in a temporary copy. About a minute.
# "sh check/run.sh long" adds every mass up to 1,000,000 and the masses 2^33 to 2^40 (roughly half an hour in all).
set -eu
here=$(cd "$(dirname "$0")" && pwd)
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
cp -R "$here/." "$tmp"
cd "$tmp"
nice python3 -B check.py > new.out
diff output/check.out new.out
python3 -B ratios.py > new.out
diff output/ratios.out new.out
cd "$tmp/first-referee"
g++ -std=c++17 -O3 rows.cpp -o rows
nice ./rows > rows.tsv
nice python3 -B audit.py
nice python3 -B limits.py
cd "$tmp/second-referee"
gcc -O3 diag.c -o diag -lm
gcc -O3 big.c -o big -lm
gcc -O3 pde.c -o pde -lm
nice python3 -B raw.py > raw.txt
./diag all 600 > d.txt
cmp raw.txt d.txt
nice python3 -B cor.py
nice ./diag all 30000 > /dev/null
nice ./big 24 27 30
nice ./pde 0.0125 0.005 1 0.01
nice ./pde 0.0125 0.005 0 0.01
if [ "${1:-}" = long ]; then
    nice ./diag all 1000000 > /dev/null
    nice ./big 33 36 39 40
fi
echo "ALL CHECKS PASS"
