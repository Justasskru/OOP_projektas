#include "OrderPriceCalculator.h"
#include "interfaces/IShippable.h"

double OrderPriceCalculator::lineTotal(const OrderItem& item) const {
    return item.getProduct().getPrice() * item.getQuantity();
}

double OrderPriceCalculator::lineShipping(const OrderItem& item) const {
    const auto* shippable = dynamic_cast<const IShippable*>(&item.getProduct());
    return shippable ? shippable->calculateShippingCost() * item.getQuantity() : 0.0;
}

double OrderPriceCalculator::calculate(const Order& order, const IDiscountStrategy& discount) const {
    double subtotal = 0.0;
    double shipping = 0.0;
    for (const auto& item : order.getItems()) {
        subtotal += lineTotal(item);
        shipping += lineShipping(item);
    }
    // nuolaida taikoma prekėms, ne pristatymui
    // OOP - POLIMORFIZMAS: apply() priklauso nuo pasirinktos nuolaidos.
    return discount.apply(subtotal, order) + shipping;
}
