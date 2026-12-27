// Day 4 demo 1 — the name clash, and `this` to the rescue
#include <bits/stdc++.h>
using namespace std;

class Box {
    double length;
public:
    // BAD: the parameter is ALSO called length.
    // Inside this function, "length" now means the PARAMETER (closest name wins),
    // so this line copies the parameter into itself. The member is never set.
    Box(double length) { length = length; }
    double getLength() { return length; }
};

class GoodBox {
    double length;
public:
    // GOOD: this->length = "the length that belongs to THIS object" (the member)
    //       length       = the parameter
    GoodBox(double length) { this->length = length; }
    double getLength() { return length; }
    void whoAmI() { cout << "  inside whoAmI, this = " << this << endl; }
};

int main() {
    Box b(5);
    cout << "Box length     = " << b.getLength() << endl;     // P1: what prints?

    GoodBox g(5), g2(7);
    cout << "GoodBox length = " << g.getLength() << endl;

    cout << "&g  = " << &g << endl;   g.whoAmI();    // same address?
    cout << "&g2 = " << &g2 << endl;  g2.whoAmI();
    return 0;
}
