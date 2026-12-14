#pragma once
#include <string>
#include "interfaces/IOrderRepository.h"
#include "interfaces/IProductCatalog.h"

// CSV failas, viena eilutė vienai užsakymo prekei: uzsakymoId;prekesId;kiekis
class FileOrderRepository : public IOrderRepository {
    std::string path_;
    const IProductCatalog& catalog_;

public:
    FileOrderRepository(std::string path, const IProductCatalog& catalog);

    void save(const Order& order) override;          // meta std::runtime_error
    std::optional<Order> findById(int id) const override;
    std::vector<Order> getAll() const override;
};
