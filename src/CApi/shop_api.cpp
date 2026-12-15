#include "shop_api.h"
#include <cstdio>
#include <exception>
#include <locale>
#include <memory>
#include <sstream>
#include <string>
#include "Services/ShopFacade.h"

struct ShopHandle {
    std::unique_ptr<ShopFacade> facade;
    std::string buffer;    // paskutinis grąžintas JSON
    std::string message;   // paskutinis čekis ar klaida
};

namespace {

std::string openError;

// ===== Minimalus JSON rašymas =====

std::string quote(const std::string& text) {
    std::string result = "\"";
    for (const char c : text) {
        switch (c) {
            case '"': result += "\\\""; break;
            case '\\': result += "\\\\"; break;
            case '\n': result += "\\n"; break;
            case '\r': result += "\\r"; break;
            case '\t': result += "\\t"; break;
            default:
                if (static_cast<unsigned char>(c) < 0x20) {
                    char escaped[8];
                    std::snprintf(escaped, sizeof escaped, "\\u%04x", static_cast<unsigned>(c));
                    result += escaped;
                } else {
                    result += c;   // UTF-8 baitai perduodami kaip yra
                }
        }
    }
    return result + "\"";
}

void writeLines(std::ostream& out, const std::vector<LineInfo>& lines) {
    out << '[';
    for (std::size_t i = 0; i < lines.size(); ++i) {
        const LineInfo& line = lines[i];
        out << (i ? "," : "") << "{\"name\":" << quote(line.name)
            << ",\"quantity\":" << line.quantity << ",\"lineTotal\":" << line.lineTotal
            << ",\"shipping\":" << line.shipping << '}';
    }
    out << ']';
}

// Vykdo veiksmą ir neleidžia C++ išimtims pasiekti C# kodo.
template <typename Action>
const char* json(ShopHandle* shop, Action action) {
    if (!shop) return nullptr;
    try {
        std::ostringstream out;
        out.imbue(std::locale::classic());   // skaičiuose visada taškas
        out.precision(15);
        action(*shop->facade, out);
        shop->buffer = out.str();
        return shop->buffer.c_str();
    } catch (const std::exception& error) {
        shop->message = error.what();
        return nullptr;
    }
}

}  // namespace

extern "C" {

ShopHandle* shop_open(const char* databasePath) {
    try {
        auto shop = std::make_unique<ShopHandle>();
        shop->facade = std::make_unique<ShopFacade>(databasePath ? databasePath : "shop.db");
        openError.clear();
        return shop.release();
    } catch (const std::exception& error) {
        openError = error.what();
        return nullptr;
    }
}

const char* shop_open_error(void) { return openError.c_str(); }

void shop_close(ShopHandle* shop) { delete shop; }

const char* shop_last_message(ShopHandle* shop) { return shop ? shop->message.c_str() : ""; }

const char* shop_products_json(ShopHandle* shop) {
    return json(shop, [](ShopFacade& facade, std::ostream& out) {
        const auto products = facade.products();
        out << '[';
        for (std::size_t i = 0; i < products.size(); ++i)
            out << (i ? "," : "") << "{\"id\":" << products[i].id
                << ",\"description\":" << quote(products[i].description)
                << ",\"price\":" << products[i].price << '}';
        out << ']';
    });
}

const char* shop_discounts_json(ShopHandle* shop) {
    return json(shop, [](ShopFacade& facade, std::ostream& out) {
        const auto names = facade.discounts();
        out << '[';
        for (std::size_t i = 0; i < names.size(); ++i) out << (i ? "," : "") << quote(names[i]);
        out << ']';
    });
}

const char* shop_payments_json(ShopHandle* shop) {
    return json(shop, [](ShopFacade& facade, std::ostream& out) {
        const auto payments = facade.payments();
        out << '[';
        for (std::size_t i = 0; i < payments.size(); ++i)
            out << (i ? "," : "") << "{\"name\":" << quote(payments[i].name)
                << ",\"inputPrompt\":" << quote(payments[i].inputPrompt) << '}';
        out << ']';
    });
}

const char* shop_cart_json(ShopHandle* shop) {
    return json(shop, [](ShopFacade& facade, std::ostream& out) { writeLines(out, facade.cart()); });
}

const char* shop_history_json(ShopHandle* shop) {
    return json(shop, [](ShopFacade& facade, std::ostream& out) {
        const auto orders = facade.history();
        out << '[';
        for (std::size_t i = 0; i < orders.size(); ++i) {
            out << (i ? "," : "") << "{\"id\":" << orders[i].id << ",\"lines\":";
            writeLines(out, orders[i].lines);
            out << '}';
        }
        out << ']';
    });
}

int shop_add_to_cart(ShopHandle* shop, int productId, int quantity) {
    if (!shop) return 0;
    try {
        if (shop->facade->addToCart(productId, quantity)) return 1;
        shop->message = "Nėra tokios prekės arba neteisingas kiekis.";
    } catch (const std::exception& error) {
        shop->message = error.what();
    }
    return 0;
}

void shop_clear_cart(ShopHandle* shop) {
    if (shop) shop->facade->clearCart();
}

int shop_total(ShopHandle* shop, int discountIndex, double* total) {
    if (!shop || !total) return 0;
    try {
        *total = shop->facade->total(discountIndex);
        return 1;
    } catch (const std::exception& error) {
        shop->message = error.what();
        return 0;
    }
}

int shop_checkout(ShopHandle* shop, int discountIndex, int paymentIndex, const char* paymentInput) {
    if (!shop) return 0;
    try {
        const CheckoutResult result =
            shop->facade->checkout(discountIndex, paymentIndex, paymentInput ? paymentInput : "");
        shop->message = result.message;
        return result.success ? 1 : 0;
    } catch (const std::exception& error) {
        shop->message = error.what();
        return 0;
    }
}

}  // extern "C"
