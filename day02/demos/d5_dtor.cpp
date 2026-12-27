// OOP Day 2 — demo 5: destructors and the order objects die in
#include<bits/stdc++.h>
using namespace std;

class Rectangle {
public:
    double length, breadth;

    Rectangle(double l = 1, double b = 1) : length(l), breadth(b) {
        cout << "[ctor] " << length << "x" << breadth << "\n";
    }

    ~Rectangle() {                       // destructor: ~ + class name, no args, no return type
        cout << "[dtor] " << length << "x" << breadth << "\n";
    }
};

void makeTemp() {
    Rectangle t(4, 4);
    cout << "inside makeTemp\n";
}                                        // t's scope ends here

int main() {
    cout << "start\n";
    Rectangle a(1, 1);
    Rectangle b(2, 2);
    {
        Rectangle c(3, 3);
        cout << "inside block\n";
    }                                    // c's scope ends here
    cout << "after block\n";
    makeTemp();
    makeTemp();
    cout << "end of main\n";
}                                        // a and b's scope ends here
