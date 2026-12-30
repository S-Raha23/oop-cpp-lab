#!/bin/bash
# Compiles shapes.cpp, runs it, compares with expected_output.txt, checks Day 8 rules
cd "$(dirname "$0")"
F=${1:-shapes.cpp}
g++ -std=c++17 -Wall "$F" -o shapes || { echo "❌ did not compile (read the FIRST error above)"; exit 1; }
./shapes > actual_output.txt
ok=1
if diff -u expected_output.txt actual_output.txt; then echo "✅ output matches exactly"; else echo "❌ output differs: lines with - are expected, + are yours"; ok=0; fi
n=$(sed 's://.*::' "$F" | grep -E '\b(area|draw)\s*\(' | grep -cE '\boverride\b')
[ "$n" -ge 6 ] && echo "✅ override on all 6 child methods" || { echo "❌ write override on area() and draw() in all 3 children (found $n of 6)"; ok=0; }
sed 's://.*::' "$F" | grep -qE 'dynamic_cast|typeid' && { echo "❌ no type checks needed: just call area() and draw() through Shape*"; ok=0; }
# probes: swap in a different main. They compile side by side, then the results are read in order.
T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
sed 's/int main\s*(/int unused_main(/' "$F" > "$T/base.cpp"
add() { { cat "$T/base.cpp"; printf '\n%s\n' "$2"; } > "$T/$1.cpp"; }
SQ='int gone = 0; struct Square : public Shape { double area() const override { return 49; } void draw() const override { cout << "SQ\n"; } ~Square() { gone++; } };'
add vdtor 'int main(){ return has_virtual_destructor<Shape>::value ? 0 : 1; }'
add plain 'int main(){ Shape s; const Shape& r = s; ostringstream o; auto* old = cout.rdbuf(o.rdbuf()); r.draw(); cout.rdbuf(old); return (r.area()==0 && o.str()=="Some shape\n") ? 0 : 1; }'
add square "$SQ"' int main(){ vector<Shape*> v{new Square, new Circle(1)}; ostringstream o; auto* old = cout.rdbuf(o.rdbuf()); printAll(v); double t = totalArea(v); cout.rdbuf(old); return (o.str().find("SQ")!=string::npos && o.str().find("49")!=string::npos && fabs(t-49-acos(-1))<1e-6) ? 0 : 1; }'
add free "$SQ"' int main(){ vector<Shape*> v{new Square, new Square, new Square}; freeAll(v); return (gone==3 && v.empty()) ? 0 : 1; }'
add radius 'int main(){ Circle c(1); (void)c.radius; return 0; }'
add width 'int main(){ Rectangle r(1,2); (void)r.width; return 0; }'
add base_ 'int main(){ Triangle t(1,2); (void)t.base; return 0; }'
export T
printf '%s\n' vdtor plain square free | xargs -P 4 -I{} sh -c 'g++ -std=c++17 "$T/{}.cpp" -o "$T/{}" 2>/dev/null'
printf '%s\n' radius width base_ | xargs -P 4 -I{} sh -c 'g++ -std=c++17 -fsyntax-only "$T/{}.cpp" 2>/dev/null && touch "$T/{}"'
probe() { [ -x "$T/$1" ] && timeout 5 "$T/$1" >/dev/null 2>&1 && echo "✅ $2" || { echo "❌ $3"; ok=0; }; }
probe vdtor "Shape has a virtual destructor" "the destructor of Shape must be virtual"
probe plain "plain Shape: area 0, draws \"Some shape\"" "plain Shape: area() returns 0, draw() prints \"Some shape\", both const"
probe square "a brand-new Square works in your loops with no change" "printAll/totalArea fail for a new shape (Square): use only draw() and area()"
probe free "freeAll destroys every shape once and empties the vector" "freeAll must delete every shape once, then empty the vector"
for m in radius width base_; do
  [ -e "$T/$m" ] && { echo "❌ ${m%_} is reachable from main: make it private"; ok=0; }
done
[ $ok -eq 1 ] && echo "🎉 PASS" || { echo "Not yet: fix the ❌ lines"; exit 1; }
