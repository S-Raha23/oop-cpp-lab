// The same call, without and with virtual
#include <bits/stdc++.h>
using namespace std;

class Animal {
public:
    void sound() const { cout << "Animal: ..." << endl; }
};
class Dog : public Animal {
public:
    void sound() const { cout << "Dog: Woof" << endl; }
};

class VAnimal {
public:
    virtual void sound() const { cout << "VAnimal: ..." << endl; }
    virtual ~VAnimal() {}
};
class VDog : public VAnimal {
public:
    void sound() const override { cout << "VDog: Woof" << endl; }
};

int main() {
    Animal* a = new Dog();
    a->sound();             // no virtual
    delete (Dog*)a;         // cast, because Animal has no virtual destructor

    VAnimal* v = new VDog();
    v->sound();             // virtual
    delete v;

    cout << "sizeof(Animal) = " << sizeof(Animal)
         << ", sizeof(VAnimal) = " << sizeof(VAnimal) << endl;
    return 0;
}
