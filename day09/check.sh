#!/bin/bash
# Compiles payments.cpp, runs it, compares with expected_output.txt, checks Day 9 rules
cd "$(dirname "$0")"
F=${1:-payments.cpp}
g++ -std=c++17 -Wall "$F" -o payments || { echo "❌ did not compile (read the FIRST error above)"; exit 1; }
./payments > actual_output.txt
ok=1
if diff -u expected_output.txt actual_output.txt; then echo "✅ output matches exactly"; else echo "❌ output differs: lines with - are expected, + are yours"; ok=0; fi
n=$(sed 's://.*::' "$F" | grep -E '\b(pay|refund)\s*\(' | grep -cE '\boverride\b')
[ "$n" -ge 6 ] && echo "✅ override on all 6 child methods" || { echo "❌ write override on pay() and refund() in all 3 children (found $n of 6)"; ok=0; }
sed 's://.*::' "$F" | grep -qE 'dynamic_cast|typeid' && { echo "❌ no type checks needed: just call pay() through PaymentMethod*"; ok=0; }
# probes: swap in a different main
T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
sed 's/int main\s*(/int unused_main(/' "$F" > "$T/base.cpp"
add() { { cat "$T/base.cpp"; printf '\n%s\n' "$2"; } > "$T/$1.cpp"; }
add vdtor 'int main(){ return has_virtual_destructor<PaymentMethod>::value ? 0 : 1; }'
add nodata 'int main(){ return sizeof(PaymentMethod)==sizeof(void*) ? 0 : 1; }'
add pure 'struct NoRefund : PaymentMethod { bool pay(double) override { return true; } }; struct NoPay : PaymentMethod { void refund(double) override {} }; int main(){ return is_abstract<PaymentMethod>::value && is_abstract<NoRefund>::value && is_abstract<NoPay>::value ? 0 : 1; }'
add wallet 'struct Wallet : PaymentMethod { bool yes; int calls=0; Wallet(bool y):yes(y){} bool pay(double) override { calls++; return yes; } void refund(double) override {} }; int main(){ Wallet a(true), b(false); ostringstream o; auto* old=cout.rdbuf(o.rdbuf()); processPayment(&a,1); processPayment(&b,1); cout.rdbuf(old); return (a.calls==1 && b.calls==1 && o.str()=="  order confirmed\n  order cancelled\n") ? 0 : 1; }'
add edge 'int main(){ ostringstream o; auto* old=cout.rdbuf(o.rdbuf()); Upi u("x",100); Card c("99998888",100); bool r = u.pay(100) && !u.pay(1) && c.pay(100) && !c.pay(1); cout.rdbuf(old); return r ? 0 : 1; }'
add id 'int main(){ Upi u("x",1); (void)u.id; }'
add balance 'int main(){ Upi u("x",1); (void)u.balance; }'
add number 'int main(){ Card c("12345678",1); (void)c.number; }'
add limit 'int main(){ Card c("12345678",1); (void)c.limit; }'
add used 'int main(){ Card c("12345678",1); (void)c.used; }'
export T
printf '%s\n' vdtor nodata pure wallet edge | xargs -P 4 -I{} sh -c 'g++ -std=c++17 "$T/{}.cpp" -o "$T/{}" 2>/dev/null'
printf '%s\n' id balance number limit used | xargs -P 4 -I{} sh -c 'g++ -std=c++17 -fsyntax-only "$T/{}.cpp" 2>/dev/null && touch "$T/{}"'
probe() { [ -x "$T/$1" ] && timeout 5 "$T/$1" >/dev/null 2>&1 && echo "✅ $2" || { echo "❌ $3"; ok=0; }; }
probe vdtor "PaymentMethod has a virtual destructor" "the destructor of PaymentMethod must be virtual"
probe nodata "PaymentMethod holds no data" "an interface holds no data: move the members to the children"
probe pure "pay() and refund() are both pure virtual" "pay() and refund() must both be pure virtual in PaymentMethod"
probe wallet "a brand-new Wallet works in processPayment with no change" "processPayment must call pay() once and print only the order line, for any PaymentMethod"
probe edge "spending exactly the balance or the limit is allowed" "paying exactly the full balance or limit must work, and 1 more must fail"
for m in id balance number limit used; do
  [ -e "$T/$m" ] && { echo "❌ $m is reachable from main: make it private"; ok=0; }
done
[ $ok -eq 1 ] && echo "🎉 PASS" || { echo "Not yet: fix the ❌ lines"; exit 1; }
