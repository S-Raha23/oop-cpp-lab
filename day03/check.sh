#!/bin/bash
# Compiles student.cpp, runs it, compares with expected_output.txt, checks Day 3 rules
cd "$(dirname "$0")"
g++ -std=c++17 -Wall student.cpp -o student || { echo "❌ did not compile (read the FIRST error above)"; exit 1; }
./student > actual_output.txt
ok=1
if diff -u expected_output.txt actual_output.txt; then echo "✅ output matches exactly"; else echo "❌ output differs — lines with - are expected, + are yours"; ok=0; fi
grep -qE 'Student\s*\(\s*(const\s+)?string\s*&?\s*\w+\s*,\s*int\s+\w+\s*,\s*double\s+\w+' student.cpp \
  && echo "✅ ctor parameter types match the members (string, int, double)" || { echo "❌ ctor parameters should be (string, int, double) — match the member types"; ok=0; }
grep -vE '^\s*//' student.cpp | grep -qE 'set(Name|Age)\s*\(' && { echo "❌ setName/setAge found — name and age must be fixed after creation"; ok=0; } || echo "✅ no setName / setAge"
# privacy probe: replace main with one that touches the data directly — it must NOT compile
probe=$(mktemp --suffix=.cpp)
sed 's/int main\s*(/int unused_main(/' student.cpp > "$probe"
for f in name age marks; do
  printf '\nint main(){ Student s("x", 1, 1); s.%s; return 0; }\n' "$f" > "$probe.main"
  cat "$probe" "$probe.main" > "$probe.full.cpp"
  if g++ -std=c++17 -c "$probe.full.cpp" -o /dev/null 2>/dev/null; then echo "❌ s.$f is reachable from outside — make it private"; ok=0; else echo "✅ $f is private"; fi
done
rm -f "$probe" "$probe.main" "$probe.full.cpp"
[ $ok -eq 1 ] && echo "🎉 PASS" || echo "Not yet — fix the ❌ lines"
