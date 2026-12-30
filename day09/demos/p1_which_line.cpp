// Prediction 1: which of the lines A, B, C gives a compile error?
#include <bits/stdc++.h>
using namespace std;

class Exporter {
public:
    virtual void open() = 0;
    virtual void save() = 0;
    virtual ~Exporter() = default;
};

class PdfExporter : public Exporter {      // A: save() is never written
public:
    void open() override { cout << "pdf open" << endl; }
};

int main() {
    Exporter* e = nullptr;                 // B
    PdfExporter p;                         // C
}
