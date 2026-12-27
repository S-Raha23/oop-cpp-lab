// warm-up check: two doubles vs two ints
#include<bits/stdc++.h>
using namespace std;
class RectD { public: double length, breadth; };
class RectI { public: int length, breadth; };
int main() {
    cout << "sizeof(double) = " << sizeof(double) << "\n";
    cout << "sizeof(RectD)  = " << sizeof(RectD)  << "  (two doubles)\n";
    cout << "sizeof(RectI)  = " << sizeof(RectI)  << "  (two ints, Day 1 demo)\n";
}
