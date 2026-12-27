// OOP Day 2 — demo 3: ONE constructor with default arguments + initializer list
#include<bits/stdc++.h>
using namespace std;

class Rectangle {
public:
    double length;
    double breadth;

    // one constructor replaces both from demo 2
    //            default values ----v--------------v
    Rectangle(double l = 1, double b = 1) : length(l), breadth(b) {
        //                                ^^^^^^^^^^^^^^^^^^^^^^
        //                                initializer list: members get
        //                                their values BEFORE the { } body runs
        cout << "[ctor] made " << length << " x " << breadth << "\n";
    }
};

int main() {
    Rectangle a;          // P3: ? x ?
    Rectangle b(7);       // P3: ? x ?
    Rectangle c(5, 3);    // P3: ? x ?
}
