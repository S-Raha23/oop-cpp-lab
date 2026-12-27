// OOP Day 5 exercise — Person → Student, Teacher
// Write the three classes ABOVE main. Do not change main.
//
// Person  (base)
//   protected: string name; int age;
//   Person(string name, int age)      prints  "Person ctor: <name>"
//   ~Person()                         prints  "Person dtor: <name>"
//   void display() const              prints  "Name: <name> | Age: <age>"
//
// Student : public Person
//   private: int rollNo; double marks;
//   Student(string name, int age, int rollNo, double marks)
//        builds its Person part with ": Person(...)"  then prints "Student ctor: <name>"
//   ~Student()                        prints  "Student dtor: <name>"
//   void display() const              calls Person::display(), then prints "Roll: <rollNo> | Marks: <marks>"
//
// Teacher : public Person
//   private: string subject; double salary;
//   Teacher(string name, int age, string subject, double salary)   ": Person(...)", then "Teacher ctor: <name>"
//   ~Teacher()                        prints  "Teacher dtor: <name>"
//   void display() const              calls Person::display(), then prints "Subject: <subject> | Salary: <salary>"
//
// Rules the checker tests: name/age declared ONCE (in Person only), protected;
// child members private; display() const everywhere; both children use ": Person(" and "Person::display()".
//
// Before running: predict the order of the last 4 lines (the destructors).
// Run:  ./check.sh

#include <bits/stdc++.h>
using namespace std;

// ---- your classes here ----
class Person {
protected:
    string name;
    int age;

public:
    Person(string name, int age) : name(name), age(age) {
        cout << "Person ctor: " << name << endl;
    }

    ~Person() {
        cout << "Person dtor: " << name << endl;
    }

    void display() const {
        cout << "Name: " << name << " | Age: " << age << endl;
    }
};

class Student : public Person {
private:
    int rollNo;
    double marks;

public:
    Student(string name, int age, int rollNo, double marks)
        : Person(name, age), rollNo(rollNo), marks(marks) {
        cout << "Student ctor: " << name << endl;
    }

    ~Student() {
        cout << "Student dtor: " << name << endl;
    }

    void display() const {
        Person::display();
        cout << "Roll: " << rollNo << " | Marks: " << marks << endl;
    }
};

class Teacher : public Person {
private:
    string subject;
    double salary;

public:
    Teacher(string name, int age, string subject, double salary)
        : Person(name, age), subject(subject), salary(salary) {
        cout << "Teacher ctor: " << name << endl;
    }

    ~Teacher() {
        cout << "Teacher dtor: " << name << endl;
    }

    void display() const {
        Person::display();
        cout << "Subject: " << subject << " | Salary: " << salary << endl;
    }
};

// ---- do not change below ----
int main() {
    Student s("Asha", 20, 101, 88.5);
    Teacher t("Mr. Rao", 45, "Physics", 55000);
    cout << "---" << endl;
    s.display();
    t.display();
    cout << "---" << endl;
    return 0;
}