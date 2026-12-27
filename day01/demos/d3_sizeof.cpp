// Day 1 demo 3 — where do the functions live?
#include <bits/stdc++.h>
using namespace std;

struct OnlyData {
    int length;
    int breadth;
};

class DataAndMethods {
public:
    int length;
    int breadth;
    int area()      { return length * breadth; }
    int perimeter() { return 2 * (length + breadth); }
    void display()  { cout << length << " x " << breadth << "\n"; }
};

int main() {
    cout << "sizeof(OnlyData)       = " << sizeof(OnlyData) << "\n";
    cout << "sizeof(DataAndMethods) = " << sizeof(DataAndMethods) << "\n";

    DataAndMethods a, b;            // TWO objects from ONE class
    a.length = 2; a.breadth = 3;
    b.length = 10; b.breadth = 1;
    cout << "&a = " << &a << "   &b = " << &b << "\n";
    cout << "a.area() = " << a.area() << "   b.area() = " << b.area() << "\n";
}
