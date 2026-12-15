#include "SqliteOrderRepository.h"
#include <stdexcept>

namespace {
const char* const selectItems =
    "SELECT o.id, i.product_id, i.quantity"
    " FROM orders o JOIN order_items i ON i.order_id = o.id";
}  // namespace

SqliteOrderRepository::SqliteOrderRepository(SqliteDatabase& db, const IProductCatalog& catalog)
    : db_(db), catalog_(catalog) {
    db_.execute(
        "CREATE TABLE IF NOT EXISTS orders ("
        "  id         INTEGER PRIMARY KEY,"
        "  created_at TEXT NOT NULL DEFAULT (datetime('now', 'localtime'))"
        ");"
        "CREATE TABLE IF NOT EXISTS order_items ("
        "  order_id   INTEGER NOT NULL REFERENCES orders(id) ON DELETE CASCADE,"
        "  product_id INTEGER NOT NULL,"
        "  quantity   INTEGER NOT NULL CHECK (quantity > 0),"
        "  PRIMARY KEY (order_id, product_id)"
        ");");
}

void SqliteOrderRepository::save(Order& order) {
    if (order.isSaved()) throw std::logic_error("Užsakymas jau išsaugotas");
    if (order.isEmpty()) throw std::invalid_argument("Tuščio užsakymo išsaugoti negalima");

    SqliteTransaction transaction(db_);   // arba įrašomas visas užsakymas, arba nieko

    SqliteStatement insertOrder(db_, "INSERT INTO orders DEFAULT VALUES;");
    insertOrder.step();
    const int orderId = db_.lastInsertId();   // ID suteikia duomenų bazė

    SqliteStatement insertItem(
        db_, "INSERT INTO order_items (order_id, product_id, quantity) VALUES (?, ?, ?);");
    for (const auto& item : order.getItems()) {
        const int productId = catalog_.idOf(item.getProduct());
        if (productId == 0)
            throw std::runtime_error("Prekės " + item.getProduct().getName() + " nėra kataloge");
        insertItem.bind(1, orderId);
        insertItem.bind(2, productId);
        insertItem.bind(3, item.getQuantity());
        insertItem.step();
        insertItem.reset();
    }
    transaction.commit();
    order.assignId(orderId);
}

std::vector<Order> SqliteOrderRepository::readOrders(SqliteStatement& select) const {
    std::vector<Order> orders;
    while (select.step()) {
        const int orderId = select.columnInt(0);
        const Product* found = catalog_.findById(select.columnInt(1));
        if (!found) continue;   // prekė pašalinta iš katalogo

        if (orders.empty() || orders.back().getId() != orderId)
            orders.emplace_back(orderId);
        orders.back().addItem(*found, select.columnInt(2));
    }
    return orders;
}

std::vector<Order> SqliteOrderRepository::getAll() const {
    SqliteStatement select(db_, std::string(selectItems) + " ORDER BY o.id, i.rowid;");
    return readOrders(select);
}

std::optional<Order> SqliteOrderRepository::findById(int id) const {
    SqliteStatement select(db_, std::string(selectItems) + " WHERE o.id = ? ORDER BY i.rowid;");
    select.bind(1, id);
    auto orders = readOrders(select);
    if (orders.empty()) return std::nullopt;
    return orders.front();
}
