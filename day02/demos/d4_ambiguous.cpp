// OOP Day 2 — demo 4: two constructors that clash
#include<bits/stdc++.h>
using namespace std;

class Rectangle {
public:
    double length, breadth;
    Rectangle() : length(1), breadth(1) {}
    Rectangle(double l = 1, double b = 1) : length(l), breadth(b) {}
};

int main() {
    Rectangle c(5, 3);    // line A
    Rectangle a;          // line B
}
