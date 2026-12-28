// P4: the diamond — Intern is a Student AND an Employee, both are Persons
#include <bits/stdc++.h>
using namespace std;

class Person   { public: string name = "Ravi"; };
class Student  : public Person { };
class Employee : public Person { };
class Intern   : public Student, public Employee { };   // multiple inheritance

int main() {
    Intern i;
    cout << "Person size: " << sizeof(Person) << ", Intern size: " << sizeof(Intern) << endl;
    cout << i.Student::name << endl;   // naming the path works
    cout << i.name << endl;            // line X: does this compile?
    return 0;
}
