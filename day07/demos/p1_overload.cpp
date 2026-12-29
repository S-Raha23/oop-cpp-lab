#include <bits/stdc++.h>
using namespace std;

void show(int a, int b)       { cout << "int version" << endl; }
void show(double a, double b) { cout << "double version" << endl; }

int main() {
    show(2, 3);        // line A
    show(2.5, 3.5);    // line B
    show(2, 3.5);      // line C
    return 0;
}
