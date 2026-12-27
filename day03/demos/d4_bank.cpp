// Demo 4: BankAccount — no setBalance at all. Only deposit / withdraw can change it.
#include <bits/stdc++.h>
using namespace std;
class BankAccount {
private:
    string owner;
    double balance;
public:
    BankAccount(string o) : owner(o), balance(0) {}
    double getBalance() { return balance; }          // read-only from outside
    void deposit(double amt) {
        if (amt <= 0) { cout << "deposit refused\n"; return; }
        balance += amt;
        cout << "deposited " << amt << " -> " << balance << endl;
    }
    void withdraw(double amt) {
        if (amt <= 0 || amt > balance) { cout << "withdraw " << amt << " refused\n"; return; }
        balance -= amt;
        cout << "withdrew " << amt << " -> " << balance << endl;
    }
};
int main() {
    BankAccount acc("Asha");
    acc.deposit(500);
    acc.withdraw(800);            // P3
    acc.withdraw(200);
    cout << "final = " << acc.getBalance() << endl;
}
