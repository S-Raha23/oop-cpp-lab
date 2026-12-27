// Day 4 demo 3 — const methods: this file DOES NOT compile on purpose
#include <bits/stdc++.h>
using namespace std;

class Rectangle {
    double length, breadth;
public:
    Rectangle(double l, double b) : length(l), breadth(b) {}
    double getLength() const { return length; }          // const  -> promises "I only read"
    double getArea()         { return length * breadth; } // NOT const -> no promise
};

// const Rectangle& = "look at the caller's rectangle, no copy, and DON'T change it"
void printInfo(const Rectangle& r) {
    cout << "length = " << r.getLength() << endl;   // line A
    cout << "area   = " << r.getArea()   << endl;   // line B
}

int main() {
    Rectangle r(4, 5);
    printInfo(r);
    return 0;
}
