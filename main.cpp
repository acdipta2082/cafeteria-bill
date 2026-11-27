// main.cpp
// Cafeteria Bill: pick items, see the bill, and pay.
#include <iostream>
#include "Order.h"
#include "Payment.h"

int main() {
    std::string names[]  = {"Water", "Rice", "Curry", "Set Menu"};
    double      prices[] = {30, 20, 50, 300};

    std::cout << "=== RUET Cafeteria ===\n";
    for (int i = 0; i < 4; i++)
        std::cout << i + 1 << ". " << names[i] << " - " << prices[i] << " Tk\n";

    Order order;
    int number, quantity;
    while (true) {
        std::cout << "Item number (0 to finish): ";
        std::cin >> number;
        if (number == 0) break;
        if (number < 1 || number > 4) { std::cout << "Wrong item number.\n"; continue; }
        std::cout << "Quantity: ";
        std::cin >> quantity;
        order.addItem(names[number - 1], prices[number - 1], quantity);
    }

    std::cout << "Subtotal: " << order.subtotal() << " Tk\n";
    std::cout << "Discount: " << order.discount() << " Tk\n";
    std::cout << "Total   : " << order.total() << " Tk\n";

    std::string type;
    std::cout << "Pay by (cash/card): ";
    std::cin >> type;

    std::unique_ptr<Payment> payment = PaymentFactory::create(type);   // Factory
    if (!payment) { std::cout << "Unknown payment type.\n"; return 0; }

    if (payment->pay(order.total()))                                    // Strategy
        std::cout << "Paid by " << payment->name() << ". Thank you!\n";
    else
        std::cout << "Payment failed: not enough balance.\n";
    return 0;
}
