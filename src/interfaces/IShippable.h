#pragma once

// Prekė, kurią reikia pristatyti (tik fizinės prekės).
// SOLID - I: maža sąsaja tik siunčiamoms prekėms,
// skaitmeninė prekė neturi turėti pristatymo metodų.
class IShippable {
public:
    virtual ~IShippable() = default;
    virtual double getWeight() const = 0;
    virtual double calculateShippingCost() const = 0;
};
