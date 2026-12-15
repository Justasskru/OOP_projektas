#pragma once
#include "Orders/Order.h"
#include "interfaces/IDiscountStrategy.h"

// Viso užsakymo suma - to reikia OrderService.
class IPriceCalculator {
public:
    virtual ~IPriceCalculator() = default;
    virtual double calculate(const Order& order, const IDiscountStrategy& discount) const = 0;
};
