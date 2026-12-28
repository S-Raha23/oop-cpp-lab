// P1: overriding — the child writes a function with the SAME name and SAME parameters
#include <bits/stdc++.h>
using namespace std;

class Animal {
public:
    void sound() const { cout << "Animal: some sound" << endl; }
    void eat()   const { cout << "Animal: eats" << endl; }
};

class Dog : public Animal {
public:
    void sound() const { cout << "Dog: Woof" << endl; }   // same signature -> replaces Animal's for Dogs
};

int main() {
    Dog d;
    d.sound();           // line 1
    d.eat();             // line 2
    d.Animal::sound();   // line 3  (ask for the parent's version by name)
    Animal& a = d;       // a parent-type reference to the same Dog
    a.sound();           // line 4  <- the cliffhanger
    return 0;
}
