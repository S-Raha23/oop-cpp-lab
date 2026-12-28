// The fix for hiding: bring the parent's print overloads back with `using`
#include <bits/stdc++.h>
using namespace std;

class Printer {
public:
    void print() const         { cout << "Printer: blank page" << endl; }
    void print(string s) const { cout << "Printer: " << s << endl; }
};

class ColorPrinter : public Printer {
public:
    using Printer::print;   // "all of Printer's print()s are visible here too"
    void print() const { cout << "ColorPrinter: blank page in color" << endl; }
};

int main() {
    ColorPrinter c;
    c.print();          // ColorPrinter's own (it still wins for no-arg)
    c.print("hello");   // now finds Printer::print(string)
    return 0;
}
