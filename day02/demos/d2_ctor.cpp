// OOP Day 2 — demo 2: the constructor
#include<bits/stdc++.h>
using namespace std;

class Rectangle {
public:
    double length;
    double breadth;

    // DEFAULT constructor: takes no arguments
    Rectangle() {
        length = 1;
        breadth = 1;
        cout << "[default ctor] made 1 x 1\n";
    }

    // PARAMETERIZED constructor: takes arguments
    Rectangle(double l, double b) {
        length = l;
        breadth = b;
        cout << "[param ctor] made " << l << " x " << b << "\n";
    }

    double area() { return length * breadth; }
};

int main() {
    cout << "start of main\n";
    Rectangle a;            // which constructor?
    Rectangle b(5, 3);      // which constructor?
    cout << "a.area() = " << a.area() << "\n";
    cout << "b.area() = " << b.area() << "\n";
    cout << "end of main\n";
}
