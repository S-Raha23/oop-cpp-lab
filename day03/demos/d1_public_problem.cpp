// Demo 1: public data = anyone can break the object
#include <bits/stdc++.h>
using namespace std;
class Rectangle {
public:
    double length, breadth;
    Rectangle(double l, double b) : length(l), breadth(b) {}
    double area() { return length * breadth; }
};
int main() {
    Rectangle r(5, 3);
    r.length = -100;              // nothing stops this line
    cout << "area = " << r.area() << endl;
}
