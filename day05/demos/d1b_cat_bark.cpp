// Day 5 demo 1b: same classes — can a Cat bark?
#include <bits/stdc++.h>
using namespace std;
class Animal { public: string name; void eat() const { cout << name << " is eating" << endl; } };
class Dog : public Animal { public: void bark() const { cout << name << " says Woof" << endl; } };
class Cat : public Animal { public: void meow() const { cout << name << " says Meow" << endl; } };
int main() {
    Cat c; c.name = "Tom";
    c.bark();      // P1(b): does this compile?
    return 0;
}
