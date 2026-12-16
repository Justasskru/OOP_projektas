#pragma once
#include "Database/SqliteDatabase.h"
#include "interfaces/IOrderRepository.h"
#include "interfaces/IProductCatalog.h"

// Užsakymai SQLite duomenų bazėje:
//   orders      - vienas įrašas vienam užsakymui (id, sukūrimo laikas)
//   order_items - užsakymo prekės (order_id, product_id, quantity)
// SOLID - S: tik saugo ir skaito užsakymus.
// OOP - ABSTRAKCIJOS REALIZACIJA: IOrderRepository su SQLite.
class SqliteOrderRepository : public IOrderRepository {
    SqliteDatabase& db_;
    const IProductCatalog& catalog_;

    std::vector<Order> readOrders(SqliteStatement& select) const;

public:
    SqliteOrderRepository(SqliteDatabase& db, const IProductCatalog& catalog);

    void save(Order& order) override;
    std::optional<Order> findById(int id) const override;
    std::vector<Order> getAll() const override;
};
