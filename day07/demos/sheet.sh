#!/bin/bash
# Day 7: shows what the compiler says about both prediction programs
cd "$(dirname "$0")"
for f in p1_overload p2_const; do
  echo "===== $f.cpp ====="
  grep -n "// line" $f.cpp
  g++ -std=c++17 $f.cpp -o $f 2>&1 | grep "error:" || ./$f
  echo
done
