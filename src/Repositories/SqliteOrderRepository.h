#pragma once
#include "Database/SqliteDatabase.h"
#include "interfaces/IOrderRepository.h"
#include "interfaces/IProductCatalog.h"

// Užsakymai SQLite duomenų bazėje:
//   orders      - vienas įrašas vienam užsakymui (id, sukūrimo laikas)
//   order_items - užsakymo prekės (order_id, product_id, quantity)
class SqliteOrderRepository : public IOrderRepository {
    SqliteDatabase& db_;
    const IProductCatalog& catalog_;

    std::vector<Order> readOrders(SqliteStatement& select) const;

public:
    SqliteOrderRepository(SqliteDatabase& db, const IProductCatalog& catalog);

    void save(const Order& order) override;   // meta std::runtime_error
    std::optional<Order> findById(int id) const override;
    std::vector<Order> getAll() const override;
};
