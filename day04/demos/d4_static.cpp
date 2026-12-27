// Day 4 demo 4 — static: one shared counter for the whole class
#include <bits/stdc++.h>
using namespace std;

class Player {
    string name;            // every Player has its OWN name
    static int online;      // ONE number shared by ALL Players (declared here...)
public:
    Player(string n) : name(n) {
        online++;
        cout << "+ " << name << " joined, online = " << online << endl;
    }
    ~Player() {
        online--;
        cout << "- " << name << " left, online = " << online << endl;
    }
    static int getOnline() { return online; }   // static method: no object needed
};

int Player::online = 0;     // ...and DEFINED here, outside the class, exactly once

int main() {
    cout << "start: " << Player::getOnline() << endl;   // called on the CLASS
    Player a("Asha");
    {
        Player b("Ravi");
        Player c("Meera");
        cout << "in block: " << Player::getOnline() << endl;
    }
    cout << "after block: " << Player::getOnline() << endl;
    return 0;
}
