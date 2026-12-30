// Prediction P2
#include <bits/stdc++.h>
using namespace std;

class Animal {
public:
    virtual void sound() const { cout << "Animal sound" << endl; }
    virtual ~Animal() {}
};
class Dog : public Animal {
public:
    void sound() const override { cout << "Woof" << endl; }
};

int main() {
    Dog d;
    Animal x = d;       // a copy, not a pointer
    Animal& r = d;      // a reference
    x.sound();
    r.sound();
    return 0;
}
