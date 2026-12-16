#pragma once
#include <iostream>
#include <string>
#include "Orders/Order.h"
#include "interfaces/ILinePricer.h"

// Tik spausdina čekį.
// SOLID - S: tik suformuoja čekį.
class ReceiptPrinter {
    const ILinePricer& pricer_;
    std::ostream& out_;

public:
    explicit ReceiptPrinter(const ILinePricer& pricer, std::ostream& out = std::cout)
        : pricer_(pricer), out_(out) {}

    void print(const Order& order, const std::string& discountName, double total,
               const std::string& paymentName) const;
};
