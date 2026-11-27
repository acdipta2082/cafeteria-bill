// test.cpp
// Unit tests with Google Test.
#include <gtest/gtest.h>
#include "Order.h"
#include "Payment.h"

TEST(OrderTest, SmallOrderNoDiscount) {
    Order order;
    order.addItem("Rice", 20, 2);            // 40
    order.addItem("Curry", 50, 1);           // 50
    EXPECT_EQ(order.total(), 90);
}

TEST(OrderTest, BigOrderGets10Percent) {
    Order order;
    order.addItem("Set Menu", 300, 2);       // 600 -> 10% off = 540
    EXPECT_EQ(order.discount(), 60);
    EXPECT_EQ(order.total(), 540);
}

TEST(OrderTest, Exactly500NoDiscount) {      // edge case
    Order order;
    order.addItem("Curry", 50, 10);          // 500
    EXPECT_EQ(order.discount(), 0);
}

TEST(PaymentTest, CashAlwaysPays) {
    CashPayment cash;
    EXPECT_TRUE(cash.pay(999));
}

TEST(PaymentTest, CardReducesBalance) {
    CardPayment card(1000);
    EXPECT_TRUE(card.pay(300));
    EXPECT_EQ(card.getBalance(), 700);
}

TEST(PaymentTest, CardFailsIfBalanceLow) {
    CardPayment card(100);
    EXPECT_FALSE(card.pay(300));
    EXPECT_EQ(card.getBalance(), 100);       // balance not changed
}

TEST(FactoryTest, MakesCorrectType) {
    EXPECT_EQ(PaymentFactory::create("cash")->name(), "Cash");
    EXPECT_EQ(PaymentFactory::create("card")->name(), "Card");
    EXPECT_EQ(PaymentFactory::create("bitcoin"), nullptr);
}
