#!/bin/bash
# Compiles school.cpp, runs it, compares with expected_output.txt, checks Day 5 rules
cd "$(dirname "$0")"
F=${1:-school.cpp}
g++ -std=c++17 -Wall "$F" -o school || { echo "❌ did not compile (read the FIRST error above)"; exit 1; }
./school > actual_output.txt
ok=1
if diff -u expected_output.txt actual_output.txt; then echo "✅ output matches exactly"; else echo "❌ output differs — lines with - are expected, + are yours"; ok=0; fi
code=$(grep -vE '^\s*//' "$F")
for c in Student Teacher; do
  echo "$code" | grep -qE "class\s+$c\s*:\s*public\s+Person" && echo "✅ $c : public Person" || { echo "❌ write class $c : public Person"; ok=0; }
done
n=$(echo "$code" | grep -cE ':\s*Person\s*\(')
[ "$n" -ge 2 ] && echo "✅ both children build their Person part with : Person(...)" || { echo "❌ both child ctors need : Person(name, age) in the initializer list (found $n)"; ok=0; }
n=$(echo "$code" | grep -cE 'Person::display\s*\(\s*\)')
[ "$n" -ge 2 ] && echo "✅ both children call Person::display()" || { echo "❌ Student::display and Teacher::display must each call Person::display() (found $n)"; ok=0; }
n=$(echo "$code" | grep -cE '\bstring\s+name\s*;')
n2=$(echo "$code" | grep -cE '\bint\s+age\s*;')
[ "$n" -eq 1 ] && [ "$n2" -eq 1 ] && echo "✅ name and age declared once (in Person)" || { echo "❌ declare name and age only in Person — children inherit them (found name x$n, age x$n2)"; ok=0; }
# probes: swap in a different main
base=$(mktemp --suffix=.cpp); sed 's/int main\s*(/int unused_main(/' "$F" > "$base"
probe() { cat "$base" > "$base.full.cpp"; printf '\n%s\n' "$1" >> "$base.full.cpp"; }
compiles() { g++ -std=c++17 -c "$base.full.cpp" -o /dev/null 2>/dev/null; }
probe 'int main(){ const Student s("x",1,2,3); s.display(); const Teacher t("y",1,"z",2); t.display(); const Person& p = s; p.display(); return 0; }'
compiles && echo "✅ display() is const in all three classes" || { echo "❌ every display() must be const"; ok=0; }
for f in name age; do
  probe "int main(){ Student s(\"x\",1,2,3); s.$f; return 0; }"
  if compiles; then echo "❌ $f is reachable from main — make it protected"; ok=0; else
    probe "struct Probe : public Person { Probe() : Person(\"p\",1) {} void f(){ $f; } }; int main(){ return 0; }"
    compiles && echo "✅ $f is protected (child yes, main no)" || { echo "❌ $f must be protected, not private — children need it"; ok=0; }
  fi
done
for pair in "Student rollNo 2,3" "Student marks 2,3" "Teacher subject \"z\",2" "Teacher salary \"z\",2"; do
  set -- $pair
  probe "int main(){ $1 o(\"x\",1,$3); o.$2; return 0; }"
  compiles && { echo "❌ $1::$2 is reachable from main — make it private"; ok=0; } || echo "✅ $1::$2 is private"
done
rm -f "$base" "$base.full.cpp"
[ $ok -eq 1 ] && echo "🎉 PASS" || echo "Not yet — fix the ❌ lines"
