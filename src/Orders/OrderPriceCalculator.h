#pragma once
#include "interfaces/ILinePricer.h"
#include "interfaces/IPriceCalculator.h"

// Atsakinga tik už kainų skaičiavimą.
// SOLID - S: atsakinga tik už kainų skaičiavimą.
class OrderPriceCalculator : public IPriceCalculator, public ILinePricer {
public:
    double lineTotal(const OrderItem& item) const override;
    double lineShipping(const OrderItem& item) const override;   // 0, jei prekė nesiunčiama
    double calculate(const Order& order, const IDiscountStrategy& discount) const override;
};
