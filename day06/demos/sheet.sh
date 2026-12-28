#!/bin/bash
# Day 6 answer sheet: compiles and runs every demo so you can check your predictions
cd "$(dirname "$0")"
echo "===== W1: ./w1 (3-level chain) ====="
g++ -std=c++17 w1_chain.cpp -o w1 && ./w1 | nl
echo
echo "===== P1: ./d1 (overriding) ====="
g++ -std=c++17 d1_override.cpp -o d1 && ./d1 | nl
echo
echo "===== P2: compiling d2_hiding.cpp (hiding) ====="
g++ -std=c++17 d2_hiding.cpp -o d2 2>&1 | grep "error:" || { echo "(compiled fine)"; ./d2; }
grep -n "// line" d2_hiding.cpp
echo "--- fix with 'using Printer::print;' (d2b_using.cpp):"
g++ -std=c++17 d2b_using.cpp -o d2b && ./d2b
echo
echo "===== P3: compiling d3_access_mode.cpp (public vs private inheritance) ====="
g++ -std=c++17 d3_access_mode.cpp -o d3 2>&1 | grep "error:"
grep -n "// line" d3_access_mode.cpp
echo
echo "===== P4: compiling d4_diamond.cpp (diamond) ====="
g++ -std=c++17 d4_diamond.cpp -o d4 2>&1 | grep "error:"
echo "--- same file without line X:"
grep -v "line X" d4_diamond.cpp > d4ok.cpp && g++ -std=c++17 d4ok.cpp -o d4ok && ./d4ok; rm -f d4ok.cpp
