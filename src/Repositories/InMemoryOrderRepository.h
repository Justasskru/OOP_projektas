#pragma once
#include "interfaces/IOrderRepository.h"

class InMemoryOrderRepository : public IOrderRepository {
    std::vector<Order> orders_;

public:
    void save(const Order& order) override { orders_.push_back(order); }

    std::optional<Order> findById(int id) const override {
        for (const auto& order : orders_)
            if (order.getId() == id) return order;
        return std::nullopt;
    }
    std::vector<Order> getAll() const override { return orders_; }
};
