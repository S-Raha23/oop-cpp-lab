// Day 1 demo 1 — the "old way": a struct holds data, free functions live elsewhere.
#include <bits/stdc++.h>
using namespace std;

struct Rect {            // data only
    int length;
    int breadth;
};

// behaviour lives OUTSIDE, far from the data it works on
int area(Rect r)      { return r.length * r.breadth; }
int perimeter(Rect r) { return 2 * (r.length + r.breadth); }

int main() {
    Rect r;
    r.length = 5;
    r.breadth = 3;
    cout << "area = " << area(r) << "\n";

    r.length = -100;     // nobody stops this
    cout << "area = " << area(r) << "\n";
}
