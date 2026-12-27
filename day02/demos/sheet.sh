#!/bin/bash
# Day 2 answer sheet: compiles and runs every demo so you can check your predictions
cd "$(dirname "$0")"
echo "===== P3: ./d3 ====="
g++ -std=c++17 d3_default_args.cpp -o d3 && ./d3
echo
echo "===== P4: compiling d4_ambiguous.cpp ====="
g++ -std=c++17 d4_ambiguous.cpp -o d4 2>&1 | grep -E "error|note: candidate" | head -4
echo
echo "===== S1–S3: ./d5 (line numbers added) ====="
g++ -std=c++17 -Wall d5_dtor.cpp -o d5 && ./d5 | nl
