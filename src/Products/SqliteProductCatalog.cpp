#include "SqliteProductCatalog.h"
#include <stdexcept>
#include "DigitalProduct.h"
#include "PhysicalProduct.h"

SqliteProductCatalog::SqliteProductCatalog(SqliteDatabase& db) {
    createTable(db);
    seedIfEmpty(db);
    load(db);
}

void SqliteProductCatalog::createTable(SqliteDatabase& db) {
    db.execute(
        "CREATE TABLE IF NOT EXISTS products ("
        "  id     INTEGER PRIMARY KEY,"
        "  type   TEXT    NOT NULL CHECK (type IN ('physical', 'digital')),"
        "  name   TEXT    NOT NULL,"
        "  price  REAL    NOT NULL CHECK (price >= 0),"
        "  weight REAL,"   // tik fizinėms prekėms
        "  url    TEXT"    // tik skaitmeninėms prekėms
        ");");
}

void SqliteProductCatalog::seedIfEmpty(SqliteDatabase& db) {
    SqliteStatement count(db, "SELECT COUNT(*) FROM products;");
    count.step();
    if (count.columnInt(0) > 0) return;

    SqliteTransaction transaction(db);
    db.execute(
        "INSERT INTO products (id, type, name, price, weight, url) VALUES"
        " (1, 'physical', 'Knyga',               12.5, 0.4, NULL),"
        " (2, 'physical', 'Ausinės',             29.9, 0.3, NULL),"
        " (3, 'physical', 'Klaviatūra',          45.0, 0.9, NULL),"
        " (4, 'digital',  'E-knyga',              7.0, NULL, 'https://x.lt/a'),"
        " (5, 'digital',  'Muzikos albumas',     9.99, NULL, 'https://x.lt/b'),"
        " (6, 'digital',  'Programavimo kursas', 35.0, NULL, 'https://x.lt/c');");
    transaction.commit();
}

void SqliteProductCatalog::load(SqliteDatabase& db) {
    SqliteStatement select(db, "SELECT id, type, name, price, weight, url FROM products ORDER BY id;");
    while (select.step()) {
        const int id = select.columnInt(0);
        const std::string type = select.columnText(1);
        const std::string name = select.columnText(2);
        const double price = select.columnDouble(3);

        // Pagal `type` sukuriamas tinkamas paveldėtos klasės objektas.
        if (type == "physical")
            products_[id] = std::make_unique<PhysicalProduct>(name, price, select.columnDouble(4));
        else if (type == "digital")
            products_[id] = std::make_unique<DigitalProduct>(name, price, select.columnText(5));
        else
            throw std::runtime_error("Nežinomas prekės tipas: " + type);
    }
}

std::vector<int> SqliteProductCatalog::ids() const {
    std::vector<int> result;
    for (const auto& entry : products_) result.push_back(entry.first);
    return result;
}

const Product* SqliteProductCatalog::findById(int id) const {
    const auto found = products_.find(id);
    return found == products_.end() ? nullptr : found->second.get();
}

int SqliteProductCatalog::idOf(const Product& wanted) const {
    for (const auto& [id, p] : products_)
        if (p.get() == &wanted) return id;
    return 0;
}
