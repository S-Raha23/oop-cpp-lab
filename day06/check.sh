#!/bin/bash
# Compiles vehicles.cpp, runs it, compares with expected_output.txt, checks Day 6 rules
cd "$(dirname "$0")"
F=${1:-vehicles.cpp}
g++ -std=c++17 -Wall "$F" -o vehicles || { echo "❌ did not compile (read the FIRST error above)"; exit 1; }
./vehicles > actual_output.txt
ok=1
if diff -u expected_output.txt actual_output.txt; then echo "✅ output matches exactly"; else echo "❌ output differs — lines with - are expected, + are yours"; ok=0; fi
code=$(grep -vE '^\s*//' "$F")
echo "$code" | grep -qE 'class\s+Car\s*:\s*public\s+Vehicle' && echo "✅ Car : public Vehicle" || { echo "❌ write class Car : public Vehicle"; ok=0; }
echo "$code" | grep -qE 'class\s+SportsCar\s*:\s*public\s+Car\b' && echo "✅ SportsCar : public Car (3 levels)" || { echo "❌ write class SportsCar : public Car — its parent is Car, not Vehicle"; ok=0; }
echo "$code" | grep -qE ':\s*Vehicle\s*\(' && echo "✅ Car builds its Vehicle part with : Vehicle(...)" || { echo "❌ Car's ctor needs : Vehicle(brand, 4) in the initializer list"; ok=0; }
echo "$code" | grep -qE ':\s*Car\s*\(' && echo "✅ SportsCar builds its Car part with : Car(...)" || { echo "❌ SportsCar's ctor needs : Car(brand, doors) in the initializer list"; ok=0; }
n=$(echo "$code" | grep -cE 'Car::describe\s*\(\s*\)\s*;')
[ "$n" -ge 1 ] && echo "✅ SportsCar::describe calls Car::describe()" || { echo "❌ SportsCar::describe must call Car::describe() first"; ok=0; }
n=$(echo "$code" | grep -cE 'Vehicle::describe\s*\(\s*\)\s*;')
[ "$n" -ge 2 ] && echo "✅ Vehicle::describe() called by name in Car::describe and basicInfo" || { echo "❌ Car::describe and SportsCar::basicInfo must each call Vehicle::describe() (found $n)"; ok=0; }
n=$(echo "$code" | grep -cE '\bstring\s+brand\s*;'); n2=$(echo "$code" | grep -cE '\bint\s+wheels\s*;')
[ "$n" -eq 1 ] && [ "$n2" -eq 1 ] && echo "✅ brand and wheels declared once (in Vehicle)" || { echo "❌ declare brand and wheels only in Vehicle — children inherit them (found brand x$n, wheels x$n2)"; ok=0; }
# probes: swap in a different main
base=$(mktemp --suffix=.cpp); sed 's/int main\s*(/int unused_main(/' "$F" > "$base"
probe() { cat "$base" > "$base.full.cpp"; printf '\n%s\n' "$1" >> "$base.full.cpp"; }
compiles() { g++ -std=c++17 -c "$base.full.cpp" -o /dev/null 2>/dev/null; }
probe 'int main(){ const SportsCar s("x",2,3); s.describe(); s.basicInfo(); const Car& c = s; c.describe(); const Vehicle& v = s; v.describe(); return 0; }'
compiles && echo "✅ describe()/basicInfo() are const" || { echo "❌ describe() (all three) and basicInfo() must be const"; ok=0; }
probe 'int main(){ Vehicle* p = nullptr; SportsCar s("x",2,3); p = &s; (void)p; return 0; }'
compiles && echo "✅ a SportsCar IS-A Vehicle (public all the way)" || { echo "❌ use public inheritance at both levels"; ok=0; }
for f in brand wheels; do
  probe "int main(){ SportsCar s(\"x\",2,3); s.$f; return 0; }"
  if compiles; then echo "❌ $f is reachable from main — make it protected"; ok=0; else
    probe "struct Probe : public Vehicle { Probe() : Vehicle(\"p\",1) {} void f(){ $f; } }; int main(){ return 0; }"
    compiles && echo "✅ $f is protected (child yes, main no)" || { echo "❌ $f must be protected, not private — Car and SportsCar print it"; ok=0; }
  fi
done
probe 'int main(){ SportsCar s("x",2,3); s.topSpeed; return 0; }'
compiles && { echo "❌ topSpeed is reachable from main — make it private"; ok=0; } || echo "✅ topSpeed is private"
rm -f "$base" "$base.full.cpp"
[ $ok -eq 1 ] && echo "🎉 PASS" || echo "Not yet — fix the ❌ lines"
