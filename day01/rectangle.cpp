// OOP Day 1 exercise — YOUR code goes here. Only use Day 1 ideas (no constructors yet).
//
// Build a class Rectangle with:
//   - public data members:  double length, double breadth
//   - member function area()       -> returns length * breadth
//   - member function perimeter()  -> returns 2 * (length + breadth)
//   - member function display()    -> prints ONE line in exactly this format:
//         Rectangle 5 x 3 | area = 15 | perimeter = 16
//     (display() should CALL area() and perimeter(), not redo the maths)
//
// In main():
//   - make TWO objects: r1 (length 5, breadth 3) and r2 (length 10, breadth 4.5)
//   - call display() on r1, then on r2
//
// Check yourself with:  bash check.sh
#include<bits/stdc++.h>
using namespace std;

class Rectangle {
public:
    double length;
    double breadth;

    double area() {
        return length * breadth;
    }

    double perimeter() {
        return 2 * (length + breadth);
    }

    void display() {
        cout << "Rectangle " << length << " x " << breadth
             << " | area = " << area()
             << " | perimeter = " << perimeter() << endl;
    }
};
int main() {
    // TODO
    Rectangle r1,r2;
    r1.length=5,r1.breadth=3;
    r2.length=10,r2.breadth=4.5;

    r1.display();
    r2.display();
}
