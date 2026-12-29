#include <bits/stdc++.h>
using namespace std;

class Money {
    int rupees;
public:
    Money(int r) : rupees(r) {}
    Money operator+(const Money& other) {          // note: no const at the end
        return Money(rupees + other.rupees);
    }
    void print() const { cout << rupees << endl; }
};

int main() {
    Money a(10);
    const Money b(20);
    (a + b).print();   // line A
    (b + a).print();   // line B
    return 0;
}
