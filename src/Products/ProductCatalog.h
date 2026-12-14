#pragma once
#include <cstddef>
#include <memory>
#include <vector>
#include "DigitalProduct.h"
#include "PhysicalProduct.h"
#include "interfaces/IProductCatalog.h"

// Prekių sąrašas. ID - prekės numeris sąraše, pradedant nuo 1.
// Katalogas turi gyvuoti ilgiau nei užsakymai, nes jie saugo nuorodas į prekes.
class ProductCatalog : public IProductCatalog {
    std::vector<std::unique_ptr<product>> products_;

public:
    ProductCatalog() {
        products_.push_back(std::make_unique<PhysicalProduct>("Knyga", 12.5, 0.4));
        products_.push_back(std::make_unique<PhysicalProduct>("Ausinės", 29.9, 0.3));
        products_.push_back(std::make_unique<PhysicalProduct>("Klaviatūra", 45.0, 0.9));
        products_.push_back(std::make_unique<DigitalProduct>("E-knyga", 7.0, "https://x.lt/a"));
        products_.push_back(std::make_unique<DigitalProduct>("Muzikos albumas", 9.99, "https://x.lt/b"));
        products_.push_back(std::make_unique<DigitalProduct>("Programavimo kursas", 35.0, "https://x.lt/c"));
    }

    int size() const override { return static_cast<int>(products_.size()); }

    const product* findById(int id) const override {
        if (id < 1 || id > size()) return nullptr;
        return products_[static_cast<std::size_t>(id - 1)].get();
    }

    int idOf(const product& wanted) const override {
        for (int id = 1; id <= size(); ++id)
            if (findById(id) == &wanted) return id;
        return 0;
    }
};
