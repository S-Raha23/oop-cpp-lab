// Warm-up W1: a constructor whose parameter type does NOT match the member
#include <bits/stdc++.h>
using namespace std;
class Student {
public:
    string name; int age; double marks;
    Student(string n, int a, int m) : name(n), age(a), marks(m) {}   // m is int!
};
int main() {
    Student s("Asha", 20, 85.5);
    cout << s.name << " " << s.age << " " << s.marks << endl;
}
