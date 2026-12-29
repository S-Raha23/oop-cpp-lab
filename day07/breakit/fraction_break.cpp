// OOP Day 7 exercise — a Fraction class that works with + * == and cout
// Write the class ABOVE main. Do not change main.
//
// Fraction
//   private: int num; int den;
//   Fraction(int num, int den)     stores the fraction ALREADY SIMPLIFIED:
//                                    2/4  is stored as  1/2
//                                    3/-6 is stored as -1/2   (the minus sign always sits on top)
//                                  den is never 0 in the tests.
//   operator+   returns a NEW Fraction    a/b + c/d = (a*d + c*b) / (b*d)
//   operator*   returns a NEW Fraction    a/b * c/d = (a*c) / (b*d)
//   operator==  returns bool
//   operator<<  prints  num/den  (example: 1/2, and 2/1 for a whole number), no endl inside
//
// Rules the checker tests: num/den private; + * == are const and take const Fraction&;
// a + b must not change a or b; << can be chained.
//
// Run:  bash check.sh

#include <bits/stdc++.h>
using namespace std;

// ---- your class here ----
class Fraction {
private:
    int num;
    int den;

public:
    Fraction(int num, int den) {
        int g = gcd(num, den);
        this->num = num / g;
        this->den = den / g;

        if (this->den < 0) {
            this->num = -this->num;
            this->den = -this->den;
        }
    }

    Fraction operator+(const Fraction& other) const {
        return Fraction(num * other.den + other.num * den,
                        den * other.den);
    }

    Fraction operator-(const Fraction& other) const {
        return Fraction(num * other.den - other.num * den,
                        den * other.den);
    }

    Fraction operator*(const Fraction& other) const {
        return Fraction(num * other.num, den * other.den);
    }

    bool operator==(const Fraction& other) const {
        return num == other.num && den == other.den;
    }

    ostream& operator<<(ostream& out, const Fraction& fraction) {
        out << fraction.num << "/" << fraction.den;
        return out;
    }
};

int main() {
    Fraction a(1, 2), b(1, 3), c(2, 4), d(3, -6);
    cout << "a = " << a << ", b = " << b << endl;
    cout << "c = " << c << ", d = " << d << endl;
    cout << "a + b = " << a + b << endl;
    cout << "a * b = " << a * b << endl;
    cout << "a + b * c = " << a + b * c << endl;
    cout << "a + d = " << a + d << endl;
    cout << "6/3 = " << Fraction(6, 3) << endl;
    cout << "a == c: " << (a == c ? "yes" : "no") << endl;
    cout << "a == b: " << (a == b ? "yes" : "no") << endl;
    cout << "a is still " << a << endl;
    cout << "a - b = " << a - b << endl;
    return 0;
}