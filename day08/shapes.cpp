// OOP Day 8 exercise: one loop, many shapes
// Write the classes and the 3 functions ABOVE main. Do not change main.
//
// Shape  (base)
//   virtual double area() const        returns 0
//   virtual void draw() const          prints "Some shape"
//   virtual destructor                 prints "Shape dtor"
//
// Circle : public Shape                private: double radius;
//   Circle(double radius)
//   area()                             pi * r * r   (pi = acos(-1))
//   draw()                             prints "Circle, radius <radius>"
//   destructor                         prints "Circle dtor"
//
// Rectangle : public Shape             private: double width, height;
//   Rectangle(double width, double height)
//   draw()                             prints "Rectangle, <width> x <height>"
//   destructor                         prints "Rectangle dtor"
//
// Triangle : public Shape              private: double base, height;
//   Triangle(double base, double height)
//   draw()                             prints "Triangle, base <base>, height <height>"
//   destructor                         prints "Triangle dtor"
//
// void printAll(const vector<Shape*>& shapes)      ONE loop: draw() each shape, then print "  area = <area>"
// double totalArea(const vector<Shape*>& shapes)   the sum of all areas
// void freeAll(vector<Shape*>& shapes)             delete every shape, then empty the vector
//
// Rules: write `override` on every area() and draw() in the children.
// The 3 functions must not ask "is this a Circle?". They only know Shape.
// Run:  bash check.sh

#include <bits/stdc++.h>
using namespace std;

// ---- your code here ----

class Shape {
public:
    virtual double area() const {
        return 0;
    }

    virtual void draw() const {
        cout << "Some shape" << endl;
    }

    virtual ~Shape() {
        cout << "Shape dtor" << endl;
    }
};

class Circle : public Shape {
private:
    double radius;

public:
    Circle(double radius) : radius(radius) {}

    double area() const override {
        return acos(-1) * radius * radius;
    }

    void draw() const override {
        cout << "Circle, radius " << radius << endl;
    }

    ~Circle() override {
        cout << "Circle dtor" << endl;
    }
};

class Rectangle : public Shape {
private:
    double width, height;

public:
    Rectangle(double width, double height)
        : width(width), height(height) {}

    double area() const override {
        return width * height;
    }

    void draw() const override {
        cout << "Rectangle, " << width << " x " << height << endl;
    }

    ~Rectangle() override {
        cout << "Rectangle dtor" << endl;
    }
};

class Triangle : public Shape {
private:
    double base, height;

public:
    Triangle(double base, double height)
        : base(base), height(height) {}

    double area() const override {
        return 0.5 * base * height;
    }

    void draw() const override {
        cout << "Triangle, base " << base
             << ", height " << height << endl;
    }

    ~Triangle() override {
        cout << "Triangle dtor" << endl;
    }
};

void printAll(const vector<Shape*>& shapes) {
    for (Shape* s : shapes) {
        s->draw();
        cout << "  area = " << s->area() << endl;
    }
}

double totalArea(const vector<Shape*>& shapes) {
    double total = 0;

    for (Shape* s : shapes) {
        total += s->area();
    }

    return total;
}

void freeAll(vector<Shape*>& shapes) {
    for (Shape* s : shapes) {
        delete s;
    }

    shapes.clear();
}

// ---- do not change below ----
int main() {
    cout << fixed << setprecision(2);
    vector<Shape*> shapes;
    shapes.push_back(new Circle(2));
    shapes.push_back(new Rectangle(3, 4));
    shapes.push_back(new Triangle(6, 5));
    printAll(shapes);
    cout << "total = " << totalArea(shapes) << endl;
    cout << "---" << endl;
    freeAll(shapes);
    cout << "left in vector: " << shapes.size() << endl;
    return 0;
}