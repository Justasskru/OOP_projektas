#pragma once
#include "Products/Products.h"

class IProductCatalog {
public:
    virtual ~IProductCatalog() = default;
    virtual int size() const = 0;
    virtual const product* findById(int id) const = 0;   // nullptr, jei nėra
    virtual int idOf(const product& wanted) const = 0;   // 0, jei nėra
};
