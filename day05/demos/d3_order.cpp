// Day 5 demo 3: who is built first, who is destroyed first?
#include <bits/stdc++.h>
using namespace std;

class Animal {
protected:
    string name;
public:
    Animal(string name) : name(name) { cout << "Animal ctor: " << name << endl; }
    ~Animal()                        { cout << "Animal dtor: " << name << endl; }
};

class Dog : public Animal {
public:
    // ": Animal(name)" = "build my Animal part first, with this name"
    Dog(string name) : Animal(name) { cout << "Dog ctor: " << name << endl; }
    ~Dog()                          { cout << "Dog dtor: " << name << endl; }
};

int main() {
    Animal a("Generic");
    Dog d("Rex");
    cout << "--- end of main ---" << endl;
    return 0;
}
