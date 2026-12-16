#pragma once
#include <iomanip>
#include <sstream>
#include <string>
#include "interfaces/IPaymentMethod.h"

class CashPayment : public IPaymentMethod {
    double tendered_;
    double change_ = 0.0;

public:
    explicit CashPayment(double tendered) : tendered_(tendered) {}

    // OOP - POLIMORFIZMAS: tikrina, ar pakanka grynųjų.
    bool pay(double amount) override {
        const double tolerance = 0.005;           // double apvalinimo paklaida
        if (amount <= 0 || tendered_ + tolerance < amount) return false;
        change_ = tendered_ > amount ? tendered_ - amount : 0.0;
        return true;
    }
    std::string getDetails() const override {
        std::ostringstream text;
        text << std::fixed << std::setprecision(2) << "Grąža: " << change_ << " EUR";
        return text.str();
    }
    std::string getName() const override { return "Grynieji"; }
};
