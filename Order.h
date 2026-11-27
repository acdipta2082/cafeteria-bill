// Order.h
// Keeps the items a student buys and works out the bill.
#ifndef ORDER_H
#define ORDER_H

#include <string>
#include <vector>

struct Item {
    std::string name;
    double price;
    int quantity;
};

class Order {
public:
    void addItem(const std::string& name, double price, int quantity) {
        items.push_back({name, price, quantity});
    }

    double subtotal() const {
        double sum = 0;
        for (const Item& item : items) sum += item.price * item.quantity;
        return sum;
    }

    // Rule: more than 500 Tk gets 10% off
    double discount() const {
        return subtotal() > 500 ? subtotal() * 0.10 : 0;
    }

    double total() const {
        return subtotal() - discount();
    }

private:
    std::vector<Item> items;
};

#endif
