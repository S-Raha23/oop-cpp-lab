// Warm-up W1: a 3-level chain A -> B -> C. What prints, in which order?
#include <bits/stdc++.h>
using namespace std;

class A {
public:
    A()  { cout << "A ctor" << endl; }
    ~A() { cout << "A dtor" << endl; }
};
class B : public A {
public:
    B()  { cout << "B ctor" << endl; }
    ~B() { cout << "B dtor" << endl; }
};
class C : public B {
public:
    C()  { cout << "C ctor" << endl; }
    ~C() { cout << "C dtor" << endl; }
};

int main() {
    C c;          // one object, three layers
    return 0;     // c dies here
}
