#pragma once
#include <stdexcept>
#include "Products/Product.h"

// Viena užsakymo eilutė: prekė ir kiekis.
// Saugoma nuoroda į katalogo prekę, todėl katalogas turi gyvuoti ilgiau nei užsakymai.
class OrderItem {
    const Product* product_;
    int quantity_;

public:
    OrderItem(const Product& item, int quantity) : product_(&item), quantity_(quantity) {
        if (quantity <= 0)
            throw std::invalid_argument("Kiekis turi būti didesnis už 0");
    }

    const Product& getProduct() const { return *product_; }
    int getQuantity() const { return quantity_; }

    void increaseQuantity(int amount) {
        if (amount <= 0)
            throw std::invalid_argument("Kiekio padidinimas turi būti teigiamas");
        quantity_ += amount;
    }
};
