// P2: name hiding — the child writes ONE print(); what happens to the parent's OTHER print(string)?
#include <bits/stdc++.h>
using namespace std;

class Printer {
public:
    void print() const         { cout << "Printer: blank page" << endl; }
    void print(string s) const { cout << "Printer: " << s << endl; }
};

class ColorPrinter : public Printer {
public:
    void print() const { cout << "ColorPrinter: blank page in color" << endl; }
};

int main() {
    ColorPrinter c;
    c.print();                   // line A
    c.print("hello");            // line B
    c.Printer::print("hello");   // line C
    return 0;
}
