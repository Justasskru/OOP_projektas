#pragma once
#include <string>

class Order;

// OOP - ABSTRAKCIJA: bendra nuolaidų sąsaja.
// SOLID - O: nauja nuolaida yra nauja klasė, skaičiuoklė nesikeičia.
class IDiscountStrategy {
public:
    virtual ~IDiscountStrategy() = default;

   virtual double apply(double total, const Order& order) const = 0;
    virtual std::string getName() const = 0;

};