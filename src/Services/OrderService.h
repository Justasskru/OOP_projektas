#pragma once
#include "interfaces/IOrderRepository.h"
#include "interfaces/IPaymentMethod.h"
#include "interfaces/IPriceCalculator.h"

// Koordinuoja užsakymo pateikimą; dirba tik per sąsajas.
class OrderService {
    IOrderRepository& repository_;
    const IPriceCalculator& calculator_;

public:
    // DEPENDENCY INJECTION: priklausomybės paduodamos per konstruktorių.
    // SOLID - D: priimamos sąsajos, ne konkrečios klasės.
    OrderService(IOrderRepository& repository, const IPriceCalculator& calculator)
        : repository_(repository), calculator_(calculator) {}

    // false, jei krepšelis tuščias arba mokėjimas nepavyko
    bool checkout(Order& order, IPaymentMethod& payment, const IDiscountStrategy& discount) {
        if (order.isEmpty()) return false;
        // OOP - POLIMORFIZMAS: pay() veikia skirtingai kortelei, PayPal ir gryniesiems.
        if (!payment.pay(calculator_.calculate(order, discount))) return false;
        repository_.save(order);
        return true;
    }
};
