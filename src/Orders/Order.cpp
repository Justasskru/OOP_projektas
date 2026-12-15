#include "Order.h"
#include <stdexcept>

Order::Order(int id) { assignId(id); }

void Order::addItem(const Product& item, int quantity) {
    for (auto& existing : items_) {
        if (&existing.getProduct() == &item) {
            existing.increaseQuantity(quantity);
            return;
        }
    }
    items_.emplace_back(item, quantity);
}

void Order::assignId(int id) {
    if (id <= 0) throw std::invalid_argument("Užsakymo ID turi būti teigiamas");
    if (isSaved()) throw std::logic_error("Užsakymas jau turi ID");
    id_ = id;
}
