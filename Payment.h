// Payment.h
// STRATEGY pattern: each way of paying is its own class with pay().
// FACTORY pattern : PaymentFactory makes the right payment object.
#ifndef PAYMENT_H
#define PAYMENT_H

#include <memory>
#include <string>

// ----- Strategy (the common interface) -----
class Payment {
public:
    virtual ~Payment() = default;
    virtual bool pay(double amount) = 0;     // true = payment done
    virtual std::string name() const = 0;
};

// ----- Strategy 1: Cash -----
class CashPayment : public Payment {
public:
    bool pay(double amount) override { return true; }   // cash is always accepted
    std::string name() const override { return "Cash"; }
};

// ----- Strategy 2: Card -----
class CardPayment : public Payment {
public:
    explicit CardPayment(double balance = 1000) : balance(balance) {}
    bool pay(double amount) override {
        if (amount > balance) return false;  // not enough money
        balance -= amount;
        return true;
    }
    std::string name() const override { return "Card"; }
    double getBalance() const { return balance; }
private:
    double balance;
};

// ----- Factory -----
class PaymentFactory {
public:
    static std::unique_ptr<Payment> create(const std::string& type) {
        if (type == "cash") return std::make_unique<CashPayment>();
        if (type == "card") return std::make_unique<CardPayment>();
        return nullptr;                       // unknown type
    }
};

#endif
