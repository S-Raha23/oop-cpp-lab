#!/bin/bash
# Compiles rectangle.cpp, runs it, compares with expected_output.txt
cd "$(dirname "$0")"
g++ -std=c++17 -Wall rectangle.cpp -o rectangle || { echo "❌ did not compile (read the error above)"; exit 1; }
./rectangle > actual_output.txt
if diff -u expected_output.txt actual_output.txt; then echo "✅ PASS — output matches exactly"; else echo "❌ FAIL — lines with - are expected, + are yours"; fi
