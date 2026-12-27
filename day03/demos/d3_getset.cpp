// Demo 3: getter + setter with validation (one controlled door into the data)
#include <bits/stdc++.h>
using namespace std;
class Rectangle {
private:
    double length, breadth;
public:
    Rectangle(double l, double b) : length(l), breadth(b) {}   // P4: is this safe?
    double getLength() { return length; }                       // getter: read
    void setLength(double l) {                                  // setter: write, but checked
        if (l <= 0) { cout << "rejected " << l << endl; return; }
        length = l;
    }
    double area() { return length * breadth; }
};
int main() {
    Rectangle r(5, 3);
    r.setLength(-100);            // P1
    r.setLength(8);
    cout << "length = " << r.getLength() << ", area = " << r.area() << endl;

    Rectangle bad(-4, 2);         // P4
    cout << "bad area = " << bad.area() << endl;
}
