// OOP Day 6 exercise — a 3-level chain: Vehicle → Car → SportsCar
// Write the three classes ABOVE main. Do not change main.
//
// Vehicle  (base)
//   protected: string brand; int wheels;
//   Vehicle(string brand, int wheels)   prints "Vehicle ctor: <brand>"
//   ~Vehicle()                          prints "Vehicle dtor: <brand>"
//   void describe() const               prints "Vehicle: <brand>, <wheels> wheels"
//
// Car : public Vehicle
//   protected: int doors;
//   Car(string brand, int doors)        builds its Vehicle part with 4 wheels, then prints "Car ctor: <brand>"
//   ~Car()                              prints "Car dtor: <brand>"
//   void describe() const               OVERRIDES: calls Vehicle::describe(), then prints "Car: <doors> doors"
//
// SportsCar : public Car               (its parent is Car — NOT Vehicle)
//   private: int topSpeed;
//   SportsCar(string brand, int doors, int topSpeed)   builds its Car part, then prints "SportsCar ctor: <brand>"
//   ~SportsCar()                        prints "SportsCar dtor: <brand>"
//   void describe() const               OVERRIDES: calls Car::describe(), then prints "SportsCar: top speed <topSpeed> km/h"
//   void basicInfo() const              skips Car: calls the GRANDPARENT's Vehicle::describe() directly, nothing else
//
// Rules the checker tests: brand/wheels declared once (in Vehicle), protected; topSpeed private;
// SportsCar : public Car; describe() const in all three; Car's ctor uses ": Vehicle(", SportsCar's uses ": Car(";
// Car::describe() and Vehicle::describe() are called by name.
//
// Before running: predict all 5 ctor lines and all 5 dtor lines (two objects!).
// Run:  bash check.sh

#include <bits/stdc++.h>
using namespace std;

// ---- your classes here ----

class Vehicle {
protected:
    string brand;
    int wheels;

public:
    Vehicle(string brand, int wheels) : brand(brand), wheels(wheels) {
        cout << "Vehicle ctor: " << brand << endl;
    }

    virtual ~Vehicle() {
        cout << "Vehicle dtor: " << brand << endl;
    }

    virtual void describe() const {
        cout << "Vehicle: " << brand << ", " << wheels << " wheels" << endl;
    }
};

class Car : public Vehicle {
protected:
    int doors;

public:
    Car(string brand, int doors) : Vehicle(brand, 4), doors(doors) {
        cout << "Car ctor: " << brand << endl;
    }

    ~Car() {
        cout << "Car dtor: " << brand << endl;
    }

    void describe() const override {
        Vehicle::describe();
        cout << "Car: " << doors << " doors" << endl;
    }
};

class SportsCar : public Car {
private:
    int topSpeed;

public:
    SportsCar(string brand, int doors, int topSpeed)
        : Car(brand, doors), topSpeed(topSpeed) {
        cout << "SportsCar ctor: " << brand << endl;
    }

    ~SportsCar() {
        cout << "SportsCar dtor: " << brand << endl;
    }

    void describe() const override {
        Car::describe();
        cout << "SportsCar: top speed " << topSpeed << " km/h" << endl;
    }

    void basicInfo() const {
        Vehicle::describe();
    }
};

// ---- do not change below ----
int main() {
    SportsCar s("Ferrari", 2, 320);
    Car c("Honda", 4);
    cout << "---" << endl;
    s.describe();
    cout << "---" << endl;
    c.describe();
    cout << "---" << endl;
    s.basicInfo();
    cout << "---" << endl;
    return 0;
}