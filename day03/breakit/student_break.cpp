// OOP Day 3 exercise — YOUR code goes here. Use Day 1–3 ideas only.
//
// class Student — ALL data private:  string name;  int age;  double marks;
//
//   1. Constructor Student(name, age, marks)
//        - parameter types must MATCH the members (your warm-up weak spot!)
//        - name and age go in the initializer list
//        - marks must pass the SAME check as setMarks; if invalid it prints
//              invalid marks -5
//          and marks stays 0   (hint: what is marks before your check runs?)
//   2. Getters: getName(), getAge(), getMarks()
//   3. setMarks(m) ONLY — valid range 0..100; otherwise print "invalid marks <m>"
//      and keep the old value.  NO setName, NO setAge (fixed after creation).
//   4. getGrade() returns a char:  >= 90 'A',  >= 75 'B',  >= 50 'C',  else 'F'
//   5. display() prints exactly:
//          Asha | age 20 | marks 85.5 | grade B
//
// In main(), in this order:
//   - s1 = ("Asha", 20, 85.5), display
//   - s1.setMarks(150)            then  s1.setMarks(92), display
//   - s2 = ("Ravi", 19, -5), display
//   - print exactly:   Ravi has 0     (use s2's getters, not the words typed by hand)
//
// Predict the full output BEFORE you run. Then check with:  bash check.sh
#include<bits/stdc++.h>
using namespace std;

// TODO: class Student
class Student{
    private:
        string name;
        int age;
        double marks;
    public:
        
        Student(string n,int a, double m): name(n),age(a){
            if(m<0 || m>100){
                cout<<"invalid marks "<<m<<endl;
                marks=0;
                return;
            }
            marks=m;
        }

        string getName(){return name;}
        int getAge(){return age;}
        double getMarks(){return marks;}

        void setMarks(double m){
            if(m<0 || m>100){
                cout<<"invalid marks "<<m<<endl;
                return;
            }
            marks=m;
        }

        char getGrade(){
            if(marks>=90) return 'A';
            else if(marks>=75) return 'B';
            else if(marks>=50) return 'C';
            else return 'F';
        }

        void display(){
            cout<<name<<" | age "<<age<<" | marks "<<marks<<" | grade "<<getGrade()<<endl;
        }

};
int main() {
    // TODO
    Student s1("Asha", 20, 85.5);
    s1.display();
    s1.setMarks(150);
    s1.setMarks(92);
    s1.display();

    Student s2("Ravi", 19, -5);
    s2.marks = 150;
    s2.display();
    cout<<s2.getName()<<" has "<<s2.getMarks()<<endl;
}
