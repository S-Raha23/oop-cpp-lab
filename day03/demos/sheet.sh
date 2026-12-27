#!/bin/bash
# Day 3 answer sheet: compiles and runs every demo so you can check your predictions
cd "$(dirname "$0")"
echo "===== W1: ./w1 ====="
g++ -std=c++17 w1_marks.cpp -o w1 && ./w1
echo
echo "===== Demo 1 (public): ./d1 ====="
g++ -std=c++17 d1_public_problem.cpp -o d1 && ./d1
echo
echo "===== P2: compiling d2_private_error.cpp ====="
g++ -std=c++17 d2_private_error.cpp -o d2 2>&1 | grep -E "error" | head -2
echo
echo "===== P1 + P4: ./d3 ====="
g++ -std=c++17 -Wall d3_getset.cpp -o d3 && ./d3
echo
echo "===== P3: ./d4 ====="
g++ -std=c++17 -Wall d4_bank.cpp -o d4 && ./d4
