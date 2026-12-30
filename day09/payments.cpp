// OOP Day 9 exercise: one checkout, many ways to pay
// Write the classes and the function ABOVE main. Do not change main.
//
// PaymentMethod  (interface: no data, no bodies except the destructor)
//   pay(double amount)       pure virtual, returns bool (true = paid)
//   refund(double amount)    pure virtual, returns void
//   virtual destructor       = default
//
// Upi : public PaymentMethod           private: string id; double balance;
//   Upi(string id, double balance)
//   pay      amount > balance  -> prints "UPI <id>: not enough balance", returns false
//            otherwise         -> balance goes down, prints "UPI <id>: paid <amount>", returns true
//   refund   balance goes up, prints "UPI <id>: refunded <amount>"
//
// Card : public PaymentMethod          private: string number; double limit; double used;
//   Card(string number, double limit)      used starts at 0
//   pay      used + amount > limit  -> prints "Card ****<last 4 digits>: over the limit", returns false
//            otherwise              -> used goes up, prints "Card ****<last 4 digits>: paid <amount>", returns true
//   refund   used goes down, prints "Card ****<last 4 digits>: refunded <amount>"
//
// Cash : public PaymentMethod          no data
//   pay      prints "Cash: paid <amount>", returns true
//   refund   prints "Cash: refunded <amount>"
//
// void processPayment(PaymentMethod* method, double amount)
//   calls pay(), then prints "  order confirmed" or "  order cancelled"
//
// Rules: write `override` on every pay() and refund() in the children.
// processPayment must not ask "is this a Card?". It only knows PaymentMethod.
// Run:  bash check.sh

#include <bits/stdc++.h>
using namespace std;

// ---- your code here ----

class PaymentMethod {
public:
    virtual bool pay(double amount) = 0;
    virtual void refund(double amount) = 0;
    virtual ~PaymentMethod() = default;
};

class Upi : public PaymentMethod {
private:
    string id;
    double balance;

public:
    Upi(string id, double balance)
        : id(id), balance(balance) {}

    bool pay(double amount) override {
        if (amount > balance) {
            cout << "UPI " << id << ": not enough balance" << endl;
            return false;
        }

        balance -= amount;
        cout << "UPI " << id << ": paid " << amount << endl;
        return true;
    }

    void refund(double amount) override {
        balance += amount;
        cout << "UPI " << id << ": refunded " << amount << endl;
    }
};

class Card : public PaymentMethod {
private:
    string number;
    double limit;
    double used;

public:
    Card(string number, double limit)
        : number(number), limit(limit), used(0) {}

    bool pay(double amount) override {
        string last4 = number.substr(number.size() - 4);

        if (used + amount > limit) {
            cout << "Card ****" << last4 << ": over the limit" << endl;
            return false;
        }

        used += amount;
        cout << "Card ****" << last4 << ": paid " << amount << endl;
        return true;
    }

    void refund(double amount) override {
        used -= amount;
        string last4 = number.substr(number.size() - 4);
        cout << "Card ****" << last4 << ": refunded " << amount << endl;
    }
};

class Cash : public PaymentMethod {
public:
    bool pay(double amount) override {
        cout << "Cash: paid " << amount << endl;
        return true;
    }

    void refund(double amount) override {
        cout << "Cash: refunded " << amount << endl;
    }
};

void processPayment(PaymentMethod* method, double amount) {
    if (method->pay(amount)) {
        cout << "  order confirmed" << endl;
    } else {
        cout << "  order cancelled" << endl;
    }
}

// ---- do not change below ----
int main() {
    cout << fixed << setprecision(2);
    PaymentMethod* upi = new Upi("asha@upi", 500);
    PaymentMethod* card = new Card("4111222233334444", 1000);
    PaymentMethod* cash = new Cash();

    processPayment(upi, 300);
    processPayment(upi, 300);
    upi->refund(300);
    processPayment(upi, 450);
    cout << "---" << endl;
    processPayment(card, 800);
    processPayment(card, 300);
    card->refund(200);
    processPayment(card, 300);
    cout << "---" << endl;
    processPayment(cash, 50);
    cash->refund(20);

    delete upi;
    delete card;
    delete cash;
    return 0;
}