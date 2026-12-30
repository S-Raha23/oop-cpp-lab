// Prediction 2: does this compile? If yes, what does it print?
#include <bits/stdc++.h>
using namespace std;

class Report {
public:
    Report() { cout << "Report ctor" << endl; }
    virtual void body() const = 0;
    void print() const { cout << "[start]" << endl; body(); cout << "[end]" << endl; }
    virtual ~Report() = default;
};

class Sales : public Report {
public:
    void body() const override { cout << "sales: 10" << endl; }
};

int main() {
    Sales s;
    s.print();
}
