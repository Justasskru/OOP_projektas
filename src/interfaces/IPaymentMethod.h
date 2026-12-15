#pragma once
#include <string>

class IPaymentMethod {
public:
    virtual ~IPaymentMethod() = default;
    virtual bool pay(double amount) = 0;          // mokėjimas tik imituojamas
    virtual std::string getName() const = 0;
    // papildoma informacija po sėkmingo mokėjimo (pvz., grąža)
    virtual std::string getDetails() const { return ""; }
};
