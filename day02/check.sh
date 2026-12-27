#!/bin/bash
# Compiles rectangle2.cpp, runs it, compares with expected_output.txt, checks Day 2 rules
cd "$(dirname "$0")"
g++ -std=c++17 -Wall rectangle2.cpp -o rectangle2 || { echo "❌ did not compile (read the error above)"; exit 1; }
./rectangle2 > actual_output.txt
ok=1
if diff -u expected_output.txt actual_output.txt; then echo "✅ output matches exactly"; else echo "❌ output differs — lines with - are expected, + are yours"; ok=0; fi
grep -qE '\)\s*:\s*(length|breadth)\s*\(' rectangle2.cpp && echo "✅ initializer list used" || { echo "❌ no initializer list found (use : length(l), breadth(b))"; ok=0; }
grep -qE '~Rectangle\s*\(' rectangle2.cpp && echo "✅ destructor found" || { echo "❌ no destructor found"; ok=0; }
c=$(grep -cE '^\s*Rectangle\s*\(' rectangle2.cpp); [ "$c" -eq 1 ] && echo "✅ exactly one constructor" || { echo "❌ found $c constructors — use ONE with default arguments"; ok=0; }
[ $ok -eq 1 ] && echo "🎉 PASS" || echo "Not yet — fix the ❌ lines"
