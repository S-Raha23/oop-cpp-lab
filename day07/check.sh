#!/bin/bash
# Compiles fraction.cpp, runs it, compares with expected_output.txt, checks Day 7 rules
cd "$(dirname "$0")"
F=${1:-fraction.cpp}
g++ -std=c++17 -Wall "$F" -o fraction || { echo "❌ did not compile (read the FIRST error above)"; exit 1; }
./fraction > actual_output.txt
ok=1
if diff -u expected_output.txt actual_output.txt; then echo "✅ output matches exactly"; else echo "❌ output differs — lines with - are expected, + are yours"; ok=0; fi
# probes: swap in a different main
T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
sed 's/int main\s*(/int unused_main(/' "$F" > "$T/base.cpp"
build() { { cat "$T/base.cpp"; printf '\n%s\n' "$1"; } > "$T/p.cpp"; g++ -std=c++17 "$T/p.cpp" -o "$T/p" 2>/dev/null; }
for m in num den; do
  build "int main(){ Fraction f(1,2); (void)f.$m; return 0; }" && { echo "❌ $m is reachable from main — make it private"; ok=0; } || echo "✅ $m is not reachable from main"
done
for op in '+' '*' '=='; do
  build "int main(){ const Fraction x(1,2), y(1,3); (void)(x $op y); return 0; }" && echo "✅ operator$op works on const fractions" || { echo "❌ operator$op must be a const method taking const Fraction&"; ok=0; }
done
build 'int main(){ Fraction x(1,2), y(1,3); x+y; x*y; ostringstream s; s << x << " " << y; return s.str()=="1/2 1/3" ? 0 : 1; }' && "$T/p" && echo "✅ + and * leave both operands unchanged, << chains" || { echo "❌ + or * changed an operand, or << cannot be chained (return the stream)"; ok=0; }
build 'int main(){ ostringstream s; s << Fraction(-4,-8) << " " << Fraction(-10,4) << " " << Fraction(0,-5) << " " << Fraction(1,4)+Fraction(1,4); return s.str()=="1/2 -5/2 0/1 1/2" ? 0 : 1; }' && "$T/p" && echo "✅ simplifying works for negatives, zero and results of +" || { echo "❌ try Fraction(-4,-8) → 1/2, (-10,4) → -5/2, (0,-5) → 0/1, 1/4+1/4 → 1/2"; ok=0; }
[ $ok -eq 1 ] && echo "🎉 PASS" || { echo "Not yet — fix the ❌ lines"; exit 1; }
