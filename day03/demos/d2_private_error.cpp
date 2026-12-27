// Demo 2: make the data private -> the compiler becomes the guard
#include <bits/stdc++.h>
using namespace std;
class Rectangle {
private:
    double length, breadth;
public:
    Rectangle(double l, double b) : length(l), breadth(b) {}
    double area() { return length * breadth; }
};
int main() {
    Rectangle r(5, 3);
    r.length = -100;              // P2: what happens here?
    cout << "area = " << r.area() << endl;
}
