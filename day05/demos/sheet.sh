#!/bin/bash
# Day 5 answer sheet: compiles and runs every demo so you can check your predictions
cd "$(dirname "$0")"
echo "===== P1(a): ./d1 ====="
g++ -std=c++17 d1_inherit.cpp -o d1 && ./d1
echo
echo "===== P1(b): compiling d1b_cat_bark.cpp ====="
g++ -std=c++17 d1b_cat_bark.cpp -o d1b 2>&1 | grep "error:" || echo "(compiled fine)"
echo
echo "===== P2: compiling d2_access.cpp — every error, with its line ====="
g++ -std=c++17 d2_access.cpp -o d2 2>&1 | grep "error:"
grep -n "// line" d2_access.cpp
echo
echo "===== P3: ./d3 (line numbers added) ====="
g++ -std=c++17 d3_order.cpp -o d3 && ./d3 | nl
echo
echo "===== bonus: compiling d4_no_base_ctor.cpp (first error) ====="
g++ -std=c++17 d4_no_base_ctor.cpp -o d4 2>&1 | grep -m1 "error:"
echo
echo "===== P4: is-a test answers ====="
echo "1. Manager : Employee        -> inherit  (a manager IS an employee)"
echo "2. Car : Engine              -> NO, a car HAS an engine (member)"
echo "3. SavingsAccount : BankAccount -> inherit (a savings account IS a bank account)"
echo "4. Stack : vector            -> NO, a stack HAS a vector inside; inheriting would let"
echo "                                users call insert()/s[5] and break 'top only'"
