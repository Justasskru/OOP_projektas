#pragma once
#include <map>
#include <memory>
#include "Database/SqliteDatabase.h"
#include "interfaces/IProductCatalog.h"
#include "Products.h"

// Prekių katalogas, nuskaitomas iš SQLite lentelės `products`.
// Jei lentelė tuščia, įrašomos numatytosios prekės.
// Prekės ID - jos ID duomenų bazėje; meniu tikisi ID be tarpų (1..N).
// Katalogas turi gyvuoti ilgiau nei užsakymai, nes jie saugo nuorodas į prekes.
class SqliteProductCatalog : public IProductCatalog {
    std::map<int, std::unique_ptr<product>> products_;

    static void createTable(SqliteDatabase& db);
    static void seedIfEmpty(SqliteDatabase& db);
    void load(SqliteDatabase& db);

public:
    explicit SqliteProductCatalog(SqliteDatabase& db);

    int size() const override { return static_cast<int>(products_.size()); }
    const product* findById(int id) const override;
    int idOf(const product& wanted) const override;
};
