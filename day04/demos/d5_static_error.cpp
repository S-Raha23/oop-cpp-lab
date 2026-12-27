// Day 4 demo 5 — a static method has no `this`, so it cannot see per-object data
// This file DOES NOT compile on purpose.
#include <bits/stdc++.h>
using namespace std;

class Player {
    string name;
    static int online;
public:
    static void show() { cout << name << endl; }   // whose name?? there is no object
};
int Player::online = 0;

int main() { Player::show(); return 0; }
