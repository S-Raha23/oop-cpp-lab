// OOP Day 4 exercise — Student with this->, const getters, static counter, chaining
// YOU write: the class Student (above main) and the function printReport.
// DO NOT change main() — it is the test. Run ./check.sh when done.
#include <bits/stdc++.h>
using namespace std;

class Student{
    private:
        string name;  int rollNo;  double marks;
        static int count; 
        static int nextRoll;
    public:
        Student(string name, double marks){
            this->name=name;
            this->marks=marks;
            count++;
            this->rollNo=nextRoll;
            nextRoll++;
            cout<<"+ "<<name<<" (roll "<<rollNo<<") joined, count = "<<count<<endl;

        }

        string getName() const{
            return name;
        }

        int getRoll() const{
            return rollNo;
        }
        double getMarks() const{
            return marks;
        }

        Student& setMarks(double marks){
            if(marks<0 || marks>100){
                cout<< "Invalid marks: "<<marks<<endl;
                return *this;
            }

            this->marks=marks;
            return *this;
        }

        static int getStudentCount(){
            return count;
        }
        ~Student(){
            count--;
            cout<<"- "<<name<<" left, count = "<<count<<endl;
        }
};
// ---------------- class Student (write it here) ----------------
// private data:
//   string name;  int rollNo;  double marks;
//   static int count;      -> how many Students are ALIVE right now
//   static int nextRoll;   -> next roll number to hand out (starts at 1, never goes down)
//
// public:
//   Student(string name, double marks)
//       - parameters MUST be called name and marks (same as the members) -> use this->
//       - rollNo = the current nextRoll, then nextRoll goes up by 1
//       - count goes up by 1
//       - prints:  + Asha (roll 1) joined, count = 1
//   ~Student()
//       - count goes down by 1
//       - prints:  - Asha left, count = 0
//   getName(), getRoll(), getMarks()     -> getters, all const
//   setMarks(double marks)
//       - accepts 0..100; anything else prints   Invalid marks: 150   and keeps the old value
//       - returns the object itself so calls can be chained: s.setMarks(90).setMarks(70)
//   static getStudentCount()             -> returns count
//
// after the class: define the two static members (both start where?)
int Student::count=0;
int Student::nextRoll=1;
// ---------------- printReport (write it here) ----------------
// void printReport(const Student& s)  -> prints:  Roll 2: Ravi, marks 90
// (it gets a const Student& — think about which methods it is allowed to call)
void printReport(const Student& s){
    cout<<"Roll "<<s.getRoll()<<": "<<s.getName()<<", marks "<<s.getMarks()<<endl;
}

// ---------------- test — do not change ----------------
int main() {
    cout << "start: " << Student::getStudentCount() << endl;
    Student a("Asha", 82);
    {
        Student b("Ravi", 74);
        b.setMarks(90).setMarks(150);      // second call must be rejected
        printReport(b);
        cout << "in block: " << Student::getStudentCount() << endl;
    }
    Student c("Meera", 65);
    printReport(a);
    printReport(c);
    cout << "end: " << Student::getStudentCount() << endl;
    return 0;
}
