#pragma once
#include <vector>
#include "Products/Product.h"

class IProductCatalog {
public:
    virtual ~IProductCatalog() = default;
    virtual std::vector<int> ids() const = 0;              // visų prekių ID didėjimo tvarka
    virtual const Product* findById(int id) const = 0;     // nullptr, jei nėra
    virtual int idOf(const Product& wanted) const = 0;     // 0, jei nėra
};
