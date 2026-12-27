#!/bin/bash
# Compiles student.cpp, runs it, compares with expected_output.txt, checks Day 4 rules
cd "$(dirname "$0")"
g++ -std=c++17 -Wall student.cpp -o student || { echo "❌ did not compile (read the FIRST error above)"; exit 1; }
./student > actual_output.txt
ok=1
if diff -u expected_output.txt actual_output.txt; then echo "✅ output matches exactly"; else echo "❌ output differs — lines with - are expected, + are yours"; ok=0; fi
code=$(grep -vE '^\s*//' student.cpp)
echo "$code" | grep -qE 'this->name' && echo "$code" | grep -qE 'this->marks' \
  && echo "✅ this-> used for name and marks" || { echo "❌ use this->name and this->marks in the ctor (parameters share the member names)"; ok=0; }
echo "$code" | grep -qE 'Student\s*\(\s*(const\s+)?string\s*&?\s*name\s*,\s*double\s+marks\s*\)' \
  && echo "✅ ctor is Student(string name, double marks)" || { echo "❌ ctor parameters must be named name and marks: Student(string name, double marks)"; ok=0; }
# probes: swap in a different main and compile/run it
base=$(mktemp --suffix=.cpp); sed 's/int main\s*(/int unused_main(/' student.cpp > "$base"
probe() { cat "$base" > "$base.full.cpp"; printf '\n%s\n' "$1" >> "$base.full.cpp"; }
probe 'int main(){ const Student s("x", 50); s.getName(); s.getRoll(); s.getMarks(); return 0; }'
g++ -std=c++17 -c "$base.full.cpp" -o /dev/null 2>/dev/null && echo "✅ all three getters are const" || { echo "❌ getName/getRoll/getMarks must all be const"; ok=0; }
probe 'int main(){ Student s("x", 50); s.setMarks(60).setMarks(70); cout << "PROBE " << s.getMarks() << endl; return 0; }'
if g++ -std=c++17 "$base.full.cpp" -o "$base.bin" 2>/dev/null && "$base.bin" | grep -q "^PROBE 70$"; then echo "✅ setMarks chains on the SAME object"
else echo "❌ s.setMarks(60).setMarks(70) left marks != 70 — what does setMarks return?"; ok=0; fi
for f in name rollNo marks count nextRoll; do
  probe "int main(){ Student s(\"x\", 1); s.$f; return 0; }"
  if g++ -std=c++17 -c "$base.full.cpp" -o /dev/null 2>/dev/null; then echo "❌ $f is reachable from outside — make it private"; ok=0; else echo "✅ $f is private"; fi
done
rm -f "$base" "$base.full.cpp" "$base.bin"
[ $ok -eq 1 ] && echo "🎉 PASS" || echo "Not yet — fix the ❌ lines"
