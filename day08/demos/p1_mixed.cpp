// Prediction P1
#include <bits/stdc++.h>
using namespace std;

class Animal {
public:
    void eat() const { cout << "Animal eats" << endl; }
    virtual void sound() const { cout << "Animal sound" << endl; }
    void day() const { eat(); sound(); }
    virtual ~Animal() {}
};
class Dog : public Animal {
public:
    void eat() const { cout << "Dog eats" << endl; }
    void sound() const override { cout << "Woof" << endl; }
};

int main() {
    Animal* a = new Dog();
    a->day();
    delete a;
    return 0;
}
