// Day 1 demo 2 — the ONE technical difference between struct and class.
#include <bits/stdc++.h>
using namespace std;

struct S { int x; };     // nothing written about access
class  C { int x; };     // nothing written about access

int main() {
    S s;  s.x = 1;
    C c;  c.x = 2;       // <-- PREDICT: what happens on this line?
    cout << s.x << " " << c.x << "\n";
}
