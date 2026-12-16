#pragma once
#include <regex>
#include <string>
#include <utility>
#include "interfaces/IPaymentMethod.h"

class PayPalPayment : public IPaymentMethod {
    std::string email_;

public:
    explicit PayPalPayment(std::string email) : email_(std::move(email)) {}

    // OOP - POLIMORFIZMAS: tikrina el. pašto formatą.
    bool pay(double amount) override {
        static const std::regex pattern(R"([^@\s]+@[^@\s.]+(\.[^@\s.]+)+)");
        return amount > 0 && std::regex_match(email_, pattern);
    }
    std::string getName() const override { return "PayPal"; }
};
