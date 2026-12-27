// Day 5 demo 1: Dog and Cat get name, age, eat(), sleep() from Animal for free
#include <bits/stdc++.h>
using namespace std;

class Animal {
public:                 // public ONLY to keep this first demo tiny (section 3 fixes it)
    string name;
    int age;
    void eat() const   { cout << name << " is eating" << endl; }
    void sleep() const { cout << name << " is sleeping" << endl; }
};

class Dog : public Animal {          // Dog IS-A Animal
public:
    void bark() const { cout << name << " says Woof" << endl; }   // only Dogs bark
};

class Cat : public Animal {          // Cat IS-A Animal
public:
    void meow() const { cout << name << " says Meow" << endl; }
};

int main() {
    Dog d;  d.name = "Rex"; d.age = 3;   // name/age live in the Animal part of d
    Cat c;  c.name = "Tom"; c.age = 2;
    d.eat();
    d.bark();
    c.sleep();
    c.meow();
    cout << d.name << " is " << d.age << ", " << c.name << " is " << c.age << endl;
    return 0;
}
