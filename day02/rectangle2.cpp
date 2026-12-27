// OOP Day 2 exercise — YOUR code goes here. Use Day 1 + Day 2 ideas only.
//
// Upgrade your Day 1 Rectangle (copy your area/perimeter/display from day01/rectangle.cpp):
//
//   1. ONE constructor with default arguments (both default to 1),
//      filling length and breadth with an INITIALIZER LIST, and printing:
//          Created 5 x 1
//   2. A destructor that prints:
//          Destroyed 5 x 1 (area 5)
//      (it should CALL area(), not redo the maths)
//   3. display() exactly as on Day 1:
//          Rectangle 5 x 1 | area = 5 | perimeter = 12
//
// In main(), in this order:
//   - make r1 with no arguments, r2 with only length 5, r3 with 10 and 4.5
//   - call display() on r1, r2, r3
//   - open a { } block: inside it make temp (2, 2) and call temp.display()
//   - after the block, print exactly:   --- end of main ---
//
// Predict the full output BEFORE you run. Then check with:  bash check.sh
#include<bits/stdc++.h>
using namespace std;

// TODO: class Rectangle
class Rectangle {
public:
    double length;
    double breadth;

    Rectangle(float l=1,float b=1):length(l),breadth(b){
        cout<<"Created "<<l<<" x "<<b<<endl;
    }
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

    ~Rectangle(){
        cout<<"Destroyed "<<length<<" x "<<breadth<<" (area "<<area()<<")\n";
    }
};
int main() {
    // TODO
    Rectangle r1;
    Rectangle r2(5);
    Rectangle r3(10,4.5);
    r1.display();
    r2.display();
    r3.display();
    {
        Rectangle temp(2,2);
        temp.display();
    }
    cout<<"--- end of main ---\n";
}
