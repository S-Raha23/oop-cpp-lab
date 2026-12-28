// P3: public vs private INHERITANCE (the word after the colon)
#include <bits/stdc++.h>
using namespace std;

class Engine {
public:
    void start() const { cout << "Engine started" << endl; }
};

class PublicCar : public Engine {      // "is-a": the world can see the Engine part
public:
    void go() const { start(); cout << "PublicCar goes" << endl; }
};

class PrivateCar : private Engine {    // "implemented using": only PrivateCar itself can use Engine
public:
    void go() const { start(); cout << "PrivateCar goes" << endl; }
};

int main() {
    PublicCar p;
    PrivateCar q;
    p.start();   // line 1
    p.go();      // line 2
    q.go();      // line 3
    q.start();   // line 4
    return 0;
}
