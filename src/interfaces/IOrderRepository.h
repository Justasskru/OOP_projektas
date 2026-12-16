#pragma once
#include <optional>
#include <vector>
#include "Orders/Order.h"

// OOP - ABSTRAKCIJA: saugykla nenurodant, kur saugoma.
// SOLID - D: OrderService priklauso nuo šios sąsajos, ne nuo SQLite.
class IOrderRepository {
public:
    virtual ~IOrderRepository() = default;
    // Išsaugo naują užsakymą ir suteikia jam ID (order.getId()). Klaidos - std::runtime_error.
    virtual void save(Order& order) = 0;
    virtual std::optional<Order> findById(int id) const = 0;
    virtual std::vector<Order> getAll() const = 0;
};
