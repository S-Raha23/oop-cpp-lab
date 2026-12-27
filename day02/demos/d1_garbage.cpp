// OOP Day 2 — demo 1: the problem constructors solve
// Day 1 style Rectangle: nothing forces us to set length/breadth.
#include<bits/stdc++.h>
using namespace std;

class Rectangle {
public:
    double length;
    double breadth;
    double area() { return length * breadth; }
};

void makeSomeNoise() {           // fills the stack with leftover numbers
    double junk[4] = {123.456, 99999.5, -42.25, 7.75};
    cout << "(noise " << junk[0] << ")\n";
}

void forgetful() {
    Rectangle r;                 // created... but length/breadth never set!
    cout << "r.length  = " << r.length  << "\n";
    cout << "r.breadth = " << r.breadth << "\n";
    cout << "r.area()  = " << r.area()  << "\n";
}

int main() {
    makeSomeNoise();
    forgetful();
}
