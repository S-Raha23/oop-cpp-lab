// Day 5 demo 2: private vs protected vs public — who can touch what?
#include <bits/stdc++.h>
using namespace std;

class Animal {
private:
    int secretId = 7;          // only Animal's own functions
protected:
    string name = "Rex";       // Animal's functions + CHILD classes' functions
public:
    int getSecretId() const { return secretId; }   // everyone
};

class Dog : public Animal {
public:
    void test() const {
        cout << name << endl;            // line A
        cout << secretId << endl;        // line B
        cout << getSecretId() << endl;   // line C
    }
};

int main() {
    Dog d;
    d.test();
    cout << d.name << endl;              // line D
    return 0;
}
