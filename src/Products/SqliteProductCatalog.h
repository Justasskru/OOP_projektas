#pragma once
#include <map>
#include <memory>
#include <vector>
#include "Database/SqliteDatabase.h"
#include "interfaces/IProductCatalog.h"
#include "Product.h"

// Prekių katalogas, nuskaitomas iš SQLite lentelės `products`.
// Jei lentelė tuščia, įrašomos numatytosios prekės.
// Prekės ID - jos ID duomenų bazėje.
// Katalogas turi gyvuoti ilgiau nei užsakymai, nes jie saugo nuorodas į prekes.
class SqliteProductCatalog : public IProductCatalog {
    std::map<int, std::unique_ptr<Product>> products_;

    static void createTable(SqliteDatabase& db);
    static void seedIfEmpty(SqliteDatabase& db);
    void load(SqliteDatabase& db);

public:
    explicit SqliteProductCatalog(SqliteDatabase& db);

    std::vector<int> ids() const override;
    const Product* findById(int id) const override;
    int idOf(const Product& wanted) const override;
};
