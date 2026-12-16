#pragma once
#include "Orders/OrderItem.h"

// Vienos eilutės sumos - to reikia ReceiptPrinter.
// SOLID - I: čekiui reikia tik eilučių sumų.
class ILinePricer {
public:
    virtual ~ILinePricer() = default;
    virtual double lineTotal(const OrderItem& item) const = 0;
    virtual double lineShipping(const OrderItem& item) const = 0;
};
