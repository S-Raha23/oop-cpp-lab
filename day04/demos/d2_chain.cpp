// Day 4 demo 2 — return *this, and why the & matters
#include <bits/stdc++.h>
using namespace std;

class Counter {
    int value;
public:
    Counter() : value(0) {}

    // returns a REFERENCE to this same object -> the next call works on the SAME object
    Counter& add(int x)     { value += x; return *this; }

    // returns a COPY of this object -> the next call works on a temporary copy
    Counter  addCopy(int x) { value += x; return *this; }

    int get() { return value; }
};

int main() {
    Counter a;
    a.add(5).add(3).add(2);                 // chaining
    cout << "a = " << a.get() << endl;      // P2 (i)

    Counter b;
    b.addCopy(5).addCopy(3).addCopy(2);     // same calls, but each returns a copy
    cout << "b = " << b.get() << endl;      // P2 (ii)
    return 0;
}
