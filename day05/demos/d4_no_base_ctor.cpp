// Day 5 demo 4: forget to tell the child how to build its Animal part
#include <bits/stdc++.h>
using namespace std;
class Animal {
protected: string name;
public:    Animal(string name) : name(name) {}      // the ONLY Animal ctor needs a name
};
class Dog : public Animal {
public:
    Dog(string n) { name = n; }   // no ": Animal(n)" here
};
int main() { Dog d("Rex"); return 0; }
