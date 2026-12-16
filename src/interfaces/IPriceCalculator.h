#pragma once
#include "Orders/Order.h"
#include "interfaces/IDiscountStrategy.h"

// Viso užsakymo suma - to reikia OrderService.
// SOLID - I: atskirta nuo ILinePricer, servisui reikia tik bendros sumos.
class IPriceCalculator {
public:
    virtual ~IPriceCalculator() = default;
    virtual double calculate(const Order& order, const IDiscountStrategy& discount) const = 0;
};
