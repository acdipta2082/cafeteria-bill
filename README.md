# Cafeteria Bill (CSE 3206 Lab 6)

A small C++ program: pick items, get 10% off over 500 Tk, pay by cash or card.

- Strategy pattern: `CashPayment`, `CardPayment`
- Factory pattern: `PaymentFactory`

Run:   g++ -std=c++17 main.cpp -o cafeteria && ./cafeteria
Test:  g++ -std=c++17 test.cpp -lgtest -lgtest_main -pthread -o tests && ./tests
(On Mac add: -I/opt/homebrew/include -L/opt/homebrew/lib)
