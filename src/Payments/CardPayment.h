#pragma once
#include <algorithm>
#include <cctype>
#include <string>
#include <utility>
#include "interfaces/IPaymentMethod.h"

// OOP - ABSTRAKCIJOS REALIZACIJA: IPaymentMethod kortelei.
class CardPayment : public IPaymentMethod {
    std::string number_;

public:
    explicit CardPayment(std::string number) : number_(std::move(number)) {
        number_.erase(std::remove(number_.begin(), number_.end(), ' '), number_.end());
    }

    // OOP - POLIMORFIZMAS: tikrina kortelės numerį.
    bool pay(double amount) override {
        return amount > 0 && number_.size() == 16 &&
               std::all_of(number_.begin(), number_.end(),
                           [](unsigned char c) { return std::isdigit(c) != 0; });
    }
    std::string getName() const override { return "Banko kortelė"; }
};
