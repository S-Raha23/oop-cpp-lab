# oop-cpp-lab

Exercises and small programs from my 20-day object-oriented C++ course. Not a product — a work log, one folder per lesson.

**Build and test a day:** `bash dayNN/check.sh` (compiles with `g++ -std=c++17 -Wall`, runs, compares with `expected_output.txt`)
**Structure:** `dayNN/<exercise>.cpp` is my solution · `check.sh` + `expected_output.txt` are the course's tests · `demos/` are the lesson's example programs · `breakit/` is the deliberately-broken version I predicted, ran and fixed.

| Day | Topic | Exercise |
|---|---|---|
| 01 | classes vs struct + free functions | `Rectangle` |
| 02 | constructors, overloading, default args, initializer list, destructor order | `Rectangle` v2 |
| 03 | encapsulation: private data, validating setters | `Student` |
| 04 | `this`, const methods, static members, method chaining | `Student` with live count + roll numbers |
| 05 | inheritance, protected, base-ctor chaining, build/destroy order | `Person` → `Student`, `Teacher` |
| 06 | multilevel inheritance, ctor chaining, overriding vs hiding, access modes, diamond | `Vehicle` → `Car` → `SportsCar` |
| 07 | function and operator overloading, `friend` stream output | `Fraction` with `+ * == <<` and auto-simplify |
| 08 | runtime polymorphism: virtual, override, vtable, virtual destructor | `Shape` → `Circle`, `Rectangle`, `Triangle` in one `vector<Shape*>` loop |
| 09 | abstraction: pure virtual functions, abstract classes, interfaces | `PaymentMethod` interface → `Upi`, `Card`, `Cash` behind one `processPayment` |
