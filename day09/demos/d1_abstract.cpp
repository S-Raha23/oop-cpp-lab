// Day 9 demo: the Day 8 Shape, now abstract
#include <bits/stdc++.h>
using namespace std;

class Shape {
public:
    virtual double area() const = 0;   // pure virtual: no body, every child must write it
    virtual ~Shape() = default;        // still needed: we delete through Shape*
};

class Circle : public Shape {
    double r;
public:
    Circle(double r) : r(r) {}
    double area() const override { return acos(-1) * r * r; }
};

int main() {
    // Shape s;                        // remove the // at the start: this will not compile
    Shape* p = new Circle(2);          // a pointer to an abstract class is fine
    cout << p->area() << endl;         // 12.5664
    delete p;
}
