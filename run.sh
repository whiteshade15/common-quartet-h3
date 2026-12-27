#!/bin/sh
# One command: checks the 13-leaf certificates (Python only), then redoes the whole enumeration (about 1 min of CPU).
set -e
cd "$(dirname "$0")"; W=$(mktemp -d)
python3 verify.py triples13.txt          # expected: OK 97 triples, leaves 13 no common quartet
python3 check2.py                        # second checker, path distances
python3 upper14.py                       # expected: 97614 0
python3 brute.py                         # expected: 4 3 24 / 5 15 2040 / 6 105 298920
g++ -O3 -fopenmp enum.cpp -o "$W/enum"; cp dump.py "$W"; cd "$W"
./enum 14                                # expected: n=13 classes=97, n=14 classes=0
python3 dump.py 13 > t.txt; cmp t.txt "$OLDPWD/triples13.txt" && echo "same 97 triples"
