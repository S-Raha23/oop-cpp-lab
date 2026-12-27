#!/bin/bash
# Day 4 answer sheet: compiles and runs every demo so you can check your predictions
cd "$(dirname "$0")"
echo "===== P1: ./d1 ====="
g++ -std=c++17 d1_this.cpp -o d1 && ./d1
echo
echo "===== P2: ./d2 ====="
g++ -std=c++17 d2_chain.cpp -o d2 && ./d2
echo
echo "===== P3: compiling d3_const_error.cpp (first error only) ====="
g++ -std=c++17 d3_const_error.cpp -o d3 2>&1 | grep -m1 "error:"
echo
echo "===== P4: ./d4 (line numbers added) ====="
g++ -std=c++17 -Wall d4_static.cpp -o d4 && ./d4 | nl
echo
echo "===== bonus: compiling d5_static_error.cpp ====="
g++ -std=c++17 d5_static_error.cpp -o d5 2>&1 | grep -m1 "error:"
